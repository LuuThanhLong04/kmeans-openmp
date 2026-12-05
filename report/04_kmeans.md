# 4. Thuật toán Lloyd K-means

Phần này trình bày thiết kế thuật toán theo hướng dẫn Ngày 4 do Long cung cấp trong gói `TTSSnew- 12.5.zip`, đối chiếu với `include/parallel_lab.hpp`. Đến ngày 05/12/2026, nhóm đã có dữ liệu, bài A1 và hàm khởi tạo `lab::initialize`. Vòng lặp Lloyd và các chế độ cập nhật tâm thuộc kế hoạch Ngày 5–6, chưa được cài đặt trong kho tại thời điểm viết phần này.

## 4.1. Hàm mục tiêu

Cho tập dữ liệu gồm N điểm, mỗi điểm có D tọa độ, và số cụm K với 1 ≤ K ≤ N. Ký hiệu điểm thứ i là $x_i \in \mathbb{R}^D$, tâm cụm j là $\mu_j$, còn $c_i$ là nhãn cụm của điểm i. Hàm mục tiêu là tổng bình phương sai số (SSE):

$$
\operatorname{SSE}(c,\mu)=\sum_{i=0}^{N-1}\|x_i-\mu_{c_i}\|_2^2
=\sum_{i=0}^{N-1}\sum_{q=0}^{D-1}(x_{iq}-\mu_{c_iq})^2.
$$

K-means tìm nhãn và tâm để SSE nhỏ. Khi so sánh trên cùng dữ liệu và cùng K, SSE nhỏ hơn nghĩa là các điểm gần tâm của mình hơn theo khoảng cách Euclid. Điều này không tự chứng minh các cụm có ý nghĩa thực tế; kết quả còn phụ thuộc cách biểu diễn và thang đo của các thuộc tính. Trong dự án, `Data::values` lưu các tọa độ theo hàng, còn các tâm được lưu liên tiếp trong một vector có K·D phần tử.

## 4.2. Một vòng lặp Lloyd

Ở bước gán, thuật toán giữ bộ tâm cố định và tìm tâm gần nhất cho từng điểm:

$$
c_i=\arg\min_{0\le j<K}\|x_i-\mu_j\|_2^2.
$$

Không cần khai căn vì thứ tự các khoảng cách không đổi khi bình phương. Theo thiết kế của nhóm, nếu hai tâm cách điểm bằng nhau thì chọn tâm có chỉ số nhỏ hơn. Có thể thực hiện quy tắc này bằng cách duyệt tâm theo chỉ số tăng dần và chỉ thay lựa chọn khi khoảng cách mới nhỏ hơn nghiêm ngặt.

Ở bước cập nhật, thuật toán giữ nhãn cố định. Với tập điểm $C_j=\{i:c_i=j\}$ và số điểm $n_j=|C_j|$, tâm mới của cụm không rỗng là:

$$
\mu_j^{\mathrm{new}}=\frac{1}{n_j}\sum_{i\in C_j}x_i.
$$

Phép cộng và chia được thực hiện trên từng tọa độ. Nếu $n_j=0$, nhóm dự kiến giữ nguyên tâm cũ để tránh chia cho 0. Vì vậy, việc yêu cầu K tâm không có nghĩa là kết quả cuối luôn có K cụm không rỗng; trường `Fit::final_empty` dùng để ghi lại số cụm rỗng sau lần gán cuối.

## 4.3. Vì sao SSE không tăng

Trong bước gán, mỗi điểm được đưa về tâm gần nhất trong cùng bộ tâm, nên đóng góp của điểm đó vào SSE không lớn hơn trước. Cộng trên mọi điểm cho thấy SSE không tăng. Trong bước cập nhật, với nhãn đã cố định, trung bình tọa độ là vị trí tối thiểu hóa tổng bình phương khoảng cách trong từng cụm. Cụ thể, nếu $\bar{x}_j$ là trung bình của cụm không rỗng thì:

$$
\sum_{i\in C_j}\|x_i-\mu\|^2
=\sum_{i\in C_j}\|x_i-\bar{x}_j\|^2+n_j\|\mu-\bar{x}_j\|^2.
$$

