# 7. Thiết kế thực nghiệm

## 7.1. Môi trường thực nghiệm chính thức

| Mục | Giá trị |
|---|---|
| CPU | Intel Core i5-12400F |
| Số lõi vật lý | 6 |
| Số luồng logic | 12 |
| RAM | 15,85 GiB |
| Hệ điều hành | Windows 11, build 10.0.26300 |
| Trình biên dịch và phiên bản | GCC MinGW-w64 UCRT 13.2.0 (Brecht Sanders r8) |
| Cờ biên dịch thực tế | `-std=c++17 -Wall -Wextra -fopenmp -O3 -DNDEBUG` |
| Phiên bản OpenMP và runtime | `_OPENMP=201511` (OpenMP 4.5), GCC/libgomp; chưa lưu phiên bản DLL riêng |
| GPU | Không sử dụng; chương trình chạy trên CPU |

`scripts/build.py` mặc định dùng C++17, `-Wall -Wextra -fopenmp -O3 -DNDEBUG`. Cờ thực tế của từng lần đo phải lấy từ build.json được lưu trong environment.json; không mặc định rằng mọi bộ đo dùng cùng phiên bản GCC hoặc OpenMP. Thông tin máy Huy trong lần thử Ngày 8 không thay cho máy TV1.


Nguồn: `results/may_tv1/environment.json` và ảnh `results/may_tv1/task_manager_cpu.png`; không lấy cấu hình máy Huy.

## 7.2. Ma trận thí nghiệm

