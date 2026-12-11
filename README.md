# K-means song song với OpenMP

Đồ án Lập trình tính toán song song: A1 tích vô hướng và A2 chủ đề 6, K-means Lloyd. Xem [bảng đối chiếu đề bài](docs/doi_chieu_de_bai_ngay10.md).

## Thành viên

| Họ tên | MSSV | Tài khoản Git | Phụ trách |
|---|---|---|---|
| Lưu Thành Long | 20227131 | LuuThanhLong04 | Khung dự án, A1, K-means tuần tự và local, benchmark, kiểm tra race/bộ nhớ, thực nghiệm |
| Nguyễn Minh Huy | 20227020 | NguyenMinhHuy3010 | Dữ liệu, khởi tạo tâm, K-means atomic và reduction, lệnh a2, phân tích và biểu đồ, báo cáo, slide |

Long bổ sung Critical và lịch chia ngày 08/12; không gán phần này cho Huy. Phân công và lịch sử chi tiết: [CONTRIBUTIONS](CONTRIBUTIONS.md); hỗ trợ AI được khai tại [AI_USAGE](AI_USAGE.md).

## Nội dung và cấu trúc

A1 có serial và OpenMP reduction. A2 có serial, local (tổng riêng có đệm), atomic (từng phép cộng), reduction đoạn mảng và critical (vùng găng cho cộng một điểm). Bước gán chọn static/dynamic/guided bằng `--schedule` và `--chunk`. Khởi tạo random hoặc kpp. Local/Atomic/Critical cập nhật tâm song song; Reduction cập nhật tuần tự sau gộp.

| Thư mục/tệp | Vai trò |
|---|---|
| include/parallel_lab.hpp | Giao diện chung |
| src/data.cpp, init.cpp | CSV, dữ liệu tổng hợp, khởi tạo |
| src/dot.cpp, kmeans.cpp | A1 và Lloyd năm chế độ |
| src/cli*.cpp, cli.hpp, main.cpp | Giao diện dòng lệnh, đo thời gian |
| tests/, data/sample.csv | 20 test C++, dữ liệu tính tay |
| scripts/build.py, benchmark.py | Build/test, đo perf/conv |
| scripts/phan_tich.py | Median, IQR, baseline, kiểm chứng, sáu hình |
| scripts/kiem_thu_phan_tich.py | Năm nhóm test phân tích |
| scripts/tao_bao_cao.py, xuat_pdf.ps1 | Pandoc Word/PPTX; Word xuất PDF |
| results/may_tv1/, may_tv1_hoitu/ | Dữ liệu chính thức Long |
| results/checks/ | Log Archer, ASan/UBSan, Valgrind |
| report/, slides/, docs/ | Báo cáo, slide, checklist và demo |

## Môi trường và build

Python 3.10+, GCC hỗ trợ C++17 và OpenMP 4.5. Máy đo Long dùng GCC 13.2.0, MinGW-w64 WinLibs; Intel Core i5-12400F, 6 lõi vật lý/12 luồng logic, RAM 15,85 GiB, Windows 11. Nguồn chính thức: [environment.json](results/may_tv1/environment.json). Máy Huy dùng GCC 16.2.0, MSYS2 UCRT64 để kiểm thử và demo. Trên Linux/WSL dùng g++ có OpenMP và python3.

Nếu dùng MSYS2, thêm thư mục `C:\msys64\ucrt64\bin` vào PATH trước khi build.

```powershell
py -3 -m pip install -r scripts/requirements.txt
py -3 scripts/build.py
py -3 scripts/kiem_thu_phan_tich.py
```

Kỳ vọng 20/20 C++, 5/5 nhóm Python và BUILD OK. Có thể chọn compiler bằng `--cxx C:\msys64\ucrt64\bin\g++.exe`. Build tự ưu tiên DLL cùng compiler; khi chạy CLI riêng vẫn cần compiler trong PATH. GCC 16 có thể cảnh báo master deprecated; đây là cảnh báo, không phải lỗi. Nếu lệnh py không chạy, dùng python.

## Chạy thử

```powershell
.\build\parallel_lab.exe info
.\build\parallel_lab.exe a1 --mode serial --n 1000000 --data-seed 2026
.\build\parallel_lab.exe a1 --mode omp --n 1000000 --threads 4 --data-seed 2026
.\build\parallel_lab.exe a2 --csv data/sample.csv --k 2 --mode local --threads 2
.\build\parallel_lab.exe a2 --mode reduction --n 100000 --d 12 --k 8 --threads 4 --seed 42
.\build\parallel_lab.exe a2 --mode local --n 100000 --threads 6 --schedule dynamic --chunk 1000
```

