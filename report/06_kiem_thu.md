# 6. Cài đặt và kiểm chứng

## 6.1. Bộ kiểm thử

Phần Ngày 6 (07/12/2026) do Huy phụ trách, có Codex hỗ trợ chạy lệnh trên máy và soạn báo cáo. Bộ kiểm thử giữ nguyên 16 bài của các ngày trước, bổ sung đúng ba bài trong `tests/test_kmeans_sync.cpp`. Không sửa test cũ hoặc giảm số lượt stress để đạt mục tiêu. Phần 6.2–6.3 về công cụ kiểm tra race/bộ nhớ thuộc công việc sau, chưa viết trong tệp này.

| Nhóm | Số test đăng ký | Nội dung |
|---|---:|---|
| Dữ liệu (`test_data.cpp`) | 4 | CSV mẫu, đầu vào sai, CRLF/dòng trống, kích thước và tái lập theo seed |
| A1 (`test_dot.cpp`) | 3 | Ví dụ tính tay −27, véc tơ rỗng/một phần tử, tham số sai và so với tổng bằng `long double` |
| Khởi tạo (`test_init.cpp`) | 4 | Random và K-means++ tái lập, chọn không hoàn lại, xác suất D², nhóm tách xa, điểm trùng và đầu vào sai |
| K-means cũ (`test_kmeans.cpp`) | 4 | Serial/local với ví dụ 4 và 6 điểm, cụm rỗng/hòa, K = 1, chạm trần, hội tụ tại vòng cuối và so sánh với serial |
| Đồng bộ mới (`test_kmeans_sync.cpp`) | 3 | Ví dụ 4 điểm cho atomic/reduction, so với serial với hai cách khởi tạo, stress 36 lượt |
| OpenMP (`test_main.cpp`) | 1 | Tạo đúng nhóm 1, 2, 4 luồng |
| Tổng | **19** | **19/19 đạt** |

Test `kmeans_atomic_reduction_vi_du_4_diem` dùng `data/sample.csv` và tâm đầu `(0,0)`, `(10,10)`. Với atomic/reduction và 1, 2, 4 luồng, tâm cuối phải là `(0,1)`, `(10,11)`, nhãn `{0,0,1,1}`, SSE bằng 4, hội tụ sau hai vòng, không có cụm rỗng và số luồng thực tế bằng số yêu cầu.

Test `kmeans_atomic_reduction_giong_tuan_tu` sinh 701 điểm, 5 chiều, 4 nhóm bằng seed 127. Mỗi cách Random/K-means++ chọn 4 tâm bằng seed 42; cùng bộ tâm đó được đưa vào serial và hai chế độ mới với 1, 2, 3, 4 luồng. `check_same` đối chiếu tâm, nhãn, SSE, số vòng và trạng thái hội tụ; test kiểm tra thêm số luồng và số cụm rỗng.

Test `kmeans_stress_k_nho_hon_so_luong` dùng 4.099 điểm, 3 chiều, **6 nhóm sinh dữ liệu nhưng K = 2 cụm cần tìm**, đúng mã trong hướng dẫn Ngày 6. Seed dữ liệu là 901; K-means++ chọn tâm bằng seed 19; trần 125 vòng và ngưỡng 1e-5. Ba chế độ local/atomic/reduction chạy với 2, 3, 4, 8 luồng, mỗi cấu hình lặp ba lần: 4 × 3 × 3 = **36 lượt**. N không chia hết cho các số luồng này; K nhỏ hơn p khi p là 3, 4, 8. Mỗi kết quả đều được so với serial và kiểm tra độc lập. Bộ đếm chỉ tăng sau khi kiểm tra thành công và phải bằng 36 khi kết thúc. Test đã đạt đủ 36 lượt, không bỏ qua lượt lỗi.

Hàm `check_fit` trong `tests/kmeans_check.hpp` tính lại khoảng cách từ từng điểm đến mọi tâm bằng `long double`, kiểm tra nhãn ứng với tâm gần nhất rồi cộng lại SSE. Nó cũng kiểm tra đủ số dòng trace và SSE không tăng vượt dung sai giữa các vòng, kể cả từ trace cuối đến SSE cuối. Đây là phép kiểm tra độc lập bằng cách tính lại, không lấy chính SSE trả về làm chuẩn. Nhãn, số vòng và trạng thái dừng được so chính xác; tâm và SSE dùng điều kiện trong `testing::close`:

