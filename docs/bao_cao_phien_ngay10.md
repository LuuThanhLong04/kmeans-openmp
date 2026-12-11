# Báo cáo bàn giao phiên Ngày 10

Thực hiện ngày 10/12/2026 cho phần kế hoạch 11/12; sản phẩm cục bộ chờ Nguyễn Minh Huy duyệt. Chưa sẵn sàng nộp vì còn phần Long và thông tin học phần.

## A. GitHub

Cập nhật fast-forward từ eac8d28 lên cd57551 (Long, 10/12/2026 11:23:13 +07:00). Working tree ban đầu sạch, Ngày 8 đã commit; không xung đột, không stash/reset. Dữ liệu thử Ngày 8 giữ nguyên. Bản sao các tài liệu trước khi sửa: đường dẫn trong build/day10/backup_path.txt. Dữ liệu chính thức và toàn bộ src/include/tests được kiểm tra SHA-256, không thay đổi.

## B. Kết quả Long

Có hai bộ dữ liệu, 40 trace, sáu hình và ảnh CPU. Tên thực tế: tong_hop.csv/kiem_chung.json, không phải summary.csv/validation.json. Perf 580 mẫu/116 cấu hình, năm lần mỗi cấu hình; 70 cấu hình A2 song song khớp serial, không thiếu baseline, không cấu hình chưa xác minh. Có 40 lượt/8 cấu hình chạm trần. Conv 40 mẫu/40 cấu hình, một lần mỗi cấu hình; trần 80 có 11/20 chạm trần, trần 400 đều hội tụ, muộn nhất 364 vòng. Tính lại mọi trường thống kê khớp CSV đã lưu.

Chưa có 05_thiet_ke_song_song.md, 06b_kiem_chung_dong.md, 08_hieu_nang.md, 09_hoi_tu.md. Theo lựa chọn Huy, giữ thiếu để Long bổ sung. Các bản nháp tạm Codex từng soạn đã được đưa vào build/day10/drafts_not_included, không ghép hoặc đóng gói. Mục 7.1 được điền từ metadata; ngày đo ghi 09/12, khác ngày commit 10/12, cần Long xác nhận. Cần Long bổ sung transcript Archer, phiên bản Matplotlib/psutil/runtime và xác nhận cấu hình thí nghiệm cờ.

## C. Tệp của Huy

Tệp sửa:

- `AI_USAGE.md`
- `CONTRIBUTIONS.md`
- `README.md`
- `THU_VIEN_VA_NGUON.md`
- `report/01_tong_quan.md`
- `report/04_kmeans.md`
- `report/05b_dong_bo.md`
- `report/06_kiem_thu.md`
- `report/07_thuc_nghiem.md`
- `report/Bao_cao_KMeans_OpenMP.docx`
- `report/thong_tin.yaml`
- `scripts/tao_bao_cao.py`

Tệp mới (chưa theo dõi):

- `docs/doi_chieu_de_bai_ngay10.md`
- `docs/huong_dan_demo_bao_ve.md`
- `report/10_ket_luan.md`
- `report/11_tai_lieu.md`
- `report/12_phu_luc.md`
- `report/Bao_cao_KMeans_OpenMP.pdf`
- `scripts/xuat_pdf.ps1`
- `slides/Thuyet_trinh_KMeans_OpenMP.pptx`
- `slides/slides.md`

Giữ nguyên: mã C++, tests, dữ liệu mẫu, benchmark.py, phan_tich.py, kiem_thu_phan_tich.py, mẫu định dạng Word, toàn bộ kết quả/log Long và dữ liệu thử Ngày 8. Các mục AI_USAGE cũ giữ nguyên; chỉ thêm mục 10.

## D. Word/PDF

Đã tạo report/Bao_cao_KMeans_OpenMP.docx và PDF từ chính DOCX bằng Word 16.0; mục lục cập nhật số trang. Bản PDF cuối có 37 trang. A4, mẫu Times New Roman 13, bảng thu nhỏ 10,5 pt để vừa trang. Có sáu hình chính thức trong chương 10 để Huy đối chiếu, chờ chuyển về chương 8–9 sau khi Long viết. Có mười tiêu đề chương (1–7, 10–12); chương 5/6 chưa đầy đủ. Không gọi là đủ 12 chương.

