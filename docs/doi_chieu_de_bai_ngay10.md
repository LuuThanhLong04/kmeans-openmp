# Đối chiếu đề bài – Ngày 10

Cập nhật ngày 11/12/2026. Các chương 5.1–5.2, 6.2–6.3, 8, 9 do Long viết; kiểm tra origin/main tại e9aa61d chưa có các phần này. Trạng thái dưới đây phân biệt sản phẩm đã có và yêu cầu còn thiếu.

| Yêu cầu gốc | Trạng thái | Minh chứng | Tồn tại |
|---|---|---|---|
| Nhóm 2 thành viên (không quá 3), có tên và MSSV trên bìa báo cáo, slide, README, CONTRIBUTIONS | Đạt | Bìa DOCX, slides/slides.md, README, CONTRIBUTIONS | Đã có tên và MSSV của hai thành viên |
| A1 (tích vô hướng) và A2 (chủ đề 6: K-means song song) | Đạt | src/dot.cpp; src/kmeans.cpp | Đã có trong cd57551 |
| Thiết kế PCAM cho A1 và A2 (`docs/pcam/`, báo cáo §2, §3, §5) | Chưa đạt | report/03_a1.md; slides/slides.md | Thiếu mục 5.1–5.2 do Long phụ trách |
| Phiên bản tuần tự và song song cho cả A1 và A2 | Đạt | src/dot.cpp; src/kmeans.cpp | Đã commit |
| Đo thời gian tổng và từng phạm vi: khởi tạo/chuẩn bị, I/O, chọn tâm, tính toán | Đạt | src/cli_dot.cpp; src/cli_kmeans.cpp | Xem phạm vi total A1 tại chương 7 |
| Speedup và efficiency theo **phương án** (Local/Atomic/Reduction), **quy mô dữ liệu**, **số luồng**, **số lõi** | Đạt | results/may_tv1/tong_hop.csv | Affinity là CPU logic, chưa ánh xạ lõi vật lý |
| Tối thiểu 3 kích thước dữ liệu, có một kích thước đủ lớn (A1: 10⁵, 10⁶, 10⁷ phần tử; A2: 10⁴, 10⁵, 10⁶ điểm) | Đạt | raw.csv: A1 10^5/10^6/10^7; A2 10^4/10^5/10^6 | Dữ liệu Long |
| Mỗi cấu hình ≥ 5 lần, có median và độ phân tán (min–max, IQR hoặc độ lệch chuẩn) | Đạt | 116 cấu hình perf, 5 lần; tong_hop.csv | Conv riêng một lần/cấu hình |
| Ghi môi trường: CPU (tên, **số lõi vật lý**, số luồng logic), GPU (không dùng), RAM, OS, compiler, cờ tối ưu, phiên bản OpenMP/thư viện | Cần kiểm tra | environment.json; task_manager_cpu.png | Chưa có phiên bản DLL runtime riêng |
| Dữ liệu tổng hợp (có thể thêm bộ công khai) | Đạt | src/data.cpp; benchmark.py | Tổng hợp có seed |
| Song song hóa **bước gán cụm** và **bước cập nhật tâm** | Đạt | src/kmeans.cpp | Local/Atomic/Critical; Reduction cập nhật tuần tự |
| **Xử lý tranh chấp khi cộng dồn:** so sánh 3 cách (local riêng theo luồng, atomic, reduction mảng) | Đạt | a2_sync trong tong_hop.csv | Có thêm Critical |
| Khảo sát **số điểm N**, **số chiều D**, **số cụm K**, **cách khởi tạo** (Random/K-means++), **số tài nguyên** (luồng/lõi) | Đạt | a2_scale/dim/k/init/cpu | CPU logic không bằng lõi vật lý |
| Báo cáo **thời gian** và **chất lượng hội tụ** (SSE, số vòng, đạt ngưỡng hay chạm trần) | Đạt | tong_hop.csv; traces/ | Có 40 lượt perf chạm trần; conv 11 ca |
| Kho Git có lịch sử phát triển; mỗi thành viên có commit có ý nghĩa từ tài khoản riêng; không dồn mã vào 1–2 commit cuối | Đạt | git log | Hai tác giả có commit rải nhiều ngày |
| Thư viện, mã nguồn ngoài có ghi nguồn và giấy phép (`THU_VIEN_VA_NGUON.md`) | Cần kiểm tra | THU_VIEN_VA_NGUON.md | Đã ghi phiên bản từ log; thiếu phiên bản Matplotlib/psutil máy Long |
| Mã nguồn tuần tự và song song | Đạt | src/ | Giữ nguyên mã Long |
| Script build và script chạy thí nghiệm | Đạt | scripts/build.py; benchmark.py | Không chạy lại toàn benchmark |
| Bộ kiểm thử, dữ liệu mẫu nhỏ, script sinh dữ liệu lớn | Đạt | tests/; data/sample.csv; src/data.cpp | C++ 20/20 |
| `README.md` hướng dẫn tái lập (đã thử clone sạch và làm theo) | Cần kiểm tra | README.md | CLI đã thử; chưa thử clone sạch |
| Báo cáo PDF/Word và slide | Chưa đạt | DOCX/PDF/PPTX đã tạo | Báo cáo thiếu mục 5.1–5.2, 6.2–6.3, chương 8–9; đã render, chưa phải báo cáo hoàn chỉnh |
| Kết quả CSV/JSON và script tạo biểu đồ | Đạt | raw.csv, tong_hop.csv, kiem_chung.json, phan_tich.py | Tính lại khớp |
| `AI_USAGE.md` | Đạt | AI_USAGE.md mục 10 | Đã sửa mục 6, 8, 10 theo thực tế |
| `CONTRIBUTIONS.md` | Đạt | CONTRIBUTIONS.md | Có e9aa61d và cập nhật theo đợt sửa hồ sơ |
| AI_USAGE có đủ trường cho **mỗi lần** dùng: thời gian, người dùng, công cụ/mô hình, mục đích, prompt, kết quả, phần đã dùng, chỉnh sửa của nhóm, kiểm chứng, commit liên quan | Đạt | AI_USAGE mục 1–10 | Mục mới có đủ 10 trường |
| Mỗi thành viên hiểu và giải thích được mọi dòng mã mình phụ trách, và nắm được phần của người khác ở mức tổng quan | Cần kiểm tra | docs/huong_dan_demo_bao_ve.md | Nhóm tự demo/hỏi chéo |
| Mã đã được kiểm thử, đo đạc và rà soát **race condition** (Archer), **deadlock** (không dùng khóa thủ công; giải thích rào), **sai số** (so long double, dung sai), **rò rỉ tài nguyên** (Valgrind/ASan) | Cần kiểm tra | results/checks/; tests/ | possibly lost 960 byte; thiếu transcript Archer; không khẳng định tuyệt đối |
| **Không có** số liệu, biểu đồ, log nào lấy từ bản ChatGPT cũ hoặc do AI chạy. Tất cả do nhóm tự chạy | Cần kiểm tra | Dữ liệu chính thức Long nguyên vẹn | Test Codex tách biệt; nhóm xác nhận nguồn đo |
| Không có trích dẫn giả: mọi tài liệu tham khảo đều đã được mở ra kiểm tra | Cần kiểm tra | report/11_tai_lieu.md | Đề/bài giảng gốc thiếu; số trang Lloyd chưa thống nhất |
