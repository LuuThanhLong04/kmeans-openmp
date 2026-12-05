# K-means song song với OpenMP

Đồ án môn tính toán song song, chủ đề 6 (K-means song song) và bài chung tích vô hướng.

> README đang ở dạng khung. TV2 hoàn thiện vào Ngày 10 theo hướng dẫn.

## Thành viên

| Họ tên | MSSV | Tài khoản Git | Phụ trách |
|---|---|---|---|
| Lưu Thành Long | 20227131 | LuuThanhLong04 | Khung dự án, A1, K-means tuần tự và local, benchmark, kiểm tra race/bộ nhớ, thực nghiệm |
| Nguyễn Minh Huy | 20227020 | NguyenMinhHuy3010 | Dữ liệu, khởi tạo tâm, K-means atomic và reduction, lệnh a2, phân tích và biểu đồ, báo cáo, slide |

## Build và kiểm thử

```powershell
py -3 scripts/build.py
```

Trên Windows, script tự ưu tiên thư mục chứa trình biên dịch trong `PATH` khi build và chạy test để tránh xung đột DLL giữa MinGW64 và UCRT64. Không cần chỉnh `PATH` thủ công trước mỗi lần build. Có thể chọn trình biên dịch bằng `--cxx` hoặc biến môi trường `CXX`.

## Chạy thử

```powershell
.\build\parallel_lab.exe info
```
