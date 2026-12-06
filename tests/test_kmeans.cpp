// Kiem thu K-means: ban tuan tu va ban local.
#include "kmeans_check.hpp"

using testing::check_fit;
using testing::check_same;
using testing::close;
using testing::rejects;
using testing::require;

TEST_CASE(kmeans_vi_du_tinh_tay_4_diem) {
    testing::use_schedule();
    // Diem (0,0) (0,2) (10,10) (10,12), tam dau (0,0) va (10,10).
    // Vong 1: nhan {0,0,1,1}, tam moi (0,1) va (10,11), dich chuyen 1.
    // Vong 2: nhan giu nguyen, dich chuyen 0 -> dung. SSE = 1+1+1+1 = 4.
    const auto data = lab::load_csv(testing::sample_csv_path());
    for (auto mode : {lab::Mode::serial, lab::Mode::local}) {
        for (int p : {1, 2, 4}) {
            const auto fit = lab::kmeans(data, {0, 0, 10, 10}, mode, p, 20, 0.0, true);
            require(fit.converged && fit.iterations == 2, "phai hoi tu sau 2 vong");
            require(fit.centers == std::vector<double>{0, 1, 10, 11}, "sai tam");
            require(fit.labels == std::vector<std::size_t>{0, 0, 1, 1}, "sai nhan");
            require(fit.sse == 4 && fit.final_empty == 0, "sai SSE");
            require(fit.threads == (mode == lab::Mode::serial ? 1 : p), "sai so luong thuc te");
            check_fit(data, fit);
        }
    }
    
    // Vi du 6 diem 1 chieu 0 2 10 12 20 22, tam dau 0 10 20.
    // Vong 1: nhan {0,0,1,1,2,2}, tam moi 1 11 21, dich chuyen 1.
    // Vong 2: nhan giu nguyen, dich chuyen 0 -> dung. SSE = 6 * 1 = 6.
    const lab::Data line{6, 1, {0, 2, 10, 12, 20, 22}};
    for (auto mode : {lab::Mode::serial, lab::Mode::local}) {
        for (int p : {1, 2, 4}) {
            const auto fit = lab::kmeans(line, {0, 10, 20}, mode, p, 20, 0.0, true);
            require(fit.converged && fit.iterations == 2, "6 diem: sai so vong");
            require(fit.centers == std::vector<double>{1, 11, 21}, "6 diem: sai tam");
            require(fit.labels == std::vector<std::size_t>{0, 0, 1, 1, 2, 2}, "6 diem: sai nhan");
            require(fit.sse == 6 && fit.final_empty == 0, "6 diem: sai SSE");
            check_fit(line, fit);
        }
    }
}

TEST_CASE(kmeans_cum_rong_diem_trung_va_hoa) {
    testing::use_schedule();
    lab::Data same;
    same.n = 4;
    same.d = 1;
    same.values = {7, 7, 7, 7};
    for (auto mode : {lab::Mode::serial, lab::Mode::local}) {
        // 4 tam trung nhau: moi diem hoa voi ca 4 tam -> chon tam 0; tam 1..3 rong.
        const auto fit = lab::kmeans(same, {7, 7, 7, 7}, mode, 4, 20, 0.0, true);
        require(fit.labels == std::vector<std::size_t>(4, 0), "hoa phai chon tam chi so nho");
        require(fit.final_empty == 3 && fit.sse == 0, "phai co 3 cum rong, SSE = 0");
    }
}

TEST_CASE(kmeans_k1_tran_vong_va_tham_so_sai) {
    testing::use_schedule();
    lab::Data line;
    line.n = 3;
    line.d = 1;
    line.values = {0, 8, 20};
    for (auto mode : {lab::Mode::serial, lab::Mode::local}) {
        const auto one = lab::kmeans(line, {0}, mode, 4, 20, 1e-12, true);
        require(one.converged && close(one.centers[0], 28.0 / 3), "K = 1: tam phai la trung binh");

        // Tran 1 vong, nguong 0: tam (0, 8) -> (0, 14), dich 6 > 0 -> cham tran.
        const auto capped = lab::kmeans(line, {0, 8}, mode, 4, 1, 0.0, true);
        require(!capped.converged && capped.iterations == 1, "phai cham tran sau 1 vong");
        require(close(capped.trace.back().max_center_shift, 6), "do dich phai bang 6");
        check_fit(line, capped);

        // Dat nguong dung o vong cuoi duoc phep van tinh la hoi tu.
        const auto at_cap = lab::kmeans(line, {0, 8}, mode, 4, 1, 6.0, true);
        require(at_cap.converged && at_cap.iterations == 1, "dat nguong o vong cuoi phai la hoi tu");
    }
    rejects([&] { lab::kmeans(line, {0}, lab::Mode::local, 0, 10, 0.0); }, "threads = 0");
    rejects([&] { lab::kmeans(line, {0}, lab::Mode::local, 2, 0, 0.0); }, "max_iterations = 0");
    rejects([&] { lab::kmeans(line, {0}, lab::Mode::local, 2, 10, -1.0); }, "tolerance < 0");
    rejects([&] { lab::kmeans(line, {0, 1, 2, 3}, lab::Mode::serial, 1, 10, 0.0); }, "k > n");
}

TEST_CASE(kmeans_local_giong_tuan_tu) {
    testing::use_schedule();
    const auto data = lab::make_data(701, 5, 4, 127);
    for (auto init : {lab::Init::random, lab::Init::plus_plus}) {
        const auto start = lab::initialize(data, 4, init, 42);
        const auto ref = lab::kmeans(data, start, lab::Mode::serial, 1, 100, 0.001, true);
        require(ref.converged, "du lieu thu phai hoi tu");
        check_fit(data, ref);
        for (int p : {1, 2, 3, 4}) {
            const auto fit = lab::kmeans(data, start, lab::Mode::local, p, 100, 0.001, true);
            check_same(fit, ref);
            check_fit(data, fit);
        }
    }
}
