# Thư viện, công cụ và nguồn tham khảo


| Thành phần | Vai trò | Phiên bản | Nguồn / giấy phép |
|---|---|---|---|
| GCC + libgomp (MinGW-w64, bản WinLibs) | Biên dịch, runtime OpenMP | 13.2.0 | GPL kèm GCC Runtime Library Exception, https://gcc.gnu.org |
| Clang + LLVM OpenMP + Archer (WSL) | Kiểm tra race | Clang 18.1.3 theo log; chưa lưu phiên bản libomp/Archer riêng | Apache 2.0 with LLVM Exceptions, https://openmp.llvm.org |
| Valgrind (WSL) | Kiểm tra rò rỉ | 3.22.0 theo log | GPL, https://valgrind.org |
| Python | Script build, benchmark, phân tích | Máy Long 3.13.2 theo environment.json | PSF License |
| Matplotlib | Vẽ biểu đồ | Chưa lưu phiên bản máy đo | Matplotlib License (dựa trên PSF) |
| psutil | Số lõi vật lý, RAM, giới hạn CPU khi đo | Chưa lưu phiên bản máy đo | BSD 3-Clause, https://github.com/giampaolo/psutil |
| OpenMP API 4.5 | Đặc tả `parallel`, `for`, `reduction`, `atomic`, `barrier` | 4.5 | https://www.openmp.org/specifications/ |

## Tài liệu thuật toán
- S. P. Lloyd, "Least squares quantization in PCM", IEEE Trans. Inf. Theory, 1982.
- D. Arthur, S. Vassilvitskii, "k-means++: The advantages of careful seeding", SODA 2007.
- I. Foster, *Designing and Building Parallel Programs*, 1995, chương 2 (PCAM).
- G. M. Amdahl, AFIPS 1967.

## Mã tham khảo

Mã tham khảo trong tài liệu hướng dẫn có hỗ trợ Claude; mức sử dụng và phần Codex trực tiếp tạo/sửa được khai tại AI_USAGE.md.

## Công cụ tạo và kiểm tra tài liệu

Pandoc 3.9 để ghép DOCX/PPTX; Microsoft Word/PowerPoint 16.0 để xuất PDF và render kiểm tra. PyMuPDF 2.2 dùng để render PDF khi kiểm tra tài liệu. Các công cụ này không chạy benchmark chính thức.

Nguồn giấy phép đã đối chiếu: [GCC/libgomp](https://gcc.gnu.org/onlinedocs/libgomp/Copying.html), [Matplotlib](https://matplotlib.org/stable/project/license.html), [psutil](https://github.com/giampaolo/psutil/blob/master/LICENSE), [Valgrind](https://valgrind.org/info/about.html). Danh mục thuật toán và các điểm chưa xác minh nằm tại report/11_tai_lieu.md.
