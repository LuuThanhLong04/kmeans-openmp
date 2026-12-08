// Kiem thu K-means: ban atomic, reduction, critical; lich chia static/dynamic/guided;
// va kiem thu chiu tai (stress) ca 4 ban song song.
#include "kmeans_check.hpp"

using testing::check_fit;
using testing::check_same;
using testing::require;

TEST_CASE(kmeans_atomic_reduction_critical_vi_du_4_diem) {
    testing::use_schedule();
    const auto data = lab::load_csv(testing::sample_csv_path());
    for (auto mode : {lab::Mode::atomic, lab::Mode::reduction, lab::Mode::critical}) {
        for (int p : {1, 2, 4}) {
            const auto fit = lab::kmeans(data, {0, 0, 10, 10}, mode, p, 20, 0.0, true);
            require(fit.converged && fit.iterations == 2, "phai hoi tu sau 2 vong");
            require(fit.centers == std::vector<double>{0, 1, 10, 11}, "sai tam");
            require(fit.labels == std::vector<std::size_t>{0, 0, 1, 1}, "sai nhan");
            require(fit.sse == 4 && fit.threads == p, "sai SSE hoac so luong");
            check_fit(data, fit);
        }
    }
}

TEST_CASE(kmeans_atomic_reduction_critical_giong_tuan_tu) {
    testing::use_schedule();
    const auto data = lab::make_data(701, 5, 4, 127);
    for (auto init : {lab::Init::random, lab::Init::plus_plus}) {
        const auto start = lab::initialize(data, 4, init, 42);
        const auto ref = lab::kmeans(data, start, lab::Mode::serial, 1, 100, 0.001, true);
        for (auto mode : {lab::Mode::atomic, lab::Mode::reduction, lab::Mode::critical}) {
            for (int p : {1, 2, 3, 4}) {
                const auto fit = lab::kmeans(data, start, mode, p, 100, 0.001, true);
                check_same(fit, ref);
                check_fit(data, fit);
            }
        }
    }
}

TEST_CASE(kmeans_lich_chia_static_dynamic_guided) {
    // Lich chia chi doi CACH giao diem cho luong; ket qua phai giong ban tuan tu.
    const auto data = lab::make_data(2003, 4, 5, 77);
    const auto start = lab::initialize(data, 5, lab::Init::plus_plus, 3);
    const auto ref = lab::kmeans(data, start, lab::Mode::serial, 1, 100, 0.001, true);
    const omp_sched_t kinds[] = {omp_sched_static, omp_sched_dynamic, omp_sched_guided};
    for (omp_sched_t kind : kinds) {
        for (int chunk : {0, 1, 64}) {
            testing::use_schedule(kind, chunk);
            for (auto mode : {lab::Mode::local, lab::Mode::atomic, lab::Mode::reduction, lab::Mode::critical}) {
                const auto fit = lab::kmeans(data, start, mode, 4, 100, 0.001, true);
                check_same(fit, ref);
                check_fit(data, fit);
            }
        }
    }
    testing::use_schedule();  // tra lai static cho cac test sau
}

TEST_CASE(kmeans_stress_k_nho_hon_so_luong) {
    // N = 4099 (so nguyen to, khong chia het cho so luong), K = 2 < so luong 3, 4, 8.
    testing::use_schedule();
    const auto data = lab::make_data(4099, 3, 6, 901);
    const auto start = lab::initialize(data, 2, lab::Init::plus_plus, 19);
    const auto ref = lab::kmeans(data, start, lab::Mode::serial, 1, 125, 1e-5, true);
    require(ref.converged, "du lieu stress phai hoi tu");
    int fits = 0;
    for (int p : {2, 3, 4, 8}) {
        for (auto mode : {lab::Mode::local, lab::Mode::atomic, lab::Mode::reduction, lab::Mode::critical}) {
            for (int repeat = 0; repeat < 3; ++repeat) {
                const auto fit = lab::kmeans(data, start, mode, p, 125, 1e-5, true);
                require(fit.threads == p, "sai so luong thuc te");
                check_same(fit, ref);
                check_fit(data, fit);
                ++fits;
            }
        }
    }
    require(fits == 48, "phai chay du 48 lan");
}
