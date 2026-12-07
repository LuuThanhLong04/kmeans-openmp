// Kiem thu atomic/reduction va stress ca ba che do song song.
#include "kmeans_check.hpp"

using testing::check_fit;
using testing::check_same;
using testing::require;

TEST_CASE(kmeans_atomic_reduction_vi_du_4_diem) {
    testing::use_schedule();
    const auto data = lab::load_csv(testing::sample_csv_path());
    for (auto mode : {lab::Mode::atomic, lab::Mode::reduction}) {
        for (int p : {1, 2, 4}) {
            const auto fit = lab::kmeans(data, {0, 0, 10, 10}, mode, p, 20, 0.0, true);
            require(fit.converged && fit.iterations == 2, "phai hoi tu sau 2 vong");
            require(fit.centers == std::vector<double>{0, 1, 10, 11}, "sai tam");
            require(fit.labels == std::vector<std::size_t>{0, 0, 1, 1}, "sai nhan");
            require(fit.sse == 4 && fit.final_empty == 0, "sai SSE hoac cum rong");
            require(fit.threads == p, "sai so luong thuc te");
            check_fit(data, fit);
        }
    }
}

TEST_CASE(kmeans_atomic_reduction_giong_tuan_tu) {
    testing::use_schedule();
    const auto data = lab::make_data(701, 5, 4, 127);
    for (auto init : {lab::Init::random, lab::Init::plus_plus}) {
        const auto start = lab::initialize(data, 4, init, 42);
        const auto ref = lab::kmeans(data, start, lab::Mode::serial, 1, 100, 0.001, true);
        require(ref.converged, "du lieu thu phai hoi tu");
        check_fit(data, ref);
        for (auto mode : {lab::Mode::atomic, lab::Mode::reduction}) {
            for (int p : {1, 2, 3, 4}) {
                const auto fit = lab::kmeans(data, start, mode, p, 100, 0.001, true);
                require(fit.threads == p && fit.final_empty == ref.final_empty,
                        "sai so luong hoac cum rong");
                check_same(fit, ref);
                check_fit(data, fit);
            }
        }
    }
}

TEST_CASE(kmeans_stress_k_nho_hon_so_luong) {
    testing::use_schedule();
    // 6 nhom sinh du lieu, nhung chi phan thanh K = 2 cum theo huong dan.
    // N = 4099 khong chia het cho 2, 3, 4, 8; K < p khi p = 3, 4, 8.
    const auto data = lab::make_data(4099, 3, 6, 901);
    const auto start = lab::initialize(data, 2, lab::Init::plus_plus, 19);
    const auto ref = lab::kmeans(data, start, lab::Mode::serial, 1, 125, 1e-5, true);
    require(ref.converged, "du lieu stress phai hoi tu");
    check_fit(data, ref);
    int fits = 0;
    for (int p : {2, 3, 4, 8}) {
        for (auto mode : {lab::Mode::local, lab::Mode::atomic, lab::Mode::reduction}) {
            for (int repeat = 0; repeat < 3; ++repeat) {
                const auto fit = lab::kmeans(data, start, mode, p, 125, 1e-5, true);
                require(fit.threads == p && fit.final_empty == ref.final_empty,
                        "sai so luong hoac cum rong");
                check_same(fit, ref);
                check_fit(data, fit);
                ++fits;
            }
        }
    }
    require(fits == 36, "phai chay du 36 lan");
}