Số hạng cuối không âm và bằng 0 tại $\mu=\bar{x}_j$. Cụm rỗng không đóng góp vào tổng, nên giữ tâm cũ cũng không làm SSE tăng. Hai bước do đó tạo một dãy SSE không tăng và bị chặn dưới bởi 0 trong số học chính xác. Khi chạy bằng số thực, phép cộng và làm tròn có thể tạo sai lệch nhỏ; cần xét sai số khi kiểm tra tính đơn điệu.

Lloyd tối ưu luân phiên nhãn và tâm, không tìm trên toàn bộ các cách phân cụm cùng lúc. Thuật toán có thể dừng ở một cấu hình ổn định hoặc nghiệm tối ưu cục bộ và không bảo đảm tối ưu toàn cục. Nếu dừng sớm theo ngưỡng hoặc giới hạn vòng lặp, ngay cả trạng thái ổn định cũng chưa chắc đã đạt. Vì vậy, tâm ban đầu ảnh hưởng đến kết quả và cần được khảo sát với nhiều seed trong phần thực nghiệm sau này.

## 4.4. Tiêu chí dừng

Sau vòng t, độ dịch chuyển tâm lớn nhất được xác định bằng:

$$
\Delta_t=\max_{0\le j<K}\|\mu_j^{(t+1)}-\mu_j^{(t)}\|_2.
$$

Thiết kế dừng khi $\Delta_t\le\varepsilon$ và đặt `Fit::converged = true`. Nếu hết số vòng cho phép mà chưa đạt ngưỡng, trường này bằng `false`. Cần xét điều kiện đạt ngưỡng trước điều kiện chạm giới hạn: đạt ngưỡng ngay ở vòng cuối vẫn được tính là hội tụ theo tiêu chí của chương trình. Nếu dùng bình phương khoảng cách để tránh khai căn, phải so với $\varepsilon^2$, không so trực tiếp với $\varepsilon$.

Tài liệu Ngày 4 nêu epsilon bằng `0,001` và số vòng tối đa mặc định là `80`. Tuy nhiên, chữ ký `lab::kmeans` hiện yêu cầu truyền rõ `max_iterations` và `tolerance`; chỉ tham số `trace` có mặc định `false`. Vì chưa có phần cài đặt Lloyd và lệnh `a2`, hai giá trị trên là cấu hình dự kiến theo tài liệu, chưa phải mặc định đã hoạt động trong chương trình.

Sau lần cập nhật cuối, nhãn từ bước gán trước đó có thể không còn ứng với bộ tâm mới. Thiết kế vì thế yêu cầu gán lại nhãn, tính SSE và đếm cụm rỗng theo tâm cuối trước khi trả `Fit`; lần gán này không tính là một vòng Lloyd mới. `Fit::iterations` đếm các vòng đã thực hiện. Khi bật trace, `sse_before_update` ghi SSE trước cập nhật, còn `max_center_shift` ghi độ dịch chuyển sau cập nhật; không nên nhầm SSE trong trace với SSE cuối của kết quả.

## 4.5. Khởi tạo tâm

Hàm `lab::initialize(data, k, method, seed)` trong `src/init.cpp` chọn tâm là các hàng có thật trong dữ liệu. Hàm từ chối dữ liệu rỗng, D bằng 0, kích thước không khớp N·D hoặc phép nhân kích thước bị tràn, tọa độ không hữu hạn, K ngoài đoạn [1, N] và phương pháp không thuộc `Init::random` hoặc `Init::plus_plus`. Các lỗi đầu vào này được báo bằng `std::invalid_argument`.

Với Random, mảng chỉ số ban đầu là 0, 1, …, N−1. Ở bước c của hoán vị từng phần Fisher–Yates, chọn đều một vị trí trong đoạn [c, N−1], đổi chỗ phần tử tại đó với phần tử ở vị trí c, rồi lấy hàng dữ liệu tương ứng làm tâm. Chỉ cần K bước đổi chỗ vì chỉ sử dụng K phần tử đầu. Phần đã chọn luôn tách khỏi phần còn lại, nên không thể chọn lại cùng một chỉ số. Hai hàng có tọa độ giống nhau vẫn là hai chỉ số hợp lệ khác nhau.

