# 2. Cơ sở tính toán song song

## 2.1. Kiến trúc và mô hình song song

Phân loại Flynn dựa trên số luồng lệnh và luồng dữ liệu: SISD thực hiện một luồng lệnh trên một luồng dữ liệu; SIMD dùng cùng lệnh cho nhiều dữ liệu; MISD dùng nhiều luồng lệnh cho một luồng dữ liệu; MIMD cho phép nhiều luồng lệnh xử lý nhiều luồng dữ liệu. CPU nhiều lõi chạy chương trình của nhóm được xét ở mức MIMD. Bên trong mỗi lõi, trình biên dịch còn có thể sử dụng lệnh SIMD; hai mức này không loại trừ nhau.

Chương trình OpenMP tổ chức theo SPMD: các luồng chạy cùng đoạn mã nhưng nhận những chỉ số điểm khác nhau. Các luồng trong một tiến trình dùng chung không gian địa chỉ. Mô hình UMA giả định thời gian truy cập bộ nhớ chính tương đối đồng đều giữa các bộ xử lý; cache và tranh chấp băng thông vẫn làm thời gian truy cập thực tế thay đổi. Không suy ra cấu trúc UMA hay số lõi vật lý chỉ từ số luồng OpenMP; cấu hình máy đo chính phải được TV1 xác nhận.

Song song dữ liệu áp dụng cùng thao tác lên nhiều phần dữ liệu; song song tác vụ thực hiện những công việc khác nhau đồng thời. A1 chia chỉ số phần tử để nhân rồi cộng; A2 chia điểm để tìm tâm gần nhất và chia cụm để cập nhật tâm. Vì vậy cả hai chủ yếu dùng song song dữ liệu. Các vòng Lloyd vẫn phụ thuộc nối tiếp: vòng sau phải nhận tâm đã cập nhật của vòng trước.

## 2.2. OpenMP và đồng bộ

Theo mô hình fork–join, luồng chính mở một nhóm luồng ở `#pragma omp parallel`, rồi các luồng hội lại khi kết thúc vùng. `#pragma omp for` phân phối các lần lặp cho nhóm hiện tại. Cuối vòng `omp for` mặc định có barrier ngầm, trừ khi dùng `nowait`; cuối vùng parallel cũng có đồng bộ. Trong K-means, phải hoàn tất cộng dồn trước khi đọc tổng để cập nhật, và hoàn tất cập nhật trước khi dùng tâm ở vòng tiếp theo.

Race condition xảy ra khi các luồng truy cập xung đột lên cùng vị trí nhớ, có ít nhất một thao tác ghi mà không có đồng bộ phù hợp. Trong A1, `reduction(+:sum)` tạo tổng riêng rồi gộp. Trong A2, nhãn của mỗi điểm chỉ do luồng xử lý điểm đó ghi; phần dễ tranh chấp là tổng tọa độ và số điểm của cùng cụm.

| Phương án A2 | Cách xử lý cộng dồn | Chi phí cần khảo sát |
|---|---|---|
| Local | Tổng và số đếm riêng từng luồng, gộp sau rào | Bộ nhớ theo số luồng và chi phí gộp |
| Atomic | Bảo vệ từng phép cộng vào tổng/số đếm chung | Nhiều cập nhật nguyên tử trên cùng cụm |
| Reduction | OpenMP quản lý bản sao riêng của các đoạn mảng và gộp | Bộ nhớ riêng, chi phí gộp phụ thuộc runtime |
| Critical | Một vùng găng có tên bao quanh cộng điểm vào cụm | Các luồng phải lần lượt đi qua vùng găng |

Atomic bảo vệ một cập nhật, không bảo đảm mọi điểm đã được xử lý; do đó vẫn cần rào trước cập nhật tâm. Critical bảo vệ cả khối lệnh nhưng có thể hạn chế mức song song. Local và reduction giảm việc ghi đồng thời vào tổng chung, đổi lại cần thêm bộ nhớ xấp xỉ $O(pKD+pK)$.

False sharing khác race: các luồng có thể ghi các biến riêng biệt đúng về logic, nhưng các biến nằm trên cùng cache line khiến hệ thống liên tục chuyển quyền sở hữu dòng cache. Mã local làm tròn bước vùng riêng theo 64 byte nhằm giảm hiện tượng này; hiệu quả còn phụ thuộc căn chỉnh và kiến trúc thực tế.

`schedule(static)` phân chia công việc trước khi chạy, thường có chi phí điều phối thấp. `dynamic` cấp các khối cho luồng rảnh; chunk nhỏ tăng số lần cấp việc. `guided` bắt đầu với khối lớn rồi giảm dần. Trong A2, `schedule(runtime)` lấy lựa chọn từ `omp_set_schedule`, được CLI thiết lập bằng `--schedule` và `--chunk`. A1 dùng static. Các điểm A2 có cùng K và D nên công việc tương đối đều, nhưng lựa chọn lịch tốt nhất vẫn phải được đo.

