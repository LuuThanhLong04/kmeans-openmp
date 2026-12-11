"""Ghep Markdown thanh Word bang Pandoc; --slides ghep nguon slide Ngay 10.

py -3 scripts/tao_bao_cao.py [--pandoc duong/dan/pandoc]
Sua noi dung trong Markdown, dong Word truoc khi tao lai.
"""
import argparse
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import zipfile
import xml.etree.ElementTree as ET

ROOT = Path(__file__).resolve().parents[1]
EXPECTED = ['01_tong_quan.md', '02_co_so.md', '03_a1.md', '04_kmeans.md',
            '05_thiet_ke_song_song.md', '05b_dong_bo.md', '06_kiem_thu.md',
            '06b_kiem_chung_dong.md', '07_thuc_nghiem.md', '08_hieu_nang.md',
            '09_hoi_tu.md', '10_ket_luan.md', '11_tai_lieu.md', '12_phu_luc.md']
PAGE_BREAK = '\n```{=openxml}\n<w:p><w:r><w:br w:type="page"/></w:r></w:p>\n```\n'


def style_slides(path):
    """Set readable font sizes in Pandoc's PPTX without extra dependencies."""
    ns = {'a': 'http://schemas.openxmlformats.org/drawingml/2006/main',
          'p': 'http://schemas.openxmlformats.org/presentationml/2006/main'}
    a = '{' + ns['a'] + '}'
    replacement = path.with_suffix('.styled.pptx')
    with zipfile.ZipFile(path) as source, zipfile.ZipFile(replacement, 'w', zipfile.ZIP_DEFLATED) as target:
        for entry in source.infolist():
            data = source.read(entry.filename)
            if re.fullmatch(r'ppt/slides/slide\d+\.xml', entry.filename):
                root = ET.fromstring(data)
                for shape in root.findall('.//p:sp', ns):
                    placeholder = shape.find('.//p:ph', ns)
                    kind = placeholder.get('type', '') if placeholder is not None else ''
                    size = '3000' if kind in ('title', 'ctrTitle') else '2000'
                    if kind == 'subTitle':
                        size = '1800'
                    if kind in ('dt', 'ftr', 'sldNum'):
                        size = '1200'
                    for paragraph in shape.findall('.//a:p', ns):
                        props = paragraph.find('a:pPr', ns)
                        if props is None:
                            props = ET.Element(a + 'pPr')
                            paragraph.insert(0, props)
                        default = props.find('a:defRPr', ns)
                        if default is None:
                            default = ET.SubElement(props, a + 'defRPr')
                        default.set('sz', size)
                        for run in paragraph.findall('a:r', ns):
                            rp = run.find('a:rPr', ns)
                            if rp is None:
                                rp = ET.Element(a + 'rPr')
                                run.insert(0, rp)
                            font = rp.find('a:latin', ns)
                            is_code = font is not None and font.get('typeface') in ('Consolas', 'Courier New', 'Courier')
                            rp.set('sz', '1500' if is_code else size)
                for rp in root.findall('.//a:tbl//a:rPr', ns):
                    rp.set('sz', '1700')
                data = ET.tostring(root, encoding='utf-8', xml_declaration=True)
            target.writestr(entry, data)
    replacement.replace(path)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--slides', action='store_true')
    parser.add_argument('--pandoc', default='pandoc')
    args = parser.parse_args()
    report = ROOT / 'report'
    if args.slides:
        source = ROOT / 'slides' / 'slides.md'
        if not source.is_file():
            parser.exit(1, 'Chua co slides/slides.md; noi dung slide thuoc Ngay 10.\n')
        parts = [source]
        target = source.parent / 'Thuyet_trinh_KMeans_OpenMP.pptx'
        options = ['--slide-level=1', '--resource-path', str(ROOT)]
    else:
        parts = sorted(p for p in report.glob('*.md') if re.fullmatch(r'\d{2}[a-z]?_.+\.md', p.name))
        if not parts:
            parser.exit(1, 'Khong co chuong bao cao trong report/.\n')
        for name in ('thong_tin.yaml', 'mau_dinh_dang.docx'):
            if not (report / name).is_file():
                parser.exit(1, f'Thieu report/{name}.\n')
        missing = [name for name in EXPECTED if not (report / name).is_file()]
        if missing:
            print('Ban nhap con thieu:', ', '.join(missing), flush=True)
        target = report / 'Bao_cao_KMeans_OpenMP.docx'
        options = ['--metadata-file', str(report / 'thong_tin.yaml'),
                   '--reference-doc', str(report / 'mau_dinh_dang.docx'),
                   '--toc', '--toc-depth=2', '--resource-path', str(ROOT) + os.pathsep + str(report)]
    pandoc = shutil.which(args.pandoc)
    portable = ROOT / 'build' / 'pandoc' / ('pandoc.exe' if os.name == 'nt' else 'pandoc')
    if not pandoc and args.pandoc == 'pandoc' and portable.is_file():
        pandoc = str(portable)
    if not pandoc:
        parser.exit(1, 'Chua tim thay Pandoc. Cai Pandoc hoac truyen --pandoc duong/dan/pandoc.exe.\n')
    build = ROOT / 'build'
    build.mkdir(exist_ok=True)
    try:
        subprocess.run([pandoc, '--version'], check=True, capture_output=True)
        # Temporary output protects the previous report on conversion failure.
        with tempfile.TemporaryDirectory(prefix='docs-', dir=build) as directory:
            temporary = Path(directory)
            if not args.slides:
                combined = temporary / 'report.md'
                notice = ''
                if missing:
                    notice = ('**BẢN NHÁP CHƯA ĐỦ NỘI DUNG.** Các tệp thuộc phần Long chưa có: '
                              + ', '.join('`' + name + '`' for name in missing) + '.\n\n')
                combined.write_text(PAGE_BREAK + notice + '\n\n'.join(p.read_text(encoding='utf-8-sig') for p in parts), encoding='utf-8')
                inputs = [combined]
            else:
                inputs = parts
            output = temporary / target.name
            subprocess.run([pandoc, *map(str, inputs), *options, '-o', str(output)], check=True, cwd=ROOT)
            if not output.is_file() or output.stat().st_size == 0:
                raise OSError('Pandoc khong tao dau ra hop le')
            if args.slides:
                style_slides(output)
            # Do not inherit the private temporary directory ACL on Windows.
            # Copying validated output preserves an existing target's permissions.
            shutil.copyfile(output, target)
        print('Ghep:', ', '.join(p.name for p in parts))
        print('Da tao:', target)
        return 0
    except PermissionError as error:
        parser.exit(1, f'Khong ghi duoc tep; hay dong Word/PowerPoint va thu lai: {error}\n')
    except (OSError, subprocess.CalledProcessError) as error:
        parser.exit(1, f'Tao tai lieu that bai: {error}\n')


if __name__ == '__main__':
    sys.exit(main())
