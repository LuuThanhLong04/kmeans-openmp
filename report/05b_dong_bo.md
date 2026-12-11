# 5. Thiết kế K-means song song — phần đồng bộ

**Bản nháp còn thiếu mục 5.1–5.2:** chờ Long bổ sung `05_thiet_ke_song_song.md`; phần dưới bắt đầu từ 5.3.

Phần Ngày 6, 07/12/2026, thuộc công việc của Nguyễn Minh Huy (20227020). Nội dung tiếp nối cài đặt serial và local của Long trong `src/kmeans.cpp`; không thay thế các mục 5.1–5.2 của Long. Codex hỗ trợ triển khai, kiểm chứng trên máy và soạn thảo theo tài liệu Ngày 6 do Long cung cấp; Huy cần đọc và duyệt trước khi nộp.

## 5.3. Phương án atomic

Trong bước gán, các luồng cùng đọc bộ tâm hiện tại để tìm tâm gần nhất cho những điểm được giao. Khác với local, chế độ atomic cộng trực tiếp vào hai mảng chung: `S` chứa K × D tổng tọa độ, `N` chứa K số đếm. Mỗi lần tăng `N[c]` và mỗi lần cộng `S[c * d + j]` đều có `#pragma omp atomic update`. Nếu thiếu bảo vệ ở một trong hai mảng, các phép đọc–cộng–ghi đồng thời có thể làm mất cập nhật, khiến tâm mới không còn bằng trung bình các điểm của cụm.

Mỗi điểm cần D + 1 phép cộng nguyên tử, nên mỗi vòng Lloyd thực hiện N × (D + 1) thao tác này. Với 100.000 điểm và 12 chiều, đó là 1.300.000 thao tác mỗi vòng. Khi nhiều điểm vào cùng một cụm, các luồng liên tục tranh quyền cập nhật những ô nhớ gần nhau. Việc bảo đảm tính nguyên tử và chuyển quyền sở hữu cache line giữa các lõi có thể tốn hơn chi phí cộng thông thường. Vì vậy, giảm số bản sao mảng chưa chắc làm thuật toán nhanh hơn. Chi phí thực tế còn phụ thuộc dữ liệu, số luồng và cách trình biên dịch hiện thực atomic.

Atomic chỉ bảo vệ từng phép cộng. Muốn lấy tổng chia cho số đếm, chương trình phải chờ tất cả điểm đã được xử lý. Rào ngầm cuối `omp for schedule(runtime)` bảo đảm bước gán hoàn tất và không còn luồng đọc tâm cũ trước khi bước cập nhật ghi tâm mới. Không dùng `nowait` ở vị trí này. Bước cập nhật chia theo cụm: mỗi cụm được một luồng cập nhật, nên không cần atomic khi ghi tâm. Khi K nhỏ hơn số luồng, một số luồng không có cụm để cập nhật nhưng vẫn tham gia các điểm đồng bộ.

SSE được cộng vào biến riêng qua `reduction(+:sse)`, còn độ dịch tâm lớn nhất dùng `reduction(max:shift)`. Các giá trị này chỉ được dùng để ghi trace và kiểm tra điều kiện dừng sau khi vùng song song kết thúc. Nhánh mới dùng lại hàm tìm tâm, hàm cập nhật, xử lý cụm rỗng và phần gán nhãn cuối của Long: khi hòa chọn tâm có chỉ số nhỏ nhất, cụm rỗng giữ nguyên tâm, nhãn và SSE trả về ứng với bộ tâm cuối.

## 5.4. Phương án reduction trên đoạn mảng

Nhánh reduction dùng cú pháp đoạn mảng của OpenMP 4.5:

```cpp
#pragma omp parallel num_threads(threads) reduction(+:S[:slots], N[:k], sse)
```