Mỗi lệnh A1/A2 in header và một dòng CSV; `score` là tích vô hướng/SSE. Mẫu A2 phải có score=4, iterations=2, converged=1. A1 dùng `--data-seed`; A2 tách `--data-seed` và seed chọn tâm `--seed`. [Demo và 15 câu hỏi bảo vệ](docs/huong_dan_demo_bao_ve.md).

## Tái lập thực nghiệm

Chạy trong thư mục mới, không ghi đè bộ chính thức:

```powershell
py -3 scripts/benchmark.py --out results/tai_lap_huy --label "May Huy" --threads 1 2 4 6 8 12
py -3 scripts/phan_tich.py results/tai_lap_huy
py -3 scripts/benchmark.py --suite convergence --out results/tai_lap_huy_hoitu --label "May Huy hoi tu"
py -3 scripts/phan_tich.py results/tai_lap_huy_hoitu
```

Perf: warm-up bỏ đi, năm lần/cấu hình, xáo thứ tự. Conv: một lần/cấu hình để khảo sát chất lượng. `raw.csv` lưu mẫu; `tong_hop.csv` (summary) lưu thống kê và speedup; `kiem_chung.json` (validation) lưu sai khác/baseline; `environment.json` lưu máy/cờ/seed. `figures/` lưu hình.

Dữ liệu Long tại cd57551: 580 mẫu/116 cấu hình, 70 cấu hình A2 song song khớp serial, không thiếu baseline; perf có 40 lượt/8 cấu hình chạm trần. Conv: 11/20 chạm trần 80; trần 400 đều đạt ngưỡng. Số liệu đo ngày 09/12/2026, commit ngày 10/12/2026. Sáu hình chính thức dùng tên a1_tang_toc, a2_tang_toc, a2_dong_bo, a2_lich_chia, a2_khoi_tao và hoi_tu.

## Tài liệu

Cài Pandoc hoặc đặt portable ở build/pandoc/pandoc.exe; có thể truyền `--pandoc` đường dẫn. Microsoft Word cần cho bước xuất PDF:

```powershell
py -3 scripts/tao_bao_cao.py
py -3 scripts/tao_bao_cao.py --slides
powershell -NoProfile -File scripts/xuat_pdf.ps1
```

Nguồn Word là report/*.md và thong_tin.yaml, theo mẫu A4 Times New Roman 13; nguồn slide là slides/slides.md. Đóng Word/PowerPoint trước khi tạo lại. PDF phải xuất từ DOCX sau cập nhật mục lục, không tạo bản nội dung khác. Tạo lại PPTX sẽ ghi đè chỉnh sửa thủ công, nên giữ nội dung chính trong Markdown.

## Kiểm chứng và hồ sơ nộp

Archer log test/CLI không có cảnh báo, đối chứng nowait có tám cảnh báo; ASan/UBSan 20/20. Valgrind có definitely/indirectly lost=0 và ERROR SUMMARY=0, nhưng bốn chế độ song song còn possibly lost=960 byte (TLS/runtime). Chỉ kết luận trong phạm vi đã chạy. Phiên bản công cụ: [results/checks/phien_ban_cong_cu.txt](results/checks/phien_ban_cong_cu.txt). Kho hiện có log nhưng chưa có đầy đủ lệnh thiết lập/chạy Archer; mục 6.2–6.3 của báo cáo chưa được bổ sung.

Báo cáo hiện thiếu mục 5.1–5.2, 6.2–6.3 và chương 8–9 do Long phụ trách, chưa phải bản hoàn chỉnh để nộp.

- [Word](report/Bao_cao_KMeans_OpenMP.docx), [PDF](report/Bao_cao_KMeans_OpenMP.pdf), [PowerPoint](slides/Thuyet_trinh_KMeans_OpenMP.pptx).
- Mã nguồn, data, scripts, results chính thức và log.
- [AI_USAGE](AI_USAGE.md), [CONTRIBUTIONS](CONTRIBUTIONS.md), [THU_VIEN_VA_NGUON](THU_VIEN_VA_NGUON.md).
- [Checklist](docs/doi_chieu_de_bai_ngay10.md), [demo](docs/huong_dan_demo_bao_ve.md).
