# Minh bạch việc sử dụng AI

Theo mẫu trong đề (mục B.2). Mỗi lần dùng AI thêm một mục mới, ngay trong ngày sử dụng. Các chỗ `[...]` nhóm điền theo thực tế.

## Lịch sử

### 3
- **Thời gian:** 02/12/2026
- **Người sử dụng:** [Lưu Thành Long, 20227131]
- **Công cụ/mô hình:** Claude 
- **Mục đích:** Giải thích kiến thức, lập kế hoạch hoàn thiện bài tập lớn cho 2 thành viên.
- **Prompt hoặc tóm tắt prompt:** "Lập toàn bộ kế hoạch để hoàn thành bài tập lớn cho nhóm 2 thành viên đảm bảo chia đều công việc cho mỗi người. Cho một file word chi tiết các bước cần thực hiện để hoàn thành nhiệm vụ của thành viên đó của ngày hôm đó.
- **Kết quả:** Lịch để hoàn thành đồ án bài tập tính toán song và các file hướng dẫn và mã nguồn cho các file trong dự án và các tệp mẫu README, AI_USAGE, CONTRIBUTIONS, `.gitignore`.
- **Phần đã sử dụng:** từng phần được ghi ở các mục sau, theo ngày thực hiện.
- **Chỉnh sửa của nhóm:** ghi ở các mục sau
- **Kiểm chứng:** ghi ở các mục sau
- **Commit/issue liên quan:** commit khởi tạo cho ngày 02/12/2026


### 4
-**Thời gian:** 03/12/2026
- **Người sử dụng:** [Nguyễn Minh Huy, 20227020]
- **Công cụ/mô hình:** Claude (Long sử dụng để hỗ trợ xây dựng tài liệu hướng dẫn Ngày 2, Huy tham khảo tài liệu); ChatGPT (Huy trực tiếp sử dụng).
- **Mục đích:** Tham khảo hướng dẫn triển khai chức năng đọc CSV, sinh dữ liệu tổng hợp và kiểm thử cho bài toán K-means; hỗ trợ thiết lập môi trường lập trình, xử lý lỗi biên dịch và hoàn thiện phần tổng quan đề tài trong báo cáo.
- **Prompt hoặc tóm tắt prompt:** Huy sử dụng tài liệu hướng dẫn Ngày 2 do Long cung cấp, không trực tiếp nhập prompt cho Claude. Với ChatGPT, Huy đặt câu hỏi về cách cấu hình GCC/MSYS2 trên Windows, thiết lập biến môi trường PATH, xử lý lỗi khi biên dịch và chạy kiểm thử, chuẩn hóa định dạng mã nguồn, đồng thời nhờ hỗ trợ xây dựng nội dung mục 1 của báo cáo theo yêu cầu đề tài K-means song song.
- **Kết quả:** Mã nguồn mẫu cho chức năng đọc dữ liệu CSV, sinh dữ liệu tổng hợp và các bài kiểm thử được lấy từ tài liệu hướng dẫn Ngày 2 của nhóm. ChatGPT hỗ trợ giải thích cách cấu hình môi trường, xác định và xử lý lỗi khi biên dịch, kiểm tra đường dẫn tệp dữ liệu, chỉnh sửa định dạng mã nguồn và hoàn thiện mục 1 báo cáo gồm: 1.1 Mục tiêu, 1.2 Câu hỏi thực nghiệm, 1.3 Phạm vi và 1.4 Tổ chức mã nguồn.
- **Phần đã sử dụng:** `src/data.cpp`, `tests/test_data.cpp`, `data/sample.csv` (tham khảo tài liệu hướng dẫn Ngày 2); nội dung tổng quan trong `report/01_tong_quan.md` và hướng dẫn xử lý lỗi môi trường từ ChatGPT.
- **Chỉnh sửa của nhóm:** Huy đưa mã nguồn và dữ liệu mẫu từ tài liệu hướng dẫn vào đúng cấu trúc dự án, kiểm tra và điều chỉnh đường dẫn tệp CSV, loại bỏ các dòng trống thừa trong mã nguồn, sửa lỗi ký tự phát sinh khi sao chép, đồng thời rà soát và chỉnh sửa nội dung báo cáo cho phù hợp với đề tài và phân công của nhóm.
- **Kiểm chứng:** Huy đã biên dịch và chạy bộ kiểm thử bằng `py -3 scripts/build.py`, có kết quả 5/5 bài kiểm thử đạt và `BUILD OK` trong quá trình triển khai. Sau khi chỉnh sửa định dạng mã nguồn, đã kiểm tra lại quá trình biên dịch bằng GCC. Các thay đổi được đối chiếu trước khi đưa lên GitHub.
- **Commit/issue liên quan:** Ccommit khởi tạo cho ngày 03/12/2026.



## Tuyên bố
Nhóm chịu trách nhiệm về tính đúng đắn, bản quyền, số liệu thực nghiệm và mọi nội dung đã nộp.
