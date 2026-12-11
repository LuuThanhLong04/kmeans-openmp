# 10. Kết luận

**Trạng thái bản nháp:** chương 8–9 chưa có trong commit của Long, đang chờ Long bổ sung theo lựa chọn của Huy. Các số trong chương này được đối chiếu trực tiếp với CSV chính thức, không được coi là đã đối chiếu với phần nhận xét chương 8–9 của Long.

## 10.1. Kết quả đạt được

Đồ án cài đặt A1 tích vô hướng và A2 K-means Lloyd bằng C++17/OpenMP. Các kết luận dưới đây lấy từ `results/may_tv1/tong_hop.csv` và `results/may_tv1_hoitu/tong_hop.csv` trong commit `cd57551` của Long. Thời gian là median phần compute; IQR mô tả độ phân tán, không phải khoảng tin cậy. Mỗi cấu hình hiệu năng có năm lần đo trên i5-12400F, 6 lõi vật lý và 12 luồng logic. Metadata ghi thời điểm đo 09/12/2026, còn commit được tạo 10/12/2026; nhóm cần xác nhận chênh lệch ngày này trước khi nộp.

**A1.** Với N = 10⁷, speedup đạt 1,31× ở 6 luồng và 1,35× ở 12 luồng; efficiency tương ứng 21,85% và 11,25%. Với N = 10⁵, hai speedup chỉ là 0,63× và 0,39×: chi phí chia việc và đồng bộ lớn hơn lợi ích. N = 10⁶ đạt 2,77× ở 6 luồng, cao hơn N = 10⁷. Vì vậy, tăng quy mô không bảo đảm speedup luôn tăng. A1 đọc hai số double cho một phép nhân và một phép cộng, nên giới hạn băng thông/cache là cách giải thích phù hợp cho mức tăng thấp ở N lớn; nhóm chưa đo bộ đếm phần cứng để xác nhận riêng từng nguyên nhân.

**A2.** Local chia bước gán theo điểm, sau đó gộp và cập nhật theo cụm. Tại N = 10⁶, D = 12, K = 8, khởi tạo kpp seed 42, Local giảm compute từ 284,17 ms ở 6 luồng xuống 176,99 ms ở 12 luồng. Speedup so với serial tăng từ 3,39× lên 5,45×, efficiency từ 56,58% xuống 45,42%. Tốc độ 12 luồng cao hơn 6 luồng khoảng 60,56% (tỉ số thời gian 1,606 lần), tương đương thời gian giảm 37,72%, chưa gấp đôi. Với N = 10⁴, 12 luồng lại chậm hơn 6 luồng. Hai luồng logic trên một lõi chia sẻ tài nguyên thực thi; lợi ích quan sát được phụ thuộc quy mô và không thể quy toàn bộ chênh lệch cho một yếu tố phần cứng.

Bảng 10.1 so sánh đồng bộ tại N = 100.000, D = 12, K = 8, kpp seed 42, 6 luồng; riêng serial dùng một luồng. Baseline thuộc chính khối `a2_sync`.

| Phương án | Compute median (ms) | IQR (ms) | Speedup |
|---|---:|---:|---:|
| Serial | 38,55 | 2,26 | 1,00× |
| Local | 14,91 | 1,27 | 2,59× |
| Atomic | 93,85 | 0,66 | 0,41× |
| Reduction | 13,78 | 0,32 | 2,80× |
| Critical | 170,14 | 3,85 | 0,23× |

Local và Reduction tránh ghi tranh chấp trong bước gán bằng tổng riêng. Atomic phải bảo vệ mỗi phép cộng vào số đếm và tổng tọa độ; Critical dùng một vùng găng chung cho phần cộng dồn của mỗi điểm. Với cấu hình trên, cả Atomic và Critical chậm hơn serial. Reduction có median thấp nhất trong bốn cách ở 6 luồng, nhưng không suy rộng thứ hạng này cho mọi bộ dữ liệu. Bản Reduction hiện cập nhật tâm tuần tự sau khi OpenMP gộp xong; Local, Atomic và Critical cập nhật song song theo cụm. Đồ án chưa có số đo Reduction tại N = 10⁶, nên không gán speedup Local cho Reduction.

Về lịch chia, khối `a2_sched` ở 6 luồng cho static 14,74 ms (IQR 2,44), dynamic chunk 1 là 183,12 ms (4,77), dynamic chunk 1000 là 13,17 ms (0,52), guided là 13,56 ms (0,63). Dynamic chunk 1 chậm hơn static khoảng 12,42 lần; cấp phát công việc quá nhỏ gây chi phí lớn. Dynamic 1000 và guided có median thấp hơn static trong lần đo này, nhưng chênh lệch nhỏ so với độ phân tán của static, nên chưa khẳng định ưu thế ổn định chỉ từ năm lần đo. Ở 12 luồng, các median lần lượt là 12,31; 234,60; 10,34; 10,55 ms. Không kết luận static nhanh nhất trái với số liệu.