```text
|a - b| <= 1e-10 + 1e-9 * max(|a|, |b|)
```

Riêng test số thực A1 truyền cả sai số tuyệt đối và tương đối bằng 1e-9. Kiểm tra song song dùng dung sai vì thay đổi thứ tự cộng có thể làm khác các bit cuối của số thực. SSE không tăng và so sánh đúng với serial giúp phát hiện lỗi, nhưng 36 lượt stress không phải bằng chứng toán học rằng mọi đầu vào đều không có race.

### Môi trường và kết quả build thực tế

Chạy trên Windows, GCC **16.2.0 (Rev7, Built by MSYS2 project)** tại `C:\msys64\ucrt64\bin`, C++17 với `-Wall -Wextra -fopenmp -O3 -DNDEBUG`. `parallel_lab info` trả `_OPENMP=202111`, `compiler=16.2.0`, `omp_get_num_procs=12`, `omp_get_max_threads=12`; không suy ra số lõi vật lý từ các giá trị này.

Alias WindowsApps của `py -3` không khởi chạy được trong phiên. Vì vậy đã gọi Python 3.14 được cài sẵn bằng đường dẫn thực để chạy chính `scripts/build.py`, không thay đổi script hoặc cấu hình hệ thống:

```powershell
$env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH
& 'C:\Users\MYPC\AppData\Local\Python\pythoncore-3.14-64\python.exe' scripts/build.py
```

Bản gốc đạt 16/16 test và tái hiện cảnh báo `master` deprecated. Sau tích hợp, build tự tìm đủ tệp C++ mới, cho kết quả:

```text
PASS kmeans_atomic_reduction_vi_du_4_diem
PASS kmeans_atomic_reduction_giong_tuan_tu
PASS kmeans_stress_k_nho_hon_so_luong
...
19/19 test dat
BUILD OK: C:\Users\MYPC\Downloads\TTSSnew\TTSSnew\kmeans-openmp\build\parallel_lab.exe
```

Không còn cảnh báo GCC sau khi dùng `masked`; không tắt cờ cảnh báo. Log đầy đủ nằm ở `build/ngay6-baseline.log` và `build/ngay6-build.log`. Các tệp dưới `build/` là bằng chứng cục bộ, được `.gitignore` hiện có bỏ qua, không phải nội dung đã đưa lên GitHub.

### Kiểm tra A2 và các phạm vi thời gian

Lệnh mẫu `parallel_lab a2 --csv data/sample.csv --k 2 --mode local --threads 2` trả SSE = 4, iterations = 2, converged = 1, threads = 2 và final_empty = 0. Đọc CSV chỉ ghi vào `io_ms`; sinh dữ liệu chỉ ghi vào `prepare_ms`. Khi có CSV, N và D lấy từ tệp; tham số sinh dữ liệu không quyết định hình dạng CSV. Serial báo một luồng thực tế và runtime_ms = 0 dù truyền `--threads 4`.

| Cột | Phạm vi được đo |
|---|---|
| `prepare_ms` | Sinh dữ liệu tổng hợp |
| `io_ms` | Đọc CSV |
| `runtime_ms` | Chuẩn bị nhóm luồng OpenMP trước khi tính |
| `init_ms` | Chọn tâm bằng Random hoặc K-means++ |
| `compute_ms` | Toàn bộ lời gọi K-means, gồm gán nhãn cuối và đếm cụm rỗng |
| `total_ms` | Đồng hồ từ trước chuẩn bị/đọc dữ liệu đến ngay sau K-means |
| `assign_ms`, `update_ms` | Tổng các mốc gán và cập nhật trong các vòng; cách phân bổ gộp/đồng bộ được giải thích ở mục 5.5 |

Parse/kiểm tra tham số nằm trước mốc bắt đầu. Ghi nhãn, ghi trace và in dòng kết quả nằm sau mốc kết thúc, nên không tính vào `compute_ms` hoặc `total_ms`. Khi bật trace, thao tác thêm bản ghi vào vector trong K-means vẫn thuộc `compute_ms`; chỉ việc ghi ra đĩa được loại ra. `total_ms` được đo trực tiếp, không giả bằng tổng các cột. Kiểm tra CLI đã xác nhận thời gian hữu hạn, không âm, total không nhỏ hơn tổng các phạm vi thành phần và compute không nhỏ hơn assign + update trong các lần chạy này.

