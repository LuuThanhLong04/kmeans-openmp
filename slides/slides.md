---
title: "K-means song song với OpenMP"
subtitle: "A1: Tích vô hướng · A2: K-means Lloyd"
author: "Lưu Thành Long – 20227131\nNguyễn Minh Huy – 20227020"
date: "12/2026"
lang: vi-VN
---

# Nội dung và phân công

- **Long:** A1, Serial/Local, Critical và lịch chia bổ sung ngày 08/12; benchmark, kiểm chứng động, đo chính thức.
- **Huy:** dữ liệu, khởi tạo, Atomic/Reduction, CLI A2 ban đầu; phân tích, báo cáo và slide.
- Codex trực tiếp hỗ trợ soạn/sửa tài liệu; khung hướng dẫn có hỗ trợ Claude.
- Nguồn kết quả: commit `cd57551`; phần hoàn thiện đang cục bộ, chờ duyệt.

# A1: từ phép cộng đến OpenMP

- PCAM: chia tích theo chỉ số → gộp tổng → gom đoạn → chia static.
- Hai véc-tơ chỉ đọc; tổng dùng bản sao riêng của reduction.
- Warm-up runtime trước đo; mỗi tiến trình lấy median 10 lần kernel.

```cpp
// Minh hoa; khong phai trich nguyen ham dot.cpp
#pragma omp parallel for reduction(+:sum) schedule(static)
for (long i = 0; i < n; ++i)
    sum += x[i] * y[i];
```

# A1: quy mô quyết định lợi ích

![](results/may_tv1/figures/a1_tang_toc.png)

::: notes
N = 10⁷: 1,31× / 1,35× ở 6 / 12 luồng. N = 10⁵: chậm hơn serial.
:::

# A2: một vòng Lloyd

1. **Gán:** tìm tâm gần nhất cho mỗi điểm, công O(NKD).
2. **Cộng dồn:** tổng tọa độ và số điểm theo cụm.
3. **Cập nhật:** tâm bằng trung bình; cụm rỗng giữ tâm cũ.
4. **Dừng:** dịch tâm lớn nhất ≤ 0,001 hoặc hết trần vòng.

Khởi tạo Random/K-means++; hòa chọn chỉ số nhỏ hơn. Gán lại nhãn và SSE theo tâm cuối trước khi trả kết quả.

# PCAM cho K-means Local

| Bước | Ánh xạ trong mã |
|---|---|
| Partitioning | Chia điểm ở bước gán; chia cụm ở cập nhật |
| Communication | Đọc tâm chung; gộp tổng riêng sau rào |
| Agglomeration | Mỗi luồng tích lũy mảng K×D và K số đếm |
| Mapping | Gán dùng runtime; cập nhật dùng static |

::: notes
Vòng Lloyd sau phụ thuộc tâm của vòng trước. Không song song hóa độc lập các vòng.
:::

# Local: hai điểm đồng bộ

```cpp
// Gia ma rut gon tu src/kmeans.cpp, nhanh Local
#pragma omp parallel reduction(+:sse) reduction(max:shift)
{
  #pragma omp for schedule(runtime)
  for (long i = 0; i < n; ++i) { /* gan, cong rieng */ }
  // Rao 1: tong rieng xong, khong con doc tam cu
  #pragma omp for schedule(static)
  for (long c = 0; c < k; ++c) { /* gop, cap nhat */ }
  // Rao 2: hoan tat moi tam moi
}
```

Cuối vùng parallel còn join/reduction; sau đó mới xét dừng. `master` ghi thời gian không thay cho rào.

# Bốn cách cộng dồn

| Cách | Khi gán | Khi cập nhật |
|---|---|---|
| Local | Mảng riêng + đệm 8 phần tử | Gộp và cập nhật theo cụm |
| Atomic | Nguyên tử từng phép cộng | Song song theo cụm |
| Reduction | Runtime quản lý bản sao | Tuần tự sau gộp |
| Critical | Một vùng găng cho mỗi điểm | Song song theo cụm |

::: notes
Local/Reduction thêm bộ nhớ theo p(KD+K). Atomic/Critical vẫn cần rào trước đọc tổng.
:::

# Chia lịch ở bước gán

- `--schedule static`: chia sẵn công việc; mặc định của CLI.
- `dynamic --chunk 1`: cấp từng điểm, nhiều lần lấy việc.
- `dynamic --chunk 1000`: gom khối lớn.
- `guided`: khối lớn trước, giảm dần; mã dùng schedule(runtime).
- Đệm 64 byte giữa vùng Local giảm false sharing; không phải đo cache line trên mọi CPU.

# Kiểm thử và kiểm chứng