**Tính đúng và hội tụ.** Bộ hiệu năng có 580 mẫu, 116 cấu hình; 70 cấu hình A2 song song đều khớp serial về SSE trong dung sai, số vòng và trạng thái dừng. Không thiếu baseline hoặc cấu hình chưa được kiểm chứng. Có 40 lượt chạm trần, thuộc 8 cấu hình A2; chạm trần là trạng thái dừng cần báo cáo, không tự động là lỗi song song. Bộ hội tụ chạy một lần mỗi cấu hình: 11/20 cấu hình chạm trần 80, còn ở trần 400 cả 20 cấu hình đạt ngưỡng, muộn nhất vòng 364. K-means++ không luôn đạt SSE thấp hơn Random ở mọi seed; cần xét cả thời gian khởi tạo, số vòng và trạng thái dừng.

Bộ C++ hiện có 20 test; lần build cục bộ ngày 10/12 đạt 20/20, cùng năm nhóm kiểm thử Python đạt. Log Archer của Long có 20/20 test và không có cảnh báo race trong các lượt đã ghi; ca đối chứng bỏ rào ghi tám cảnh báo. Log ASan/UBSan đạt 20/20, không có chẩn đoán lỗi được ghi. Valgrind báo `definitely lost = 0`, `indirectly lost = 0`, `ERROR SUMMARY = 0` cho năm chế độ, nhưng bốn chế độ song song còn `possibly lost = 960 bytes in 3 blocks`, với stack liên quan cấp phát TLS/runtime. Do đó, kết luận phù hợp là chưa phát hiện lỗi trong phạm vi kiểm tra và không có rò rỉ chắc chắn được báo; không khẳng định tuyệt đối không có race hoặc không rò rỉ bộ nhớ.

### Các hình chính thức dùng để đối chiếu kết luận

Sáu hình dưới lấy nguyên bản từ dữ liệu Long đã commit, đặt tại bản nháp chương 10 để Huy xem cùng kết luận trong khi chờ chương 8–9. Khi Long bổ sung, nhóm có thể chuyển chúng về đúng chương để tránh lặp hình.

![Hình 10.1. A1: N nhỏ chịu chi phí song song; N lớn tăng tốc hạn chế](results/may_tv1/figures/a1_tang_toc.png){width=95%}

![Hình 10.2. Local: quy mô một triệu điểm có mức tăng tốc cao nhất trong ba quy mô](results/may_tv1/figures/a2_tang_toc.png){width=95%}

![Hình 10.3. Atomic và Critical chậm hơn serial trong khối đồng bộ](results/may_tv1/figures/a2_dong_bo.png){width=95%}

![Hình 10.4. Dynamic chunk 1 có chi phí cao; không kết luận static nhanh nhất](results/may_tv1/figures/a2_lich_chia.png){width=95%}

![Hình 10.5. Khởi tạo ảnh hưởng SSE và số vòng; K-means++ không luôn tốt hơn](results/may_tv1/figures/a2_khoi_tao.png){width=95%}

![Hình 10.6. Nâng trần giúp các ca chạm trần 80 đạt ngưỡng; panel trace chỉ vẽ tối đa sáu ca](results/may_tv1_hoitu/figures/hoi_tu.png){width=95%}

## 10.2. Giới hạn

Kết quả hiệu năng được đo trên một máy chính và dữ liệu tổng hợp; chưa phản ánh tập dữ liệu thực hoặc nhiều kiến trúc CPU. Năm seed khởi tạo chỉ khảo sát độ nhạy trên tập dữ liệu đang dùng. Bộ hội tụ có một lần chạy mỗi cấu hình nên không dùng thời gian của bộ này để xếp hạng hiệu năng. Việc sinh dữ liệu và chọn tâm còn tuần tự; speedup compute không đại diện cho speedup toàn bộ quy trình.

Chi phí vùng song song, rào, gộp tổng, băng thông và bộ nhớ riêng giới hạn khả năng mở rộng. Khi số cụm nhỏ hơn số luồng, bước cập nhật theo cụm không sử dụng hết nhóm luồng. Chưa có đo hardware counters, kiểm soát topology affinity theo lõi vật lý, hoặc kiểm định thống kê để tách ảnh hưởng từng yếu tố. Các log động chỉ bao phủ những đầu vào và lịch thực thi đã chạy.

## 10.3. Hướng phát triển

Có thể giữ một vùng OpenMP qua nhiều vòng Lloyd để giảm chi phí mở vùng, nhưng phải giữ đúng các rào và điều kiện dừng chung. Tiếp theo là song song hóa phần tính khoảng cách trong khởi tạo K-means++, thử K-means|| hoặc Elkan/Hamerly để giảm số phép tính khoảng cách. Với dữ liệu vượt bộ nhớ một máy, có thể nghiên cứu MPI và Allreduce cho tổng/số đếm; GPU phù hợp để khảo sát khi phần tính đủ lớn. Mọi hướng mở rộng cần được so sánh lại với baseline trên dữ liệu thực, cùng tiêu chí SSE và hội tụ.
