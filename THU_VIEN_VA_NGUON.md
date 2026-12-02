# Thư viện, công cụ và nguồn tham khảo

Mã bài toán, kiểm thử và script được viết theo hướng dẫn do Claude soạn (xem `AI_USAGE.md`), nhóm đã chạy, kiểm thử và giải thích được. Kho không chứa mã nguồn hay tệp nhị phân của bên thứ ba. Cột phiên bản điền theo máy đo thực tế.

| Thành phần | Vai trò | Phiên bản | Nguồn / giấy phép |
|---|---|---|---|
| GCC + libgomp (MSYS2 UCRT64) | Biên dịch, runtime OpenMP | [...] | GPL kèm GCC Runtime Library Exception, https://gcc.gnu.org |
| Clang + LLVM OpenMP + Archer (WSL) | Kiểm tra race | [...] | Apache 2.0 with LLVM Exceptions, https://openmp.llvm.org |
| Valgrind (WSL) | Kiểm tra rò rỉ | [...] | GPL, https://valgrind.org |
| Python | Script build, benchmark, phân tích | [...] | PSF License |
| Matplotlib | Vẽ biểu đồ | [...] | Matplotlib License (dựa trên PSF) |
| psutil | Số lõi vật lý, RAM, giới hạn CPU khi đo | [...] | BSD 3-Clause, https://github.com/giampaolo/psutil |
| OpenMP API 4.5 | Đặc tả `parallel`, `for`, `reduction`, `atomic`, `barrier` | 4.5 | https://www.openmp.org/specifications/ |

## Tài liệu thuật toán (mở ra kiểm tra trước khi trích dẫn)
- S. P. Lloyd, "Least squares quantization in PCM", IEEE Trans. Inf. Theory, 1982.
- D. Arthur, S. Vassilvitskii, "k-means++: The advantages of careful seeding", SODA 2007.
- I. Foster, *Designing and Building Parallel Programs*, 1995, chương 2 (PCAM).
- G. M. Amdahl, AFIPS 1967.

## Mã tham khảo
- Không dùng mã của bản ChatGPT ngày 23/11/2026; xem `AI_USAGE.md` mục 1–2.
- Mã nguồn trong kho được viết theo hướng dẫn do Claude soạn; xem `AI_USAGE.md` mục 3 trở đi.
