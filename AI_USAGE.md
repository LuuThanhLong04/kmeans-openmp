# Minh bạch việc sử dụng AI

Theo mẫu trong đề (mục B.2). Mỗi lần dùng AI thêm một mục mới, ngay trong ngày sử dụng. Các chỗ `[...]` nhóm điền theo thực tế.

## Lịch sử

### 1
- **Thời gian:** 02/12/2026
- **Người sử dụng:** Lưu Thành Long - 20227131
- **Công cụ/mô hình:** Claude
- **Mục đích:** Giải thích kiến thức, lập kế hoạch hoàn thiện bài tập lớn cho 2 thành viên.
- **Prompt hoặc tóm tắt prompt:** Lập toàn bộ kế hoạch để hoàn thành bài tập lớn cho nhóm 2 thành viên đảm bảo chia đều công việc cho mỗi người. Cho một file word chi tiết các bước cần thực hiện để hoàn thành nhiệm vụ của thành viên đó của ngày hôm đó.
- **Kết quả:** Lịch để hoàn thành đồ án bài tập tính toán song song và các file hướng dẫn và mã nguồn cho các file trong dự án và các tệp mẫu README, AI_USAGE, CONTRIBUTIONS, `.gitignore`.
- **Phần đã sử dụng:** Dùng code các tệp `include/parallel_lab.hpp`, `src/main.cpp`, `tests/test_util.hpp`, `tests/test_main.cpp`, `scripts/build.py`, `scripts/requirements.txt` và phần dùng ở các ngày sau ghi ở mục của ngày đó.
- **Chỉnh sửa của nhóm:** Không có chỉnh sửa
- **Kiểm chứng:** Build không có cảnh báo và test đạt
- **Commit/issue liên quan:** commit khởi tạo cho ngày 02/12/2026


### 2
- **Thời gian:** 03/12/2026
- **Người sử dụng:** Nguyễn Minh Huy - 20227020
- **Công cụ/mô hình:** Claude (Long sử dụng để hỗ trợ xây dựng tài liệu hướng dẫn Ngày 2, Huy tham khảo tài liệu); ChatGPT (Huy trực tiếp sử dụng).
- **Mục đích:** Tham khảo hướng dẫn triển khai chức năng đọc CSV, sinh dữ liệu tổng hợp và kiểm thử cho bài toán K-means; hỗ trợ thiết lập môi trường lập trình, xử lý lỗi biên dịch và hoàn thiện phần tổng quan đề tài trong báo cáo.
- **Prompt hoặc tóm tắt prompt:** Huy sử dụng tài liệu hướng dẫn Ngày 2 do Long cung cấp, không trực tiếp nhập prompt cho Claude. Với ChatGPT, Huy đặt câu hỏi về cách cấu hình GCC/MSYS2 trên Windows, thiết lập biến môi trường PATH, xử lý lỗi khi biên dịch và chạy kiểm thử, chuẩn hóa định dạng mã nguồn, đồng thời nhờ hỗ trợ xây dựng nội dung mục 1 của báo cáo theo yêu cầu đề tài K-means song song.
- **Kết quả:** Mã nguồn mẫu cho chức năng đọc dữ liệu CSV, sinh dữ liệu tổng hợp và các bài kiểm thử được lấy từ tài liệu hướng dẫn Ngày 2 của nhóm. ChatGPT hỗ trợ giải thích cách cấu hình môi trường, xác định và xử lý lỗi khi biên dịch, kiểm tra đường dẫn tệp dữ liệu, chỉnh sửa định dạng mã nguồn và hoàn thiện mục 1 báo cáo gồm: 1.1 Mục tiêu, 1.2 Câu hỏi thực nghiệm, 1.3 Phạm vi và 1.4 Tổ chức mã nguồn.
- **Phần đã sử dụng:** `src/data.cpp`, `tests/test_data.cpp`, `data/sample.csv` (tham khảo tài liệu hướng dẫn Ngày 2); nội dung tổng quan trong `report/01_tong_quan.md` và hướng dẫn xử lý lỗi môi trường từ ChatGPT.
- **Chỉnh sửa của nhóm:** Huy đưa mã nguồn và dữ liệu mẫu từ tài liệu hướng dẫn vào đúng cấu trúc dự án, kiểm tra và điều chỉnh đường dẫn tệp CSV, loại bỏ các dòng trống thừa trong mã nguồn, sửa lỗi ký tự phát sinh khi sao chép, đồng thời rà soát và chỉnh sửa nội dung báo cáo cho phù hợp với đề tài và phân công của nhóm.
- **Kiểm chứng:** Huy đã biên dịch và chạy bộ kiểm thử bằng `py -3 scripts/build.py`, có kết quả 5/5 bài kiểm thử đạt và `BUILD OK` trong quá trình triển khai. Sau khi chỉnh sửa định dạng mã nguồn, đã kiểm tra lại quá trình biên dịch bằng GCC. Các thay đổi được đối chiếu trước khi đưa lên GitHub.
- **Commit/issue liên quan:** `a76d994` (thêm dữ liệu và kiểm thử), `7570325`, `9138b05`, `659e4a6`, `4b475db`, `31aa714`, `c54c1e1` (các cập nhật ngày 03/12/2026).