Với K-means++, tâm đầu tiên được chọn đều trong N điểm. Gọi M là tập tâm đã chọn và đặt:

$$
D_i^2=\min_{\mu\in M}\|x_i-\mu\|_2^2,
\qquad P(i)=\frac{D_i^2}{\sum_{r=0}^{N-1}D_r^2}.
$$

Mỗi lần thêm tâm, mảng `nearest` được cập nhật bằng giá trị nhỏ hơn giữa khoảng cách gần nhất cũ và bình phương khoảng cách đến tâm vừa thêm. Như vậy, không phải tính lại khoảng cách đến tất cả các tâm đã chọn. Thuật toán lấy một số ngẫu nhiên trên khoảng tổng trọng số rồi duyệt tổng cộng dồn để chọn điểm; các điểm ở xa bộ tâm hiện có nhận xác suất lớn hơn. Đây là xu hướng xác suất, không phải bảo đảm luôn lấy đúng một tâm ở mỗi nhóm.

Mảng `chosen` đánh dấu các chỉ số đã dùng và đặt trọng số của chúng bằng 0. Nếu mọi trọng số bằng 0, tất cả các vị trí dữ liệu đều đã trùng tọa độ với ít nhất một tâm; thuật toán lấy một chỉ số chưa chọn làm dự phòng để vẫn trả đủ K tâm. Mã giữ chỉ số chưa chọn có khoảng cách lớn nhất làm dự phòng; khi mọi khoảng cách bằng 0 thì lấy chỉ số chưa chọn đầu tiên. Dự phòng này cũng bảo vệ trường hợp sai số cộng dồn khiến vòng chọn không tìm được điểm. Vì chỉ chọn tâm tiếp theo khi số tâm hiện tại nhỏ hơn K ≤ N, luôn còn ít nhất một chỉ số chưa dùng.

So với mã mẫu trong tài liệu của Long, bản cài đặt bổ sung kiểm tra đầu vào và dùng `long double` khi tính D², đồng thời chia các trọng số cho giá trị lớn nhất trước khi cộng. Cùng chia cho một hệ số dương không đổi tỷ lệ xác suất, nhưng giúp tránh tràn tổng. Trên GCC UCRT64 đang dùng, `long double` có miền biểu diễn rộng hơn `double`, hỗ trợ các tọa độ rất lớn hoặc rất nhỏ tốt hơn. Nếu khoảng cách vẫn vượt miền số của kiểu tính toán, hàm báo `std::runtime_error`; không bảo đảm xử lý mọi miền số trên mọi nền tảng.

Hai cách đều dùng `std::mt19937_64` với seed truyền vào. Cùng dữ liệu, phương pháp, seed và môi trường thư viện C++ sẽ cho cùng kết quả. Không cam kết chuỗi tâm giống từng bit giữa các thư viện chuẩn khác nhau vì cách hiện thực phân phối ngẫu nhiên có thể khác. Khởi tạo được thực hiện tuần tự; việc đo `init_ms` thuộc phần lệnh `a2` dự kiến. Chưa có số liệu thực nghiệm để khẳng định K-means++ luôn cho SSE tốt hơn Random trên dữ liệu của nhóm.

## 4.6. Độ phức tạp

Mỗi vòng Lloyd cần Θ(N·K·D) cho bước gán, Θ(N·D + K·D) cho bước cộng và tính lại tâm. Với I vòng, tổng công việc chính là Θ(I·N·K·D); lần gán cuối cần thêm Θ(N·K·D). Đây là chi phí thiết kế tuần tự, chưa bao gồm thời gian khởi tạo, đọc dữ liệu và tạo luồng.

