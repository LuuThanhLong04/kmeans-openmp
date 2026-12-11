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


- **Thời gian:** 05/12/2026.
- **Người sử dụng:** Nguyễn Minh Huy – 20227020 – NguyenMinhHuy3010.
- **Công cụ/mô hình:** Claude (tài liệu hướng dẫn do Long cung cấp), ChatGPT và Codex.
- **Mục đích:** Hoàn thành phần Ngày 4 của dự án: cài đặt hai phương pháp khởi tạo tâm Random và K-means++, bổ sung kiểm thử, rà soát mã nguồn Ngày 2 và hoàn thiện mục 4 báo cáo.
- **Prompt hoặc tóm tắt prompt:** Tham khảo tài liệu của Long để tìm hiểu thuật toán Fisher–Yates và K-means++; đối chiếu mã nguồn hiện có, triển khai chức năng khởi tạo tâm, kiểm tra các trường hợp biên và hoàn thiện báo cáo. Sử dụng ChatGPT để phân tích yêu cầu, Codex hỗ trợ triển khai, rà soát mã nguồn và chạy kiểm thử.
- **Kết quả:** Hoàn thiện hai phương pháp khởi tạo tâm Random và K-means++, bổ sung bốn bài kiểm thử và hoàn thành báo cáo mục 4 về thuật toán Lloyd K-means. Chương trình biên dịch thành công, đạt 12/12 bài kiểm thử.
- **Phần đã sử dụng:** Tham khảo mã mẫu và hướng dẫn trong tài liệu của Long; tích hợp vào `src/init.cpp`, bổ sung `tests/test_init.cpp` và `report/04_kmeans.md`. Đồng thời chỉnh sửa một số lỗi trình bày trong `src/data.cpp`, `tests/test_data.cpp`, `README.md`, `report/01_tong_quan.md`. Codex hỗ trợ chỉnh sửa mã, kiểm thử và biên tập báo cáo.
- **Chỉnh sửa của nhóm:** Điều chỉnh mã để phù hợp với cấu trúc dự án, bổ sung kiểm tra tham số đầu vào, xử lý điểm trùng và trường hợp tổng D² bằng 0. Mở rộng kiểm thử với nhiều giá trị seed và các trường hợp biên. Rà soát lại nội dung báo cáo, chuẩn hóa định dạng mã nguồn và giữ nguyên các chức năng đã hoàn thành trước đó.
- **Kiểm chứng:** Biên dịch bằng GCC MSYS2 UCRT64 với C++17 và OpenMP, đạt 12/12 test, không có cảnh báo GCC. Kiểm tra tính tái lập theo seed, khả năng chọn đủ K tâm, xử lý dữ liệu không hợp lệ và điểm trùng. Các bài kiểm thử cũ và lệnh A1 của Long vẫn hoạt động bình thường.
- **Commit/issue liên quan:** Commit ngày 05/12/2026.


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

### 6

- **Thời gian:** 07/12/2026.
- **Người sử dụng:** Nguyễn Minh Huy – 20227020.
- **Công cụ/mô hình:** Claude (tài liệu hướng dẫn do Long cung cấp), ChatGPT và Codex.
- **Mục đích:** Tìm hiểu và hoàn thiện các phương pháp đồng bộ atomic, reduction trong K-means; xây dựng lệnh A2, bổ sung kiểm thử và hoàn thiện nội dung báo cáo được phân công.
- **Prompt hoặc tóm tắt prompt:** Tham khảo tài liệu hướng dẫn Ngày 6 của Long để triển khai hai phương pháp atomic, reduction; bổ sung kiểm thử, kiểm tra tính đúng đắn so với phiên bản tuần tự và hoàn thiện lệnh A2. Sử dụng AI để giải thích những phần chưa rõ, hỗ trợ triển khai, rà soát mã nguồn và chạy kiểm thử.
- **Kết quả:** Hoàn thiện bốn chế độ K-means gồm serial, local, atomic và reduction; bổ sung ba bài kiểm thử, xây dựng lệnh A2 và hoàn thiện báo cáo. Chương trình biên dịch thành công, đạt 19/19 bài kiểm thử.
- **Phần đã sử dụng:** Tham khảo mã mẫu và hướng dẫn trong tài liệu của Long; tích hợp vào `src/kmeans.cpp`, bổ sung `tests/test_kmeans_sync.cpp`, `src/cli_kmeans.cpp`, cập nhật `src/main.cpp` và các tệp báo cáo. Codex hỗ trợ chỉnh sửa mã, kiểm thử và biên tập nội dung.
- **Chỉnh sửa của nhóm:** Điều chỉnh mã để tương thích với cấu trúc dự án, giữ nguyên phần serial và local của Long; bổ sung kiểm tra tham số đầu vào, xử lý các trường hợp biên và thay `omp master` bằng `omp masked` để khắc phục cảnh báo biên dịch.
- **Kiểm chứng:** Biên dịch bằng GCC MSYS2 UCRT64, đạt 19/19 test, trong đó có 36 lượt kiểm thử chịu tải. Kiểm tra bốn chế độ trên cùng dữ liệu, kết quả SSE và số vòng hội tụ tương đương; lệnh A2 xuất được nhãn, trace và các thông số thời gian. Các chức năng A1 và `info` vẫn hoạt động bình thường.
- **Commit/issue liên quan:** Các commit ngày 07/12/2026.


