# 1. Tổng quan đề tài

## 1.1. Mục tiêu

Báo cáo gồm hai phần: bài A1 là tính tích vô hướng của hai véc-tơ và bài A2 là phân cụm K-means theo chủ đề 6. Với bài A1, nhóm đã cài đặt cách tính tuần tự và cách tính song song bằng OpenMP để kiểm tra kết quả và so sánh thời gian thực hiện.

Ở bài A2, đầu vào là N điểm dữ liệu, mỗi điểm có D chiều; nhiệm vụ là chia các điểm vào K cụm. Nhóm sử dụng thuật toán K-means theo cách lặp Lloyd, gồm hai bước chính: gán mỗi điểm vào tâm gần nhất và tính lại tâm từ các điểm thuộc cụm đó. Chất lượng phân cụm được đánh giá qua tổng bình phương khoảng cách từ các điểm đến tâm cụm (SSE).

Nhóm song song hóa bước gán và cập nhật tâm trong Local/Atomic/Critical; Reduction cập nhật tâm tuần tự sau gộp. Riêng bước cập nhật tâm cần xử lý trường hợp nhiều luồng cùng cộng tọa độ vào một cụm, vì vậy nhóm cài đặt bốn cách: cộng dồn riêng theo luồng (`local`), dùng `atomic`, dùng `reduction` trên mảng và dùng `critical`. API hiện có đủ năm chế độ, gồm cả serial làm baseline. Việc phân chia công việc và tổ chức tính toán được trình bày theo quy trình PCAM trong các phần tiếp theo.

## 1.2. Câu hỏi thực nghiệm

Câu hỏi đầu tiên là chương trình song song nhanh hơn chương trình tuần tự trong trường hợp nào. Nhóm sẽ thay đổi kích thước dữ liệu và số luồng để xem thời gian chạy, speedup và efficiency biến đổi ra sao; đồng thời kiểm tra việc tăng số luồng có còn hiệu quả khi dữ liệu nhỏ hay không.

Đối với K-means, nhóm muốn so sánh chi phí của bốn cách cộng dồn `local`, `atomic`, `reduction` và `critical` khi chạy trên cùng dữ liệu và cùng số luồng. Qua đó, nhóm sẽ xem cách tránh tranh chấp giữa các luồng ảnh hưởng thế nào đến thời gian cập nhật tâm và kết quả tính toán.

Ngoài số điểm N, nhóm sẽ thay đổi số chiều D, số cụm K và cách chọn tâm ban đầu (Random, K-means++). Các trường hợp được so sánh không chỉ bằng thời gian chạy mà còn bằng SSE, số vòng lặp và việc thuật toán dừng do hội tụ hay do đạt giới hạn vòng lặp.

## 1.3. Phạm vi

Báo cáo tập trung vào tính toán trên CPU đa lõi với bộ nhớ chia sẻ, sử dụng C++17, OpenMP và trình biên dịch GCC (MinGW-w64) trên Windows. Nhóm dùng khả năng của OpenMP 4.5 cho phần song song, không xây dựng phiên bản GPU. Dữ liệu được lưu bằng kiểu `double`.

Dữ liệu K-means chủ yếu là dữ liệu tổng hợp có `seed` cố định để có thể tạo lại cùng bộ dữ liệu khi kiểm tra các cách cài đặt. Ngoài ra, nhóm có tệp `data/sample.csv` gồm bốn điểm `(0,0)`, `(0,2)`, `(10,10)` và `(10,12)` để thử trên trường hợp nhỏ, dễ tính tay.

Theo yêu cầu thực nghiệm, nhóm sẽ thử ít nhất ba kích thước dữ liệu, trong đó có một kích thước đủ lớn; mỗi cấu hình hiệu năng chạy tối thiểu năm lần (bộ hội tụ riêng chạy một lần/cấu hình) rồi thống kê median và độ phân tán. Thời gian tổng được ghi lại và tách thời gian chuẩn bị, I/O, tính toán khi có thể. Thông số máy chạy thực tế như CPU, số lõi, RAM, hệ điều hành, phiên bản trình biên dịch và cờ tối ưu sẽ được ghi trong phần thực nghiệm.

## 1.4. Tổ chức mã nguồn

Nhóm chia chương trình thành các tệp theo chức năng để hai thành viên có thể thực hiện và kiểm thử từng phần. Bảng dưới đây là phân công cho cả báo cáo; các tệp sẽ được bổ sung dần theo lịch làm việc.

| Tệp hoặc thư mục | Nội dung | Người phụ trách |
|---|---|---|
| `include/parallel_lab.hpp` | Khai báo cấu trúc dữ liệu và giao diện hàm chung | Lưu Thành Long |
| `src/data.cpp` | Sinh dữ liệu tổng hợp và đọc tệp CSV | Nguyễn Minh Huy |
| `src/dot.cpp` | Tính tích vô hướng tuần tự và song song (A1) | Lưu Thành Long |
| `src/init.cpp` | Chọn tâm ban đầu bằng Random và K-means++ | Nguyễn Minh Huy |
| `src/kmeans.cpp` | K-means: tuần tự/local và Critical/lịch chia bổ sung do Long; Atomic/Reduction ban đầu do Huy | Lưu Thành Long và Nguyễn Minh Huy |
| `scripts/` | Build, benchmark do Lưu Thành Long phụ trách; xử lý kết quả và tạo biểu đồ do Nguyễn Minh Huy phụ trách | Lưu Thành Long và Nguyễn Minh Huy |