Chạy mỗi chế độ một lần với `--threads 4 --n 100000`, các mặc định còn lại: D = 12, K = 8, groups = 8, data-seed = 2026, seed = 42, init = kpp, max-iters = 80, tol = 0.001. Kết quả thực tế:

| Chế độ | Luồng thực tế | SSE (`score`) | Số vòng | Hội tụ | Cụm rỗng cuối | `compute_ms` |
|---|---:|---:|---:|---:|---:|---:|
| serial | 1 | 1848809.5141965947 | 11 | 1 | 0 | 104.2115 |
| local | 4 | 1848809.5141965728 | 11 | 1 | 0 | 59.8005 |
| atomic | 4 | 1848809.5141965733 | 11 | 1 | 0 | 271.7142 |
| reduction | 4 | 1848809.5141965728 | 11 | 1 | 0 | 46.4950 |

SSE của các bản song song lệch khoảng 2,2e-8 so với serial, nhỏ hơn nhiều so với dung sai khoảng 0,00185 ở thang SSE này. Cả bốn cùng hội tụ sau 11 vòng. Thời gian atomic cao hơn trong lần chạy này, phù hợp với khả năng có chi phí tranh chấp. Chưa kết luận phương án nhanh nhất: mỗi cấu hình mới đo một lần, chưa có median, độ phân tán hoặc kiểm soát tải nền. Đây là số liệu Codex chạy thực tế trên máy Huy theo yêu cầu, không khai là Huy đã tự chạy thí nghiệm chính thức; Huy cần tự tái lập trước khi dùng cho phần thực nghiệm nộp bài.

Lệnh xuất local với 100.000 điểm tạo `build/nhan.csv` có tiêu đề `index,cluster` và đủ 100.000 dòng dữ liệu, chỉ số liên tiếp 0–99999, nhãn trong 0–7. `build/trace.csv` có tiêu đề `iteration,sse_before_update,max_center_shift`, đủ 11 dòng dữ liệu, số vòng liên tiếp, giá trị hữu hạn, độ dịch không âm; SSE không tăng vượt dung sai, kể cả so với SSE cuối. Đã kiểm tra bằng bộ đọc CSV, không chỉ xem vài dòng đầu.

Kiểm tra bổ sung qua CLI bao gồm cả hai cách khởi tạo, cả bốn chế độ trên dữ liệu trùng để xác nhận chọn nhãn 0 và ba cụm rỗng; K = 1; chạm trần một vòng; đạt ngưỡng ngay tại vòng cuối. Có **29 trường hợp đầu vào sai** được xác nhận trả mã 2 và thông báo `Loi:`: chế độ/phương pháp sai, số luồng ngoài 1–256, kích thước/seed sai, tol âm/NaN/Inf, tràn kích thước, K vượt N, CSV không tồn tại, tham số lạ/lặp/thiếu giá trị, đường dẫn ghi không tồn tại. Tổng cộng trình kiểm tra cục bộ thực hiện **55 lời gọi CLI** thành công theo kết quả mong đợi; các lời gọi này không tăng số test đăng ký từ 19.

Lệnh A1 cũ vẫn hoạt động với N = 1.000.000, seed = 2026, reps = 3: serial cho 67.70264742193292; OpenMP 4 luồng cho 67.70264742192154, khớp trong dung sai. `info` và `--help` cũng chạy thành công. Mã kiểm tra tái lập nằm tại `build/ngay6-verify.py`, log từng lệnh tại `build/ngay6-cli-log.json`, số liệu đầy đủ tại `build/ngay6-results.json`.

Đã rà soát quyền ghi của mảng tổng, số đếm, tâm, SSE và vị trí các rào; không dùng khóa thủ công và không đặt rào trong nhánh chỉ một phần nhóm luồng đi qua. Chưa chạy Archer, Valgrind hoặc ASan trong Ngày 6, nên không coi các công cụ đó là nguồn xác nhận. Huy cần đọc lại diễn giải đồng bộ, khác biệt phạm vi đo và dữ liệu thực tế trước khi duyệt báo cáo.