- C++ **20/20**, Python **5/5 nhóm**; mẫu A1 = −27, A2 SSE = 4.
- Archer: log test/CLI không có cảnh báo; đối chứng bỏ rào có **8 cảnh báo**.
- ASan/UBSan: log **20/20**, không có chẩn đoán được ghi.
- Valgrind: definitely/indirectly lost = 0; song song còn **possibly lost 960 byte**, stack TLS/runtime.
- Kết luận trong phạm vi đã kiểm tra; không khẳng định tuyệt đối không race/rò rỉ.

# Thiết kế thực nghiệm

- Intel i5-12400F, **6 lõi / 12 luồng**, RAM 15,85 GiB; Windows 11.
- GCC 13.2.0, C++17, `-O3 -DNDEBUG -fopenmp`; OpenMP 4.5.
- 1/2/4/6/8/12 luồng; **116 cấu hình × 5 lần = 580 mẫu**.
- Warm-up bỏ đi, tiến trình mới, xáo thứ tự; báo median và IQR.
- Metadata ghi 09/12, commit ngày 10/12: cần Long xác nhận ngày đo.

# A2 Local: một triệu điểm

![](results/may_tv1/figures/a2_tang_toc.png)

::: notes
6 / 12 luồng: **3,39× / 5,45×**. 12 luồng nhanh gấp 1,606 lần 6 luồng.
:::

# Đồng bộ: tránh cộng chung trong vòng nóng

![](results/may_tv1/figures/a2_dong_bo.png)

::: notes
6 luồng, N=10⁵: Local 14,91; Atomic 93,85; Reduction 13,78; Critical 170,14 ms.
:::

# Lịch chia: đọc số đo và IQR

![](results/may_tv1/figures/a2_lich_chia.png)

::: notes
6 luồng: static 14,74; dynamic 1: 183,12; dynamic 1000: 13,17; guided 13,56 ms.
:::

# Lịch chia: giới hạn của kết luận

- Dynamic 1 chậm hơn static **12,42 lần** ở 6 luồng.
- Dynamic 1000/guided có median thấp hơn static trong bộ đo.
- IQR 6 luồng: static **2,44 ms**, dynamic 1000 **0,52 ms**, guided **0,63 ms**.
- Các khoảng Q1–Q3 còn chồng lấn với static ở 6 luồng.
- Năm lần đo chưa đủ để tuyên bố thứ hạng phổ quát; IQR không phải khoảng tin cậy.

# Khởi tạo: không có phương án luôn tốt hơn

![](results/may_tv1/figures/a2_khoi_tao.png)

::: notes
Kpp seed 44 chạm trần 80; Random seed 44 đạt ngưỡng sau 26 vòng. Xét cả SSE và init_ms.
:::

# Hội tụ: tăng trần khi cần

![](results/may_tv1_hoitu/figures/hoi_tu.png)

::: notes
Trần 80: 11/20 ca chạm trần. Trần 400: 20/20 đạt ngưỡng, muộn nhất vòng 364.
:::

# Tính đúng và phạm vi đo

- **70 cấu hình A2 song song:** khớp serial về SSE trong dung sai, số vòng và trạng thái dừng.
- Không thiếu baseline; perf có **8 cấu hình / 40 lượt** chạm trần.
- Conv có một lần/cấu hình: dùng cho chất lượng, không xếp hạng thời gian.
- Baseline speedup: serial cùng block và tham số, không lấy OpenMP một luồng.
- Compute khác total; gán lại cuối nằm trong compute.

# Kết luận

- A1 N lớn tăng tốc hạn chế; băng thông/cache là cách giải thích cần kiểm chứng thêm.
- A2 Local N=10⁶ đạt **5,45× ở 12 luồng**; không gán số này cho Reduction.
- Atomic/Critical chậm hơn serial trong khối đồng bộ đã đo.
- Giới hạn: một máy, dữ liệu tổng hợp, ít seed; khởi tạo tuần tự.
- Hướng tiếp: vùng OpenMP kéo dài, cải thiện khởi tạo, dữ liệu thực, MPI/GPU.

# Demo và trao đổi

```powershell
py -3 scripts/build.py
.\build\parallel_lab.exe a2 --csv data/sample.csv --k 2 --mode local --threads 2
```

- Kỳ vọng: 20/20 test, BUILD OK; mẫu SSE = 4, hai vòng, hội tụ.
- So năm chế độ cùng seed; thử lịch dynamic chunk 1/1000.
- Mở tong_hop.csv, giải thích baseline, median, IQR, speedup, SSE.
- Hướng dẫn đầy đủ: `docs/huong_dan_demo_bao_ve.md`.