### 3
- **Thời gian:** 04/12/2026
- **Người sử dụng:** Lưu Thành Long - 20227131
- **Công cụ/mô hình:** Claude
- **Mục đích:** Làm bài chung tích vô hướng của hai vecto theo hướng dẫn của Claude, hỏi thêm khi gặp chỗ chưa hiểu.
- **Prompt hoặc tóm tắt prompt:** Nhờ Claude hướng dẫn từng bước viết code và chạy thử, hỏi cách đọc kết quả sau khi chạy. Nhờ Claude đối chiếu kế hoạch với các bài giảng của môn, rồi bổ sung vào kế hoạch các ngày sau cho đầy đủ hơn.
- **Kết quả:** Code của 5 tệp cho bài tích vô hướng, dàn ý mục 3 báo cáo, giải thích cách chạy và cách đọc kết quả.
- **Phần đã sử dụng:**
  - `src/dot.cpp`: hàm tính tích vô hướng, có bản chạy tuần tự và bản chạy song song bằng OpenMP.
  - `src/cli.hpp`: các hàm dùng chung khi chạy từ dòng lệnh (đọc tham số, bấm giờ, lấy median, in kết quả).
  - `src/cli_dot.cpp`: lệnh `a1` để chạy bài tích vô hướng, đo riêng thời gian tạo dữ liệu, tạo luồng và tính toán.
  - `src/main.cpp`: thêm lệnh `a1`, báo lỗi rõ ràng khi gõ sai tham số.
  - `tests/test_dot.cpp`: 3 test cho tích vô hướng của 2 vecto.
- **Chỉnh sửa của nhóm:** Không sửa code Claude đưa ra, bổ sung thêm mục trong AI_USAGE và cập nhật CONTRIBUTIONS.
- **Kiểm chứng:** Chạy `py -3 scripts/build.py`: 8/8 test đạt. Chạy lệnh `a1` với 10 triệu phần tử với 2, 4, 8 luồng và 10 000 phần tử: kết quả tuần tự và song song gần như là tương đương và chỉ lệch rất nhỏ ở số rất xa sau dấu phẩy.
- **Commit/issue liên quan:** Commit ngày 04/12/2026 "Thêm tích vô hướng hai vecto".



### 4