Ma trận dưới đây đối chiếu với `perf_jobs` và `convergence_jobs` trong `scripts/benchmark.py`. Gọi P là danh sách số luồng hợp lệ được sắp tăng: mặc định 1, 2, 4, 6, 8, 12, loại số vượt CPU logic của máy và luôn giữ 1. Gọi top là phần tử cuối P, mid là P[len(P)//2]. Không mặc định 6 chính là số lõi vật lý trên mọi máy.

Cấu hình A2 cơ sở: N = 100.000, D = 12, K = 8, K-means++, seed khởi tạo 42, tối đa 80 vòng, static chunk 0, không giới hạn CPU. Mọi khối hiệu năng có serial một luồng với cùng tham số làm baseline.

| Nhóm | Tham số thay đổi | Tham số cố định | Mục đích |
|---|---|---|---|
| a1_scale | N = 100.000; 1.000.000; 10.000.000; serial và omp với p thuộc P | Seed dữ liệu 2026, 10 lần kernel/tiến trình | Khả năng mở rộng A1 |
| a2_scale | N = 10.000; 100.000; 1.000.000; serial và local với p thuộc P | Các tham số A2 cơ sở còn lại | Khả năng mở rộng A2 |
| a2_sync | Local, atomic, reduction, critical với p thuộc P; serial | A2 cơ sở | Chi phí xử lý tranh chấp |
| a2_sched | Local với static/0, dynamic/1, dynamic/1000, guided/0; p thuộc tập {mid, top}; serial | A2 cơ sở ngoài lịch và p | Chi phí cấp phát công việc |
| a2_dim | D = 4, 12, 24; serial và local p = top | A2 cơ sở ngoài D | Ảnh hưởng số chiều |
| a2_k | K = 4, 8, 16; serial và local p = top | A2 cơ sở ngoài K; dữ liệu vẫn có 8 nhóm sinh | Ảnh hưởng số cụm |
| a2_init | Random/K-means++, seed 42–46; serial và local p = top | A2 cơ sở ngoài khởi tạo và seed | SSE và số vòng phụ thuộc tâm đầu |
| a2_cpu | c = 1, 2, 4, 6 nếu c không vượt CPU logic và top; serial và local p = c | A2 cơ sở, affinity c CPU logic cho cả baseline | Ảnh hưởng tài nguyên được phép dùng |
| conv | D = 4, 12; Random/K-means++; seed 42–46; trần 80/400 | N = 100.000, K = 8, serial p = 1 | Phân biệt đạt ngưỡng và chạm trần |

Khối a2_cpu cần psutil; affinity giới hạn CPU logic, không bảo đảm chọn đúng c lõi vật lý. Với P mặc định đầy đủ, mid = 6 và top = 12. Ở chế độ `--quick`, A1 dùng N = 10.000; 100.000; 1.000.000, A2 scale dùng 2.000; 10.000; 50.000; các khối quét và conv dùng N = 10.000. Những giá trị này chỉ rút ngắn thời gian kiểm thử pipeline.

## 7.3. Quy trình đo và phân tích

Bộ perf chạy mỗi cấu hình một lần khởi động rồi bỏ kết quả. Sau đó chạy năm lượt đo, mỗi lượt xáo trộn thứ tự bằng bộ sinh Python seed 2026. Mỗi lần gọi là tiến trình mới; điều này tách trạng thái tiến trình nhưng không loại hết ảnh hưởng cache hệ điều hành, nhiệt độ hoặc tải nền. Benchmark kiểm tra số luồng thực tế bằng số yêu cầu, ghi raw.partial.csv rồi đổi thành raw.csv khi hoàn tất.

Trong mỗi tiến trình song song, chương trình khởi động nhóm OpenMP bằng công việc thực trước khi đo compute; chi phí được ghi ở runtime_ms. A1 lặp kernel 10 lần và lấy median làm compute_ms. Total A1 bằng prepare + runtime + median kernel, không phải thời gian thực của cả 10 lần kernel. A2 đo total trực tiếp từ trước chuẩn bị dữ liệu đến sau K-means.

| Mốc | Nội dung |
|---|---|
| prepare_ms | Sinh véc-tơ hoặc điểm tổng hợp |
| io_ms | Đọc CSV nếu dùng dữ liệu từ tệp |
| runtime_ms | Khởi động nhóm luồng; serial bằng 0 |
| init_ms | Chọn tâm Random hoặc K-means++ |
| compute_ms | A1: median kernel; A2: lời gọi Lloyd gồm gán lại cuối và đếm cụm rỗng |
| assign_ms, update_ms | Tổng thời gian các pha trong vòng Lloyd; có cả chi phí đồng bộ tương ứng |
| total_ms | Phạm vi tổng như mô tả ở trên; không gồm ghi nhãn/trace ra đĩa |

Assign + update không nhất thiết bằng compute vì còn lần gán cuối và các chi phí khác. Thời gian mỗi vòng trong summary là compute_median / iterations_median khi số vòng khác 0.

A1 sinh hai véc-tơ theo phân phối đều U(-1,1). A2 sinh tám trọng tâm, mỗi tọa độ theo U(-2,5;2,5), chọn nhóm ngẫu nhiên đều cho từng điểm rồi cộng nhiễu Gauss trung bình 0, độ lệch chuẩn 1,25 vào mỗi tọa độ. Seed dữ liệu là 2026, độc lập với seed chọn tâm. Khi thay K, số nhóm sinh vẫn bằng 8. Ngưỡng dừng là độ dịch tâm lớn nhất không quá 0,001. Đạt ngưỡng đúng vòng cuối vẫn tính là hội tụ.

`phan_tich.py` nhóm theo block, task, mode, n, p, d, k, init, seed, max_iters, cpus, schedule, chunk. Script tính median, Q1/Q3 inclusive, IQR, min–max; dùng serial p = 1, static chunk 0 cùng mọi tham số còn lại để tính speedup compute/total, efficiency và Karp–Flatt như mục 2.4. Thiếu baseline hoặc thời gian không đủ điều kiện chia thì chỉ số để trống kèm lý do, không dùng dữ liệu khối khác.

Kiểm tra A2 dùng dung sai $|SSE-SSE_{serial}|\leq10^{-6}\max(1,|SSE_{serial}|)$ theo hướng dẫn Ngày 8, đồng thời yêu cầu số vòng và trạng thái hội tụ trùng nhau. Script đối chiếu từng lần đo với baseline nhất quán, tránh việc median che một lần chạy sai. Trạng thái thiếu baseline hoặc baseline không nhất quán được phân biệt với khớp và không khớp.

Bộ conv chạy một lần cho mỗi cấu hình vì dùng để kiểm tra chất lượng hội tụ, không ước lượng hiệu năng. Hai giới hạn 80 và 400 giữ nguyên dữ liệu và tâm đầu để xem trường hợp dừng vì hết vòng có đạt ngưỡng khi chạy lâu hơn hay không. Trace ghi SSE trước cập nhật và độ dịch tâm sau mỗi vòng; SSE trace không phải SSE cuối sau lần gán lại. Biểu đồ gồm số vòng của hai giới hạn và độ dịch tâm trên trục log với ngưỡng 0,001. Giá trị dịch bằng 0 không biểu diễn được trên trục log và không được thay bằng dữ liệu giả.

## 7.4. Giới hạn và nguyên tắc diễn giải

Dữ liệu `results/thu_day8` và `results/thu_day8_hoitu` được Codex chạy thực tế trên máy Huy theo yêu cầu ngày 09/12/2026 để kiểm tra script. Đây không phải số liệu chính thức và không phải xác nhận Huy đã tự tái lập. Số liệu chính thức do Long cung cấp trong commit `cd57551` ngày 10/12/2026 được dùng cho kết luận chương 10; chương 8–9 đang chờ Long bổ sung. Metadata ghi thời điểm perf 2026-12-09T12:58:39; cần Long xác nhận ngày đo/đồng hồ máy, không tự sửa metadata.

Cần giữ nguồn điện, tải nền, cờ biên dịch và môi trường runtime nhất quán trong một phép so. Khi hai median gần nhau nhưng IQR lớn, chưa đủ căn cứ kết luận phương án nào nhanh hơn. Số liệu hội tụ, SSE và thời gian phải được xét cùng nhau; không đánh đổi tính đúng để có speedup cao. Theo lựa chọn của Huy, giữ thiếu các mục 5.1–5.2, 6.2–6.3 và chương 8–9 để Long bổ sung; không thay bằng nội dung Codex soạn.