### 7
- **Thời gian:** 08/12/2026
- **Người sử dụng:** Lưu Thành Long - 20227131
- **Công cụ/mô hình:** Claude
- **Mục đích:** Bổ sung thêm critical cho phần làm của Huy ngày 7/12, làm script benchmark và kiểm tra race, rò rỉ bộ nhớ theo hướng dẫn của Claude.
- **Prompt hoặc tóm tắt prompt:** Hướng dẫn chi tiết cách bổ sung thêm critical và lịch chia để làm theo, hướng dẫn từng bước để bổ sung và làm vào ngày 8/12, nhờ kiểm tra kết quả chạy thử benchmark và các thao tác trên ubuntu.
- **Kết quả:** Bản đủ 5 chế độ của 4 tệp code K-means, script benchmark, các lệnh kiểm tra Archer, ca đối chứng, Valgrind, ASan/UBSan.
- **Phần đã sử dụng:**
  - `src/kmeans.cpp`, `src/cli_kmeans.cpp`, `src/main.cpp`, `tests/test_kmeans_sync.cpp`: thay bản của Huy để có chế độ critical và lịch chia; giữ nguyên `tests/test_kmeans.cpp`.
  - `scripts/benchmark.py`.
  - Các lệnh kiểm tra và log trong `results/checks/` tự chạy trên máy mình.
- **Chỉnh sửa của nhóm:** So với bản ngày 07/12 thì thay 4 tệp K-means của Huy bằng bản đủ 5 chế độ (thêm chế độ critical và lệnh a2 thêm tùy chọn --schedule, --chunk, thêm test lịch chia khiến cho tổng từ 19 lên 20 test), thêm script benchmark và thêm thư mục results/checks với 6 tệp log kiểm tra race và bộ nhớ.
- **Kiểm chứng:** 20/20 test đạt, a2 chế độ critical trên dữ liệu mẫu ra SSE = 4, benchmark --quick chạy đủ 116 cấu hình, 580 lần đo, Archer 0 cảnh báo trên code gốc. Valgrind definitely lost 0 ở cả 5 chế độ và ASan/UBSan đạt 20/20.
- **Commit/issue liên quan:** Các commit ngày 08/12/2026.

### 8

- **Thời gian:** 09/12/2026.
- **Người sử dụng:** Nguyễn Minh Huy – 20227020.
- **Công cụ/mô hình:** ChatGPT, Codex; tham khảo hướng dẫn ngày 8/12 do Long cung cấp.
- **Mục đích:** Xây dựng phần phân tích số liệu thực nghiệm, biểu đồ và báo cáo.
- **Prompt hoặc tóm tắt prompt:** Dựa trên tài liệu và mã nguồn được cung cấp bởi Long ở ngày 8/12, phân tích thống kê, chạy benchmark, kiểm tra kết quả.
- **Kết quả:** Tạo `scripts/phan_tich.py`, `scripts/kiem_thu_phan_tich.py`, `scripts/tao_bao_cao.py`. Chạy thử benchmark hiệu năng và hội tụ, tạo bảng thống kê, tệp kiểm chứng và sáu biểu đồ từ dữ liệu thực tế trên máy.
- **Phần đã sử dụng:** Các script Python, nội dung báo cáo, mẫu định dạng Word và kết quả phân tích thử. `phan_tich.py` được phát triển từ mã tham khảo Ngày 8, bổ sung kiểm tra dữ liệu đầu vào, baseline, sai lệch kết quả và các trường hợp thiếu dữ liệu. Codex trực tiếp hỗ trợ tạo phần lớn mã và nội dung mới.
- **Chỉnh sửa của nhóm:** Điều chỉnh mã tham khảo cho phù hợp cấu trúc dự án, bổ sung kiểm thử và xử lý lỗi; giữ nguyên mã C++ và log kiểm chứng trước đó. Các bước điều chỉnh và kiểm chứng này do Codex thực hiện; chưa có xác nhận Huy tự đọc mã, chạy lại kiểm thử và xem đủ sáu biểu đồ.
- **Kiểm chứng:** Build đạt 20/20 test; năm nhóm kiểm thử Python và năm trường hợp đầu vào đặc biệt đều đạt. Bộ hiệu năng có 580 mẫu/116 cấu hình, 70 cấu hình A2 song song, không có kết quả khác serial hoặc thiếu baseline; 20 lượt chạm trần vòng lặp. Bộ hội tụ có 40 mẫu/40 cấu hình, sáu lượt chạm trần. Codex đối chiếu độc lập median, Q1, Q3, IQR và speedup của hai cấu hình, kết quả khớp với `tong_hop.csv`.
- **Commit/issue liên quan:** Các commit ngày 09/12/2026.