- **Thời gian:** 05/12/2026
- **Người sử dụng:** Nguyễn Minh Huy - 20227020 - NguyenMinhHuy3010.
- **Công cụ/mô hình:** Claude (Long sử dụng để chuẩn bị hướng dẫn và mã mẫu, theo lịch 10 ngày và nhật ký của nhóm); ChatGPT (Huy dùng phân tích công việc và xây dựng prompt theo thông tin Huy cung cấp); Codex (tác nhân trực tiếp thực hiện trong phiên này).
- **Mục đích:** Hoàn thành phần Ngày 4: rà soát tồn đọng Ngày 2, cài đặt Random và K-means++, kiểm thử, soạn mục 4 báo cáo và thực hiện Git theo yêu cầu của Huy.
- **Prompt hoặc tóm tắt prompt:** Đọc tệp mục tiêu do Huy cung cấp; đối chiếu hướng dẫn `Ngay04_0512_TV2_KhoiTaoTam.docx`, lịch 10 ngày và `KiemTra_0312_Commit_TV1_TV2.docx` trong gói `TTSSnew- 12.5.zip` với kho hiện tại; bảo toàn phần Ngày 3 của Long; triển khai, kiểm chứng rồi tạo commit riêng có tên tiếng Việt có dấu và push. Yêu cầu trực tiếp của Huy về commit riêng được ưu tiên so với quy ước một commit mỗi ngày trong tài liệu; không sửa lịch sử cũ.
- **Kết quả:** Mã mẫu Random (Fisher–Yates), K-means++ (D²), bốn test và dàn ý mục 4 lấy từ tài liệu Ngày 4 do Long cung cấp, có nguồn hỗ trợ Claude theo lịch của nhóm. Codex tích hợp và điều chỉnh mã, mở rộng kiểm thử, soạn nội dung báo cáo bằng tiếng Việt, sửa các lỗi hiện còn và chuẩn bị các commit. Không ghi nhận ChatGPT là nguồn tạo mã mẫu này.
- **Phần đã sử dụng:** `src/init.cpp`, `tests/test_init.cpp`, `report/04_kmeans.md`; chỉnh chú thích trong `tests/test_data.cpp`, khoảng trắng bảng `README.md`, thuật ngữ và kế hoạch `critical` trong `report/01_tong_quan.md`; cập nhật nhật ký và đóng góp. `src/data.cpp` chỉ bỏ dòng trống đầu tệp; `tests/test_data.cpp` cũng bỏ dòng trống đầu để chú thích nằm ở dòng 1. Giữ nguyên thuật toán dữ liệu và nội dung test cũ. `scripts/build.py` đã tự tìm tệp mới và xử lý PATH nên không cần sửa.
- **Chỉnh sửa của nhóm:** Trong phiên được Huy giao, Codex bổ sung kiểm tra tràn N·D, kích thước dữ liệu, phương pháp, NaN/Inf; dùng `long double` và chuẩn hóa trọng số để giảm nguy cơ tràn số; giữ bất biến không chọn lại chỉ số. Bốn test được mở rộng với nhiều seed, K = N, điểm trùng, đầu vào sai và kiểm tra tỷ lệ D². Mục 4 do Codex hỗ trợ soạn theo dàn ý, có đối chiếu API; không khai rằng Huy đã tự viết hoặc đã trả lời câu hỏi bảo vệ. Mục Ngày 2 của Huy được sửa `-**` và `Ccommit`, bổ sung các mã commit đã có. Giữ nguyên các mục của Long và cách đánh số hiện hữu, thêm mục 4 nối tiếp mục 3. Không suy đoán công cụ đã thực hiện thay đổi build hoặc tách commit ngày 03/12 chỉ từ lịch sử Git.
- **Kiểm chứng:** Chạy thực tế `py -3 scripts/build.py`: đầu vào 8/8 test đạt; sau thay đổi 12/12 test đạt và `BUILD OK`, không có cảnh báo với GCC UCRT64, C++17, `-Wall -Wextra -fopenmp -O3`. Bốn test mới giữ đúng tên trong hướng dẫn; kiểm tra cả hai phương pháp với K = 0, K > N, dữ liệu không hợp lệ và nhánh tổng D² bằng 0. Vì API chỉ trả tọa độ, test kiểm tra số lần xuất hiện của từng hàng; việc không lặp chỉ số còn được đối chiếu trực tiếp qua Fisher–Yates và `chosen`. Lệnh A1 của Long với 1.000.000 phần tử, 2 luồng chạy thành công. Log Terminal lưu cục bộ ở `build/ngay4-baseline.log` và `build/ngay4-validation.log`, không đưa sản phẩm build vào Git. Không chạy benchmark K-means hoặc tuyên bố đã kiểm chứng các chức năng Ngày 5–6.
- **Commit/issue liên quan:** Các commit ngày 05/12 của Huy với tiêu đề “Cài đặt khởi tạo tâm Random và K-means++”, “Bổ sung kiểm thử khởi tạo tâm”, “Hoàn thiện lý thuyết thuật toán K-means”, “Chuẩn hóa mã nguồn xử lý dữ liệu”, “Chuẩn hóa kiểm thử dữ liệu”, “Hiệu chỉnh phần tổng quan đề tài”, “Hoàn thiện thông tin thành viên”, “Cập nhật nhật ký sử dụng AI ngày 05/12”, “Cập nhật đóng góp của Huy ngày 05/12”. Không tạo issue mới.


### 5
- **Thời gian:** 06/12/2026
- **Người sử dụng:** Lưu Thành Long - 20227131
- **Công cụ/mô hình:** Claude
- **Mục đích:** Làm K-means tuần tự và song song kiểu local theo hướng dẫn của Claude, hỏi thêm khi chưa hiểu.
- **Prompt hoặc tóm tắt prompt:** Nhờ Claude kiểm tra phần trước đó của Huy trên GitHub và hướng dẫn từng bước làm để hoàn thành nhiệm vụ công việc đã được phân chia sẵn cho từng thành viên trong ngày hôm đó, nhờ gợi ý thử nghiệm để hiểu vai trò của rào và lịch chia, nhờ tính tay và viết thêm một ví dụ test 6 điểm.
- **Kết quả:** Code của 4 tệp cho K-means, ví dụ test 6 điểm, giải thích cách làm và gợi ý thử nghiệm.
- **Phần đã sử dụng:**
  - `include/parallel_lab.hpp`: thêm chế độ critical vào danh sách chế độ.
  - `src/kmeans.cpp`: K-means tuần tự và song song local.
  - `tests/kmeans_check.hpp`, `tests/test_kmeans.cpp`: kiểm thử K-means.
  - Ví dụ 6 điểm thêm vào test tính tay `kmeans_vi_du_tinh_tay_4_diem`. Claude tính tay và viết, Long đối chiếu lại phép tính và chạy thử.
- **Chỉnh sửa của nhóm:** Không sửa thuật toán mà Claude đưa ra. Tự sửa tạm code để kiểm chứng rồi trả lại như cũ (ghi ở mục Kiểm chứng).
- **Kiểm chứng:** 16/16 test đạt. Thử bỏ rào sau bước gán (thêm nowait): 3 lần chạy đều 13/16, ba test K-means sai và nếu trả lại rào thì 16/16. Đổi lịch chia sang dynamic, 1: vẫn 16/16. Thêm ví dụ 6 điểm: vẫn 16/16.
- **Commit/issue liên quan:** Các commit ngày 06/12/2026.

## Tuyên bố
Nhóm chịu trách nhiệm về tính đúng đắn, bản quyền, số liệu thực nghiệm và mọi nội dung đã nộp.