## 2.3. Quy trình PCAM

| Bước | A1 | A2 |
|---|---|---|
| Partitioning — phân chia | Tách các tích $x_i y_i$ | Chia theo điểm khi gán và theo cụm khi cập nhật |
| Communication — trao đổi | Gộp tổng riêng | Đọc tâm chung, gộp tổng và số đếm sau bước gán |
| Agglomeration — gom việc | Gom chỉ số liên tiếp, tránh một tác vụ cho mỗi phép nhân | Gom nhiều điểm cho mỗi luồng; dùng bộ đệm riêng để giảm tranh chấp |
| Mapping — ánh xạ | Chia static cho nhóm luồng | Chia điểm bằng lịch runtime; phân phối các cụm khi cập nhật |

Trong bộ nhớ chia sẻ, trao đổi không nhất thiết là gửi thông điệp. Việc đọc tổng của luồng khác sau rào và đọc tâm mới chính là trao đổi dữ liệu. Khi K nhỏ hơn số luồng, bước cập nhật theo cụm có thể không dùng hết các luồng dù bước gán vẫn có nhiều điểm để chia.

## 2.4. Các chỉ số đánh giá

Về mô hình, thời gian song song gồm tính toán, giao tiếp và chờ:

$$T_p=T_{\mathrm{tính}}+T_{\mathrm{giao\ tiếp}}+T_{\mathrm{chờ}}.$$

Đây là cách phân tích chi phí, không phải ba bộ đếm độc lập trong chương trình. Các mốc assign/update thực tế đã bao gồm một phần đồng bộ và truy cập bộ nhớ. Thời gian compute gồm lời gọi K-means và lần gán cuối; total còn gồm chuẩn bị dữ liệu, runtime và chọn tâm.

Với $T_1$ là median của bản serial và $T_p$ là median của bản song song cùng cấu hình:

$$S_p=\frac{T_1}{T_p},\qquad E_p=\frac{S_p}{p}.$$

Speedup lớn hơn 1 biểu thị giảm thời gian so với serial. Efficiency đánh giá mức tận dụng khi tăng số luồng; báo cáo phần trăm bằng $100E_p$. Script tính riêng speedup compute và total. Baseline phải cùng khối thí nghiệm, N, D, K, khởi tạo, seed, giới hạn vòng và CPU; dùng serial một luồng, static, chunk 0. Bản OpenMP một luồng không thay thế baseline này.

Nếu phần tuần tự chiếm tỷ lệ $f$, mô hình Amdahl với khối lượng cố định và không có chi phí phụ cho:

$$S_p\leq\frac{1}{f+(1-f)/p}.$$

Giới hạn khi tăng vô hạn số luồng là $1/f$ nếu $f>0$. Trong thực tế, đồng bộ và băng thông có thể làm speedup thấp hơn. Chỉ số Karp–Flatt với $p>1$ là:

$$e=\frac{1/S_p-1/p}{1-1/p}.$$

Chỉ số này phản ánh cả phần tuần tự và chi phí phụ quan sát được. Nếu e tăng khi thêm luồng, cần xem xét tranh chấp và đồng bộ; không coi e là phép đo trực tiếp tỷ lệ mã nguồn tuần tự. Giá trị âm có thể xuất hiện khi speedup vượt tuyến tính hoặc do nhiễu; không tự ép về 0.

Median là giá trị giữa của dãy đã sắp xếp (hoặc trung bình hai giá trị giữa khi số mẫu chẵn), ít nhạy với một lần đo bất thường hơn trung bình cộng. Với n mẫu, phân vị inclusive tại tỷ lệ q nội suy ở vị trí $(n-1)q$ tính từ 0. Q1 và Q3 ứng với q bằng 0,25 và 0,75; $IQR=Q_3-Q_1$ mô tả độ rộng 50% mẫu giữa. Với năm mẫu, Q1, median và Q3 lần lượt là mẫu thứ 2, 3, 4. Min–max cho biết toàn bộ phạm vi dao động. Một mẫu có Q1 = Q3 = median nhưng IQR bằng 0 khi đó không chứng minh phép đo ổn định.

Script báo thêm $T_{\mathrm{compute,median}}/I_{\mathrm{median}}$ để tham khảo thời gian mỗi vòng Lloyd. Tỷ số này còn chứa lần gán cuối và chi phí cố định, nên không phải thời gian thuần của một vòng. Khi IQR lớn so với chênh lệch giữa các phương án, cần đo lại trước khi kết luận.