Phần chọn tâm Random trong mã mẫu có chi phí Θ(N + K·D): khởi tạo mảng chỉ số, thực hiện K lần đổi chỗ và sao chép K hàng. Bản hiện tại kiểm tra toàn bộ tọa độ hữu hạn trước khi chọn nên tổng chi phí Random là Θ(N·D + N + K·D). K-means++ cần Θ(N·K·D), bao gồm các lần cập nhật khoảng cách và quét trọng số. Với K = 1, riêng bước kiểm tra dữ liệu đã cần Θ(N·D).

Dữ liệu chiếm Θ(N·D), nhãn Lloyd chiếm Θ(N), còn tâm, tổng tọa độ và bộ đếm chiếm Θ(K·D + K). Riêng khởi tạo dùng Θ(N + K·D) bộ nhớ ngoài dữ liệu: mảng chỉ số của Random hoặc `nearest` và `chosen` của K-means++, cộng vector tâm trả về. Nếu bật trace, cần thêm Θ(I). Cách cập nhật `local` dự kiến dùng các tổng riêng cho P luồng, nên cần thêm Θ(P·K·D + P·K) bộ nhớ trước khi gộp.

## 4.7. Phụ thuộc dữ liệu và khả năng song song hóa

Vòng Lloyd tiếp theo phải dùng tâm do vòng trước tính xong, nên không thể chạy các vòng độc lập đồng thời. Phần có thể song song nằm bên trong mỗi vòng. Trong bước gán, các luồng chỉ đọc dữ liệu và bộ tâm cố định; mỗi luồng tính nhãn cho một nhóm điểm rồi ghi vào các phần tử nhãn riêng. Đây là song song dữ liệu, tương ứng với nội dung phụ thuộc dữ liệu trong dàn ý bài giảng mà tài liệu Ngày 4 liên hệ.

Khi cập nhật, nhiều điểm có thể thuộc cùng cụm. Nếu nhiều luồng cùng cộng trực tiếp vào một tổng tọa độ hoặc bộ đếm chung mà không đồng bộ, sẽ xảy ra tranh chấp dữ liệu và mất kết quả cộng. Kế hoạch của nhóm là so sánh tổng riêng theo luồng rồi gộp (`local`), `atomic`, `reduction` trên mảng và vùng `critical`. Các cách này khác nhau về bộ nhớ phụ, số thao tác đồng bộ và mức độ tranh chấp; chưa thể kết luận cách nào nhanh nhất trước khi đo.

Cần hoàn tất các đóng góp và gộp tổng trước khi chia ra tâm mới, rồi bảo đảm tâm mới đã sẵn sàng trước vòng tiếp theo. Barrier hoặc đồng bộ tương đương thực hiện các quan hệ phụ thuộc đó. Thứ tự cộng số thực có thể khác giữa các cách chia việc, nên kiểm chứng song song cần dùng sai số hợp lý thay vì yêu cầu mọi kết quả bằng nhau từng bit.

## 4.8. K-means theo mô hình Map-Reduce

Có thể nhìn một vòng Lloyd dưới dạng Map-Reduce. Bước map nhận một điểm, tìm tâm gần nhất và sinh đóng góp có khóa là chỉ số cụm, giá trị là cặp `(tọa độ điểm, 1)`. Bước reduce nhóm theo khóa, cộng các vector tọa độ và số lượng điểm, rồi chia tổng tọa độ cho số điểm để tạo tâm mới. Khóa không nhận đóng góp tương ứng với cụm rỗng và được xử lý bằng quy tắc giữ tâm cũ.

Trong thiết kế OpenMP của nhóm, map sẽ là vòng gán chia theo điểm, còn reduce là các phép cộng dồn và gộp theo cụm trong bộ nhớ chia sẻ. Không cần tạo thật các cặp khóa–giá trị hay dùng hệ thống MapReduce phân tán: mảng tổng và bộ đếm có thể biểu diễn trực tiếp các đóng góp. Cách nhìn này giúp tách phần xử lý độc lập theo điểm khỏi phần cần phối hợp giữa các luồng, đồng thời giải thích vì sao mỗi vòng phải hoàn tất bước reduce trước khi bắt đầu vòng tiếp theo.
