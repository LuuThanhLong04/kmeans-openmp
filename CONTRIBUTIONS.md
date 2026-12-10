# Đóng góp thành viên

## Thành viên

| Họ tên | MSSV | Tài khoản Git | Vai trò chính |
|---|---|---|---|
| Lưu Thành Long | 20227131 | LuuThanhLong04 | Khung dự án, A1, K-means tuần tự và local, benchmark, kiểm tra race/bộ nhớ, chạy thực nghiệm |
| Nguyễn Minh Huy | 20227020 | NguyenMinhHuy3010 | Dữ liệu và CSV, khởi tạo tâm, K-means atomic và reduction, lệnh a2, phân tích và biểu đồ, báo cáo, slide |

## Nhật ký theo ngày

Mỗi người làm vào ngày của mình, cuối buổi ghi một dòng trước khi commit.

| Ngày | Người làm | Công việc | Tệp chính | Kiểm chứng |
|---|---|---|---|---|
| 02/12 | Lưu Thành Long - 20227131 | Cài đặt môi trường, tạo khung bài tập lớn. | include/parallel_lab.hpp, scripts/build.py, src/main.cpp, tests/test_main.cpp | py -3 scripts/build.py: 1/1 test đạt, parallel_lab info in _OPENMP=201511 |
| 03/12 | Nguyễn Minh Huy | Cài đặt môi trường, nhận kho Git, xây dựng module đọc CSV và sinh dữ liệu tổng hợp có seed, bổ sung kiểm thử và viết mục 1 báo cáo. | data/sample.csv, src/data.cpp, tests/test_data.cpp, report/01_tong_quan.md | py -3 scripts/build.py: 5/5 test đạt |
| 04/12 | Lưu Thành Long - 20227131  | A1 tích vô hướng tuần tự và OpenMP reduction,  test tích vô hướng | src/dot.cpp, src/cli.hpp, src/cli_dot.cpp, src/main.cpp, tests/test_dot.cpp, report/03_a1.md | Test đạt, score serial = omp |
| 05/12 | Nguyễn Minh Huy | Rà soát tồn đọng Ngày 2; bỏ dòng trống đầu mã dữ liệu, sửa chú thích test dữ liệu, bảng README, tổng quan và nhật ký; cài đặt Random (Fisher–Yates), K-means++ (D²); bổ sung bốn test khởi tạo và trường hợp biên; hoàn thiện mục 4; biên dịch, kiểm thử và thao tác Git với hỗ trợ Codex được khai trong AI_USAGE mục 4. | src/init.cpp, tests/test_init.cpp, report/04_kmeans.md; src/data.cpp, tests/test_data.cpp, report/01_tong_quan.md, README.md, AI_USAGE.md, CONTRIBUTIONS.md | py -3 scripts/build.py: 12/12 test đạt, BUILD OK, không có cảnh báo GCC; 8 test cũ còn đạt. Log cục bộ: build/ngay4-baseline.log, build/ngay4-validation.log. |
| 06/12 | Lưu Thành Long - 20227131  | K-means tuần tự và chế độ local, hàm kiểm tra, test K-means, thêm ví dụ tính tay 6 điểm, thử bỏ rào và đổi lịch chia để kiểm chứng | include/parallel_lab.hpp, src/kmeans.cpp, tests/kmeans_check.hpp, tests/test_kmeans.cpp | 16/16 test đạt nhưng nếu bỏ rào sau bước gán thì 13/16 |
| 07/12 | Nguyễn Minh Huy – 20227020 – NguyenMinhHuy3010 | Triển khai atomic và array-section reduction; ba test đồng bộ và stress 36 lượt; tạo lệnh A2 với các phạm vi đo, xuất nhãn/trace; xử lý cảnh báo master bằng masked; hoàn thiện báo cáo 5.3–5.5 và 6.1, nhật ký AI. Codex hỗ trợ trực tiếp theo AI_USAGE mục 6; Huy cần đọc, tái lập và duyệt. Giữ nguyên logic serial/local và 16 test cũ; không viết thay 5.1–5.2 của Long. | src/kmeans.cpp, tests/test_kmeans_sync.cpp, src/cli_kmeans.cpp, src/main.cpp, report/05b_dong_bo.md, report/06_kiem_thu.md, AI_USAGE.md, CONTRIBUTIONS.md | 19/19 test đạt, đủ 36 lượt stress, BUILD OK, không còn cảnh báo GCC; 55 lời gọi CLI được kiểm tra (29 đầu vào sai báo lỗi đúng); A2 mẫu SSE = 4, hai vòng; bốn chế độ trên 100.000 điểm cùng hội tụ sau 11 vòng, SSE khớp dung sai; xuất 100.000 nhãn và 11 dòng trace; A1 và info chạy đúng. Log cục bộ trong build/ngay6-*. Chưa tạo commit – chờ Huy kiểm tra và duyệt trước khi đưa lên GitHub. |
| 08/12 | Lưu Thành Long - 20227131  | Bổ sung thêm cho phần ngày 7/12 của Huy chế độ critical, lịch chia --schedule/--chunk, test lịch chia, script benchmark, kiểm tra race bằng Archer và ca đối chứng, kiểm tra bộ nhớ bằng Valgrind, ASan/UBSan | src/kmeans.cpp, src/cli_kmeans.cpp, src/main.cpp, tests/test_kmeans_sync.cpp, scripts/benchmark.py, results/checks/ | 20/20 test đạt, benchmark --quick 580 lần đo, Archer 0 cảnh báo, Valgrind definitely lost 0, ASan/UBSan 20/20 |
| 09/12 | Nguyễn Minh Huy – 20227020 | Phần Ngày 8 với Codex hỗ trợ trực tiếp theo AI_USAGE mục 8: script thống kê, sáu biểu đồ, kiểm tra SSE/số vòng/hội tụ; script ghép tài liệu; viết mục 2 và 7, metadata và mẫu Word. Huy cần tự rà soát, tái lập và duyệt. | scripts/phan_tich.py, scripts/kiem_thu_phan_tich.py, scripts/tao_bao_cao.py, report/02_co_so.md, report/07_thuc_nghiem.md, report/thong_tin.yaml, report/mau_dinh_dang.docx, report/Bao_cao_KMeans_OpenMP.docx | C++ 20/20, Python 5 nhóm test đạt; perf 580 mẫu/116 cấu hình, 70 A2 song song đều khớp serial, không thiếu baseline; conv 40 mẫu, sáu hình mở được; đối chiếu độc lập hai cấu hình khớp. Dữ liệu thử cục bộ trong results/thu_day8 và results/thu_day8_hoitu, không phải kết quả chính thức. Bản nháp Ngày 8; phần kiểm tra trực quan Word còn cần Huy thực hiện. |
| 10/12 | Lưu Thành Long - 20227131  | Chạy thực nghiệm chính thức trên máy (1–12 luồng) và bộ hội tụ, phân tích bằng phan_tich.py, thí nghiệm cờ biên dịch -O2/-O3/-march=native | results/may_tv1/, results/may_tv1_hoitu/ | 580 lần đo, 116 cấu hình, a2_mismatch_vs_serial = 0, 6 biểu đồ, 400 vòng thì 20/20 lần hội tụ |
| 11/12 | TV2 | | | |

Ghi chú Ngày 8: bản nháp Word đã tạo bằng Pandoc 3.9, ghép bảy tệp chương hiện có; kiểm tra XML xác nhận 11 bảng, 34 công thức OMML, A4, Times New Roman 13. Chưa xem trực quan từng trang do Word automation không chạy trong phiên. Long cần bổ sung `05_thiet_ke_song_song.md`, `06b_kiem_chung_dong.md`; Huy mở Word cập nhật mục lục và rà soát các nhận xét lịch sử trong chương cũ trước khi nộp. Kết quả chính thức và slide thuộc Ngày 9–10.

## Tổng kết đóng góp

Điền vào Ngày 10.

| Thành viên | Phần chịu trách nhiệm | Commit |
|---|---|---|
| TV1 | | |
| TV2 | | |

Ngày tạo kho: 02/12/2026. Mỗi thành viên đã tự chạy test và giải thích được phần mình phụ trách, đồng thời nắm được phần của người còn lại ở mức tổng quan.
