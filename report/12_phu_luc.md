# 12. Phụ lục: tái lập kết quả

## 12.1. Mã nguồn và công cụ

Repository: [LuuThanhLong04/kmeans-openmp](https://github.com/LuuThanhLong04/kmeans-openmp). Bản nháp này dựa trên commit `cd57551`, có thêm tài liệu cục bộ chưa commit. Phiên bản nộp dự kiến được đánh dấu v1.0 sau khi nhóm kiểm tra và duyệt; phiên này không tạo tag.

`include/` chứa giao diện; `src/` chứa dữ liệu, khởi tạo, A1, K-means và CLI; `tests/` chứa bộ C++; `data/sample.csv` là mẫu tính tay; `scripts/` chứa build, benchmark, phân tích và ghép tài liệu; `results/` chứa dữ liệu chính thức/log; `report/`, `slides/`, `docs/` chứa báo cáo, slide và hướng dẫn.

Cần Python 3.10 trở lên, GCC hỗ trợ C++17/OpenMP 4.5 và thư viện trong `scripts/requirements.txt` (matplotlib, psutil). Trên Windows dùng MSYS2 UCRT64 hoặc GCC UCRT đã được kiểm chứng; thêm thư mục compiler vào PATH cho cả CLI. Pandoc dùng để ghép Word/PPTX; Microsoft Word dùng để cập nhật mục lục và xuất PDF. Script nhận `--pandoc` hoặc tìm bản portable tại `build/pandoc/pandoc.exe`.

## 12.2. Build và chạy

Từ thư mục gốc repository trong PowerShell:

```powershell
$env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH
py -3 -m pip install -r scripts/requirements.txt
py -3 scripts/build.py
py -3 scripts/kiem_thu_phan_tich.py
.\build\parallel_lab.exe info
.\build\parallel_lab.exe a1 --mode serial --n 1000000 --data-seed 2026
.\build\parallel_lab.exe a1 --mode omp --n 1000000 --threads 4 --data-seed 2026
.\build\parallel_lab.exe a2 --csv data/sample.csv --k 2 --mode local --threads 2
.\build\parallel_lab.exe a2 --n 100000 --d 12 --k 8 --init kpp --seed 42 --mode reduction --threads 4
.\build\parallel_lab.exe a2 --n 100000 --mode local --threads 6 --schedule dynamic --chunk 1000
```

Nếu alias py không hoạt động, dùng đường dẫn Python thật thay cho `py -3`; trên máy Huy trong phiên này là `C:\Users\MYPC\AppData\Local\Python\pythoncore-3.14-64\python.exe`. Không sửa script chỉ vì alias. Build phải đạt toàn bộ 20 test hiện tại và BUILD OK. Lệnh mẫu A2 phải cho score = 4, iterations = 2, converged = 1. GCC mới có thể cảnh báo master deprecated, cần phân biệt với lỗi build.

## 12.3. Benchmark và phân tích

Dùng thư mục mới cho mỗi lần chạy để giữ dữ liệu chính thức. Các lệnh sau dành cho nhóm tự tái lập, chưa được chạy benchmark toàn bộ trên máy Huy trong phiên hoàn thiện:

```powershell
py -3 scripts/benchmark.py --out results/tai_lap_huy --label "May Huy - tai lap" --threads 1 2 4 6 8 12
py -3 scripts/phan_tich.py results/tai_lap_huy
py -3 scripts/benchmark.py --suite convergence --out results/tai_lap_huy_hoitu --label "May Huy - hoi tu"
py -3 scripts/phan_tich.py results/tai_lap_huy_hoitu
```

Tên thực tế đã được Việt hóa từ hướng dẫn: `analyze.py` tương ứng `phan_tich.py`, `summary.csv` tương ứng `tong_hop.csv`, `validation.json` tương ứng `kiem_chung.json`. Không cần tạo bản sao đổi tên. Perf đo năm lần/cấu hình, có warm-up bỏ đi và xáo thứ tự; conv chỉ một lần/cấu hình, không dùng để kết luận hiệu năng. CPU affinity cần psutil; số luồng được lọc theo máy.

Mở CSV UTF-8 bằng Excel qua Data → From Text/CSV hoặc dùng PowerShell:

```powershell
Import-Csv results/may_tv1/tong_hop.csv | Where-Object { $_.block -eq 'a2_scale' -and $_.n -eq '1000000' }
Get-Content -Raw results/may_tv1/kiem_chung.json
Get-Content -Raw results/may_tv1/environment.json
```

`raw.csv` lưu từng lần đo; `tong_hop.csv` có median, Q1/Q3, IQR, min/max, speedup, efficiency, Karp–Flatt, SSE và số vòng. Baseline là serial cùng block, N/D/K/init/seed/trần/affinity, p=1, static chunk 0. `kiem_chung.json` phân biệt sai khác, thiếu baseline và cấu hình chưa xác minh. Metadata nằm trong `environment.json` của từng bộ; `co_bien_dich.csv` lưu thí nghiệm cờ riêng. Chênh lệch ngày metadata và commit cần Long xác nhận.

## 12.4. Hình và log

| Hình | Đường dẫn từ gốc kho |
|---|---|
| A1 | `results/may_tv1/figures/a1_tang_toc.png` |
| A2 Local | `results/may_tv1/figures/a2_tang_toc.png` |
| Đồng bộ | `results/may_tv1/figures/a2_dong_bo.png` |
| Lịch chia | `results/may_tv1/figures/a2_lich_chia.png` |
| Khởi tạo | `results/may_tv1/figures/a2_khoi_tao.png` |
| Hội tụ | `results/may_tv1_hoitu/figures/hoi_tu.png` |

Các trace đầy đủ nằm trong `results/may_tv1_hoitu/traces/`. Log kiểm chứng của Long nằm ở `results/checks/`: `archer_tests.log`, `archer_cli.log`, `archer_doi_chung_nowait.log`, `asan_ubsan.log`, `valgrind.log`, `phien_ban_cong_cu.txt`. Mục 6.2–6.3 đang chờ Long bổ sung; chương 10 và README ghi tóm tắt giới hạn các log. Transcript thiết lập Archer còn cần Long bổ sung; không tự tạo lệnh lịch sử chưa được lưu.

## 12.5. Tái tạo tài liệu và hồ sơ

```powershell
py -3 scripts/tao_bao_cao.py
py -3 scripts/tao_bao_cao.py --slides
powershell -NoProfile -File scripts/xuat_pdf.ps1
```

`make_docs.py` trong hướng dẫn có tên thực tế `tao_bao_cao.py`. Nguồn là các Markdown đánh số trong report và `slides/slides.md`. Đóng báo cáo/slide trước khi ghi lại. PDF được xuất từ chính DOCX bằng Word sau khi cập nhật mục lục. Nếu automation không dùng được: mở Word, cập nhật toàn bộ mục lục, lưu DOCX, rồi File → Export → PDF. Rà lại bìa, mục lục, bảng, công thức và hình trong cả hai tệp.

`AI_USAGE.md` khai Codex trực tiếp soạn và sửa nội dung; `CONTRIBUTIONS.md` phân biệt mã Long/Huy và phần hoàn thiện chưa commit. `THU_VIEN_VA_NGUON.md` ghi công cụ/nguồn. Checklist tại `docs/doi_chieu_de_bai_ngay10.md`, demo tại `docs/huong_dan_demo_bao_ve.md`. Bản ZIP chờ duyệt được đóng gói từ working tree, bỏ build/cache/Git và dữ liệu thử; không dùng git archive HEAD để tránh bỏ sót tài liệu chưa commit.
