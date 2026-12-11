# 6. Cài đặt và kiểm chứng

**Bản nháp còn thiếu mục 6.2–6.3:** chờ Long bổ sung `06b_kiem_chung_dong.md`; phần dưới là kiểm thử chức năng.

## 6.1. Bộ kiểm thử và kiểm tra chức năng

Bộ kiểm thử hiện tại có 20 test. Huy bổ sung Atomic, Reduction và CLI ngày 07/12; Long bổ sung Critical, lịch chia và kiểm chứng động ngày 08/12. Bảng này mô tả mã ở `cd57551`, thay cho mô tả lịch sử 19 test của Ngày 6; lịch sử được giữ trong Git và CONTRIBUTIONS.

| Nhóm | Số test | Minh chứng |
|---|---:|---|
| Dữ liệu | 4 | `tests/test_data.cpp`: CSV, CRLF, đầu vào sai, tái lập seed |
| A1 | 3 | `tests/test_dot.cpp`: tính tay −27, biên, so long double |
| Khởi tạo | 4 | `tests/test_init.cpp`: Random, K-means++, seed, điểm trùng, tham số |
| Serial/Local | 4 | `tests/test_kmeans.cpp`: tính tay, hòa, cụm rỗng, K=1, trần vòng, parity |
| Đồng bộ/lịch chia | 4 | `tests/test_kmeans_sync.cpp`: Atomic/Reduction/Critical, parity, lịch chia, stress |
| OpenMP | 1 | `tests/test_main.cpp`: số luồng thực tế |
| Tổng | 20 | Lần build cục bộ 10/12/2026: 20/20, BUILD OK |

Stress gồm bốn chế độ song song, bốn số luồng 2/3/4/8, mỗi cấu hình ba lượt: 48 lượt trên N = 4.099, D = 3, K = 2, sáu nhóm sinh, seed dữ liệu 901 và seed khởi tạo 19. N lẻ và K nhỏ hơn p kiểm tra chia không đều và luồng không có cụm cập nhật. Test lịch chia chạy static, dynamic và guided rồi so với serial. Các lượt stress nằm trong một test đăng ký, không cộng thành 48 test độc lập.

`check_fit` tại `tests/kmeans_check.hpp` tính lại khoảng cách bằng long double, kiểm tra nhãn gần nhất, SSE, số vòng, hội tụ, trace và cụm rỗng. `testing::close` dùng sai số tuyệt đối 1e-10 cộng sai số tương đối 1e-9 nhân thang giá trị; riêng test A1 truyền 1e-9 cho cả hai. Nhãn/số vòng/trạng thái được đối chiếu chính xác. Thứ tự cộng song song có thể thay đổi bit cuối nên SSE dùng dung sai. Bộ phân tích benchmark dùng dung sai SSE tương đối 1e-6, không nhầm với dung sai test C++.

Lệnh mẫu `parallel_lab a2 --csv data/sample.csv --k 2 --mode local --threads 2` phải trả score = 4, iterations = 2, converged = 1, final_empty = 0. Bộ dữ liệu gồm bốn điểm có hai tâm cuối (0,1) và (10,11). Các thời gian kiểm tra cục bộ không dùng làm benchmark chính thức.

Các cột prepare, io, runtime, init, compute và total tách chuẩn bị, đọc CSV, tạo nhóm luồng, chọn tâm, lời gọi Lloyd và phạm vi tổng. Assign/update tích lũy các mốc trong vòng Lloyd, còn compute gồm cả gán lại cuối và đếm cụm rỗng. Ghi nhãn/trace ra đĩa nằm ngoài total; nếu bật trace, thao tác ghi vector trong Lloyd vẫn nằm trong compute. Chi tiết ở chương 7.

Năm nhóm kiểm thử `scripts/kiem_thu_phan_tich.py` đạt trong phiên 10/12. Tính lại các trường thống kê từ 620 mẫu chính thức (580 perf và 40 conv) khớp các bảng Long đã lưu; pipeline phân tích chạy trên bản sao trong `build/day10/`, giữ nguyên dữ liệu gốc. Đây là kiểm tra bằng Codex, chưa thay cho việc Huy tự chạy và giải thích khi bảo vệ.
