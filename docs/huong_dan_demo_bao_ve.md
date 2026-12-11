# Demo và tập bảo vệ

Thực hiện từ gốc kho. Các lần demo là kiểm tra chức năng, không thay benchmark Long. Nếu py lỗi alias, thay `py -3` bằng Python thật trên máy; máy Huy dùng `C:\Users\MYPC\AppData\Local\Python\pythoncore-3.14-64\python.exe`.

## 1. Build

```powershell
$env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH
py -3 scripts/build.py
py -3 scripts/kiem_thu_phan_tich.py
.\build\parallel_lab.exe info
```

Kỳ vọng 20/20 C++, 5/5 nhóm Python, BUILD OK. GCC 16.2 có cảnh báo master deprecated; không nhầm cảnh báo này với test lỗi. Môi trường demo Huy khác máy benchmark Long.

## 2. Mẫu tính tay

```powershell
.\build\parallel_lab.exe a2 --csv data/sample.csv --k 2 --mode local --threads 2
```

Đọc cột `score=4`, `iterations=2`, `converged=1`, `final_empty=0`. Hai tâm cuối (0,1), (10,11). Có thể thêm `--labels-out build/demo_nhan.csv --trace-out build/demo_trace.csv`.

## 3. Năm chế độ cùng tham số

```powershell
foreach ($mode in 'serial','local','atomic','reduction','critical') {
  Write-Output $mode
  .\build\parallel_lab.exe a2 --n 100000 --d 12 --k 8 --init kpp --seed 42 --data-seed 2026 --threads 6 --mode $mode
}
```

So SSE trong dung sai, số vòng, hội tụ trước khi nói đến thời gian. Serial thực tế báo một luồng. Một lần chạy không đủ kết luận phương án nhanh nhất.

## 4. Lịch chia

```powershell
.\build\parallel_lab.exe a2 --n 100000 --mode local --threads 6 --schedule static
.\build\parallel_lab.exe a2 --n 100000 --mode local --threads 6 --schedule dynamic --chunk 1
.\build\parallel_lab.exe a2 --n 100000 --mode local --threads 6 --schedule dynamic --chunk 1000
.\build\parallel_lab.exe a2 --n 100000 --mode local --threads 6 --schedule guided
```

## 5. Giải thích một dòng kết quả chính thức

```powershell
Import-Csv results/may_tv1/tong_hop.csv | Where-Object { $_.block -eq 'a2_scale' -and $_.n -eq '1000000' }
```

Chọn Local p=6: median 284,1692 ms, IQR 3,1369 ms; speedup 3,3949×, efficiency 56,58%, SSE khoảng 18.487.933,19, 27 vòng. Baseline là serial trong a2_scale, cùng N/D/K/init/seed/trần/affinity; không lấy serial từ a2_sync. Median là giá trị giữa năm số đã sắp; IQR = Q3−Q1 là độ rộng 50% giá trị giữa. Đây là compute; xem speedup_total riêng. P=12 có median 176,99 ms, speedup 5,4508×.

## 6. Câu hỏi ngắn, gắn với mã

1. **Hai điểm đồng bộ Local ở đâu?** Trong `src/kmeans.cpp`, rào ngầm cuối for gán schedule(runtime) và cuối for cập nhật schedule(static). Cuối parallel còn join và reduction, rồi mới xét dừng.
2. **Vì sao cần rào?** Trước gộp, mọi tổng riêng phải xong và không còn luồng đọc tâm cũ. Trước vòng mới, mọi tâm phải cập nhật xong. Log đối chứng nowait ghi tám cảnh báo.
3. **Atomic khác Critical?** Atomic bảo vệ từng cập nhật S/N; Critical bao cả cộng một điểm trong vùng `kmeans_cap_nhat`, dùng một khóa chung cho mọi cụm. Cả hai vẫn cần rào.
4. **Reduction khác Local?** Runtime tạo/gộp bản sao đoạn mảng S[:slots], N[:k]; Local tự cấp phát, đệm và gộp theo cụm. Reduction hiện cập nhật tâm tuần tự, Local cập nhật song song.
5. **False sharing là gì?** Các luồng ghi ô khác nhau nhưng cùng cache line, khiến quyền sở hữu cache line qua lại. Không phải race trên cùng biến.
6. **Đệm 64 byte ở đâu?** `pad=8`, stride=slots+pad và k+pad. Với double/size_t 8 byte trên máy 64 bit, khoảng trống là 64 byte. Đây không phải alignas hoặc phép đo cache line tự động.
7. **Vì sao thêm luồng có thể chậm?** Chi phí vùng song song, rào, cấp việc, gộp và tranh chấp không giảm theo p. A1 N=10⁵ có speedup dưới một; Local N=10⁴ chậm hơn khi tăng 6→12.
8. **Vì sao 12 không gấp đôi 6?** Máy Long có sáu lõi, mỗi lõi chia sẻ tài nguyên giữa hai luồng logic. Local N=10⁶ chỉ tăng tốc độ 60,56%; chưa có phép đo tắt SMT để tách riêng nguyên nhân.
9. **Vì sao median?** Giảm tác động một lần đo chậm bất thường do hệ điều hành; vẫn phải báo IQR và số lần, không coi median tự loại mọi nhiễu.
10. **Baseline là gì?** Serial p=1, static chunk 0 cùng tất cả khóa còn lại trong `phan_tich.KEY`. Thiếu baseline thì để trống chỉ số, không mượn khối khác.
11. **K-means++ luôn tốt hơn?** Không. Ở seed 44, kpp chạm 80 vòng, Random hội tụ 26 vòng và SSE thấp hơn tại trần đó. Năm seed không chứng minh ưu thế phổ quát.
12. **Chạm trần khác hội tụ?** `shift <= tolerance_squared` được xét trước khi dừng do hết vòng; đạt ngưỡng đúng vòng cuối vẫn là hội tụ. Conv có 11 ca chưa đạt tại 80, đều đạt khi trần 400.
13. **Archer/Valgrind chứng minh gì?** Chỉ kiểm tra các thực thi đã chạy. Log gốc không cảnh báo race, đối chứng có tám; Valgrind không có definitely lost nhưng song song còn possibly lost 960 byte. Không tuyên bố an toàn tuyệt đối.
14. **Nhóm dùng AI thế nào?** Claude hỗ trợ khung hướng dẫn/mã; ChatGPT và Codex hỗ trợ từng ngày. Codex trực tiếp viết nhiều phần, chạy kiểm tra và soạn tài liệu trong phiên này. Trình bày đúng AI_USAGE, không nói AI chỉ gợi ý.
15. **Huy làm phần nào?** Dữ liệu, khởi tạo, Atomic/Reduction, CLI ban đầu, phân tích và hoàn thiện tài liệu với AI hỗ trợ. Critical/lịch chia, serial/local, benchmark và đo chính thức do Long phụ trách. Bản nháp bổ sung chương thiếu chờ nhóm duyệt.

Hai thành viên cần tự demo và hỏi chéo; chưa ghi nhận hoạt động bảo vệ thử này đã được nhóm thực hiện. Khi hỏi về ngày đo, nêu đúng metadata 09/12 và commit 10/12, chờ Long xác nhận; không sửa ngày theo suy đoán.