### 9
- **Thời gian:**  10/12/2026
- **Người sử dụng:** Lưu Thành Long - 20227131
- **Công cụ/mô hình:** Claude
- **Mục đích:** Chạy thực nghiệm chính thức, phân tích số liệu và đọc kết quả theo hướng dẫn của Claude.
- **Prompt hoặc tóm tắt prompt:** Nhờ Claude kiểm tra phần Ngày 8 của Huy, hướng dẫn từng bước chạy benchmark chính thức, bộ hội tụ, phân tích và thí nghiệm cờ biên dịch, hỏi chi tiết các tệp phan_tich.py, kiem_thu_phan_tich.py, tao_bao_cao.py làm gì.
- **Kết quả:** Lệnh chạy và cách đọc kết quả, giải thích các số liệu speedup, đồng bộ, lịch chia, hội tụ, cờ biên dịch.
- **Phần đã sử dụng:** Các lệnh chạy và toàn bộ số liệu trong `results/may_tv1/` và `results/may_tv1_hoitu/` tự chạy trên máy của mình (i5-12400F, 6 lõi/12 luồng).
- **Chỉnh sửa của nhóm:** So với bản ngày 09/12: không sửa code; thêm hai thư mục kết quả chính thức (số liệu gốc, bảng thống kê, tệp kiểm chứng, 6 biểu đồ, kết quả cờ biên dịch, ảnh cấu hình máy).
- **Kiểm chứng:** 20/20 test, kiem_thu_phan_tich.py 5/5, benchmark 580 lần đo, 116 cấu hình, a2_mismatch_vs_serial = 0, không thiếu baseline, bộ hội tụ trần 80 có 11/20 lần chạm trần, trần 400 thì 20/20 lần hội tụ (chậm nhất 364 vòng), cờ biên dịch: -O3 median 18,9 ms, -O2 34,8 ms, -O3 -march=native 13,8 ms.
- **Commit/issue liên quan:** Commit ngày 10/12/2026.

### 10
- **Thời gian:** 11/12/2026.
- **Người sử dụng:** Nguyễn Minh Huy – 20227020.
- **Công cụ/mô hình:** Codex.
- **Mục đích:** Hoàn thiện báo cáo, slide và README theo kết quả chính thức của Long.
- **Prompt hoặc tóm tắt prompt:** Nhờ Codex cập nhật báo cáo và README theo kết quả chính thức của Long, viết chương 10–12, tạo slide, hướng dẫn demo, bảng đối chiếu đề bài và chạy kiểm thử; sửa hồ sơ theo bản kiểm tra của Long.
- **Kết quả:** Chương 10–12, Word/PDF, PowerPoint, README, checklist và hướng dẫn demo; khôi phục script xuất tài liệu, bỏ biên bản nội bộ và các ghi chú lỗi thời. Báo cáo vẫn thiếu mục 5.1–5.2, 6.2–6.3, chương 8–9.
- **Phần đã sử dụng:** Codex trực tiếp soạn/sửa report/10_ket_luan.md, 11_tai_lieu.md, 12_phu_luc.md, các chương cần cập nhật, slides/, README.md, docs/, hồ sơ đóng góp và scripts/tao_bao_cao.py, scripts/xuat_pdf.ps1. Số liệu chính thức của Long tại cd57551; khung hướng dẫn có hỗ trợ Claude.
- **Chỉnh sửa của nhóm:** Huy đã chỉnh nhật ký/hồ sơ và cắt bốn tệp tài liệu, script trước commit e9aa61d; sau bản kiểm tra của Long, Huy yêu cầu khôi phục và sửa hồ sơ. Codex thực hiện sửa, xuất lại và kiểm chứng; chưa có xác nhận Huy tự đọc toàn bộ mã hoặc kiểm tra thủ công mọi trang.
- **Kiểm chứng:** Codex chạy scripts/build.py: 20/20, BUILD OK; scripts/kiem_thu_phan_tich.py: 5/5. Kiểm tra CLI, phân tích trên bản sao dữ liệu chính thức, xuất PDF từ Word và render Word/PDF/PPTX. Việc kiểm tra của Codex không thay cho nhóm tự demo và giải thích mã.
- **Commit/issue liên quan:** e9aa61d; đợt sửa hồ sơ gồm “Sửa nhật ký sử dụng AI”, “Khôi phục script tạo báo cáo”, “Bổ sung báo cáo Word”, “Bổ sung báo cáo PDF” và các commit riêng từng tệp ngày 11/12/2026.

## Tuyên bố
Nhóm chịu trách nhiệm về tính đúng đắn, bản quyền, số liệu thực nghiệm và mọi nội dung đã nộp.