Đã xem bản render toàn bộ ở mức tổng quan; hình không bị cắt trong các trang đã xem, mục lục có số trang. Bảng dài sang trang có nhắc lại tiêu đề; một số trang ít chữ do ngắt chương. Huy vẫn cần đọc toàn bộ ở kích thước thật, kiểm tra công thức và bảng. Giảng viên còn placeholder có nhãn rõ. Tham khảo còn thiếu đề/bài giảng gốc và số trang Lloyd cần xác minh; không tự điền trường/giảng viên.

## E. Slide

slides/Thuyet_trinh_KMeans_OpenMP.pptx: 20 slide, sáu hình nhúng, tỷ lệ 16:9. Đã render bằng PowerPoint, sửa tràn chữ bìa và các chú thích bị tách slide. Lần kiểm tra cuối không báo tràn chiều cao khung chữ. Nguồn slides/slides.md; một số diễn giải hình nằm trong speaker notes. Huy kiểm tra toàn bộ slide, đặc biệt chữ mã nguồn, trục hình hội tụ và lời thuyết trình.

## F. Kiểm thử

C++ 20/20 và BUILD OK; GCC 16.2.0 có cảnh báo master deprecated, không sửa thuật toán Long. Python năm nhóm test đạt. 16 lời gọi CLI đạt: năm chế độ mẫu SSE=4/hai vòng, năm chế độ N=100.000 khớp serial, bốn lịch chia, A1 serial/OMP. Log ở build/day10/cli_checks.json. Phân tích chạy trên bản sao, không ghi đè kết quả chính thức. Không chạy lại toàn bộ benchmark.

Log Archer gốc không có cảnh báo; đối chứng nowait có tám. ASan/UBSan 20/20. Valgrind definitely/indirectly lost=0, ERROR SUMMARY=0, nhưng bốn chế độ song song còn possibly lost=960 byte trong TLS/runtime. Không kết luận không race/rò rỉ tuyệt đối.

## G. Hồ sơ

README có lệnh CLI đúng (A1 dùng --data-seed), hướng dẫn build/phân tích/tài liệu. AI_USAGE mục 10 khai Codex trực tiếp làm. CONTRIBUTIONS ghi ngày thật và kế hoạch, commit có sẵn, phần mới chưa commit. Checklist đối chiếu từng dòng đề tại docs/doi_chieu_de_bai_ngay10.md; demo và 15 câu hỏi tại docs/huong_dan_demo_bao_ve.md. THU_VIEN_VA_NGUON ghi rõ phiên bản đã biết và còn thiếu.

## H. Git cuối phiên

Chưa git add, chưa commit, chưa push, chưa tạo tag v1.0; không viết lại lịch sử Git. HEAD vẫn cd57551 sau fast-forward. Danh sách trên bao gồm tệp mới, không chỉ git diff --stat. Đây là bộ chờ duyệt, không phải bản đã công bố.

## I. Huy cần duyệt

1. Các số chương 10 và slide so với tong_hop.csv.
2. Nguồn tham khảo, giảng viên/trường và đề/bài giảng gốc.
3. Word/PDF, mục lục, bảng, công thức, sáu hình.
4. Slide và speaker notes, demo trực tiếp.
5. AI_USAGE và phân công; không ghi nhận Huy đã kiểm tra khi chưa làm.
6. Toàn bộ diff và tệp mới trước commit.
7. Chờ Long bổ sung bốn tệp; xác nhận ngày đo, transcript Archer và phiên bản thư viện.

Chưa thử README trên clone sạch và chưa ghi nhận hai thành viên hỏi chéo; cần nhóm thực hiện trước nộp. Không tự thêm tag hoặc công bố để hoàn thành checklist.

ZIP bản nháp từ working tree: `C:\Users\MYPC\AppData\Local\Temp\KMeans_Cho_Huy_Duyet_gvhs23_p\Nop_KMeans_OpenMP_BAN_NHAP.zip`. Bỏ .git, build/cache, dữ liệu thử và bản nháp bốn phần Long.