Ở đây `slots = k * d`; `S[:slots]` bao phủ toàn bộ tổng tọa độ, `N[:k]` bao phủ số đếm. Các bản sao riêng bắt đầu từ phần tử trung hòa của phép cộng. Trong bước gán, mỗi luồng cộng vào vùng riêng; khi vùng song song kết thúc, OpenMP gộp các bản sao vào mảng gốc và gộp SSE. Mảng gốc được xóa về 0 trước mỗi vòng để không cộng lẫn kết quả của vòng trước. Cơ chế tạo bản sao và gộp được mô tả trong [đặc tả reduction của OpenMP](https://www.openmp.org/spec-html/5.2/openmpsu52.html).

Việc cập nhật tâm diễn ra sau khi kết thúc vùng reduction, nên chỉ đọc tổng và số đếm đã gộp xong. Theo thiết kế Ngày 6, bước này chạy tuần tự với khoảng K × D tọa độ cần cập nhật. Lựa chọn đó tránh mở thêm một vùng song song cho công việc nhỏ trong cấu hình đang xét; không có nghĩa cập nhật tuần tự luôn tốt hơn khi K hoặc D lớn.

Reduction và local cùng dựa trên ý tưởng cộng riêng rồi gộp. Với local, chương trình tự cấp phát các khối có đệm, xóa và gộp theo cụm. Với reduction, OpenMP quản lý bản sao và cách gộp nên mã ngắn hơn, nhưng chương trình ít kiểm soát vị trí vùng nhớ và thứ tự cộng. Cả hai đều có chi phí bộ nhớ tăng theo số luồng; reduction không loại bỏ nhu cầu lưu các tổng riêng. Thứ tự cộng số thực có thể khác giữa các lần chạy, vì vậy cần so sánh bằng dung sai thay vì yêu cầu các bit giống hệt nhau.

## 5.5. So sánh ba phương án

Gọi p là số luồng thực tế. Bảng dưới chỉ xét vùng cộng dồn ngoài dữ liệu, tâm, nhãn và trace chung. Chi phí bộ nhớ được biểu diễn theo số phần tử; tổng tọa độ dùng `double`, số đếm dùng `std::size_t`.

| Tiêu chí | local | atomic | reduction |
|---|---|---|---|
| Quản lý vùng nhớ | Chương trình cấp phát từng khối riêng có đệm | Dùng trực tiếp mảng tổng và số đếm chung | OpenMP quản lý các bản sao riêng |
| Bộ nhớ cộng dồn | Mảng chung O(KD + K), thêm O(p(KD + K)) và đệm | O(KD + K), không nhân bản mảng theo luồng | Mảng chung O(KD + K), thêm khoảng O(p(KD + K)) |
| Cộng dồn trong bước gán | Cộng thông thường vào vùng của luồng | N(D + 1) phép cộng nguyên tử mỗi vòng | Cộng thông thường vào bản sao riêng |
| Đồng bộ | Rào sau gán, sau cập nhật và cuối vùng song song | Atomic từng ô; vẫn cần rào sau gán, sau cập nhật và cuối vùng | Rào và gộp cuối vùng reduction trước cập nhật |
| Gộp kết quả | Tự gộp p khối, chia việc theo cụm | Không cần gộp riêng tổng tọa độ/số đếm; SSE vẫn reduction | OpenMP tự gộp tổng, số đếm và SSE |
| Cập nhật tâm | Song song theo K cụm | Song song theo K cụm | Tuần tự theo thiết kế Ngày 6 |
| Ưu điểm | Kiểm soát vùng nhớ, đệm và cách gộp | Ít bộ nhớ phụ, dễ thấy vị trí bảo vệ phép cộng | Mã gọn, không tự viết vòng gộp các bản sao |
| Hạn chế | Nhiều mã, vùng riêng và bước gộp tăng theo p; K < p làm một số luồng rảnh | Tranh chấp bộ nhớ có thể lớn | Ít kiểm soát cách gộp; tốn bộ nhớ riêng; cập nhật tuần tự có thể thành giới hạn |

## 5.6. Critical và lịch chia trong mã hiện tại

Long bổ sung Critical và lịch chia ngày 08/12, sau phần Atomic/Reduction của Huy. Nhánh Critical tính tâm gần nhất ngoài vùng găng rồi bao phần tăng số đếm và cộng tọa độ trong `omp critical(kmeans_cap_nhat)`. Mọi cụm dùng chung tên vùng găng nên mỗi lúc chỉ một luồng cộng dồn, dù hai điểm thuộc hai cụm khác nhau. Sau rào gán, cập nhật tâm chạy song song theo cụm giống Atomic. Critical dùng mảng tổng chung O(KD+K), tránh bản sao theo luồng nhưng có chi phí xếp hàng.

Cả bốn chế độ song song dùng `schedule(runtime)` ở bước gán. `src/cli_kmeans.cpp` gọi `omp_set_schedule` từ `--schedule static|dynamic|guided` và `--chunk`; mặc định static, chunk 0. Dynamic chunk 1 cấp việc từng điểm; chunk 1000 gom một nghìn điểm; guided giảm dần kích thước khối. Bước cập nhật Local/Atomic/Critical vẫn chia static, Reduction cập nhật tuần tự.

Mã hiện tại dùng `omp master` để ghi mốc thời gian và số luồng, phù hợp bộ đo GCC 13.2.0. Bản ngày 07/12 từng dùng masked để tránh cảnh báo GCC mới; đó là lịch sử, không phải mã bộ đo hiện tại. GCC 16.2.0 cảnh báo master deprecated nhưng vẫn build và đạt 20 test; phiên hoàn thiện không sửa mã thuật toán của Long.

Các mốc đo được giữ đúng cấu trúc `Fit`. `assign_ms` và `update_ms` là tổng thời gian qua các vòng Lloyd, có cả chi phí đồng bộ liên quan; không phải thời gian thuần của các phép tính số học. Local tính gộp các khối riêng vào bước cập nhật, còn reduction tính gộp của OpenMP vào bước gán. Với local/atomic, mốc phân chia được luồng chính ghi sau rào gán; do `master` không có rào riêng, các luồng khác có thể đã bắt đầu cập nhật trong lúc ghi mốc. Vì vậy, các số này dùng để quan sát phân bố chi phí theo cách cài đặt, không để so sánh tuyệt đối hai pha độc lập. Tổng `compute_ms` còn gồm cấp phát, điều khiển vòng lặp, trace nếu bật, gán lại nhãn cuối và đếm cụm rỗng.

Số liệu xếp hạng chính thức ở chương 8; kiểm tra chức năng trên máy Huy không thay cho lần đo của Long.
