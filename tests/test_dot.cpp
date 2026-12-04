// Kiem thu A1: tich vo huong.
#include "parallel_lab.hpp"
#include "test_util.hpp"

#include <random>

using testing::close;
using testing::rejects;
using testing::require;

TEST_CASE(a1_vi_du_tinh_tay) {
    // 1*4 + 2*(-5) + (-3)*6 + 4*(-2) + 5*1 = 4 - 10 - 18 - 8 + 5 = -27
    const std::vector<double> x{1, 2, -3, 4, 5};
    const std::vector<double> y{4, -5, 6, -2, 1};
    require(lab::dot(x, y, false, 1).value == -27, "ban tuan tu sai");
    for (int p : {1, 2, 4})
        require(lab::dot(x, y, true, p).value == -27, "ban OpenMP sai voi 5 phan tu");
}

TEST_CASE(a1_truong_hop_bien) {
    for (int p : {1, 2, 4}) {
        require(lab::dot({}, {}, true, p).value == 0, "vecto rong phai cho 0");
        require(lab::dot({-8}, {2}, true, p).value == -16, "vecto 1 phan tu");
    }
    rejects([] { lab::dot({1, 2}, {1}, true, 2); }, "do dai khac nhau");
    rejects([] { lab::dot({1}, {1}, true, 0); }, "so luong = 0");
}

TEST_CASE(a1_so_thuc_so_voi_long_double) {
    // So thuc cong theo thu tu khac nhau co the lech o vai bit cuoi,
    // nen so voi tong chinh xac hon (long double) theo sai so tuong doi.
    const std::size_t n = 100003;  // so le, khong chia het cho so luong
    std::vector<double> x(n), y(n);
    std::mt19937_64 rng(11);
    std::uniform_real_distribution<double> draw(-1.0, 1.0);
    long double exact = 0;
    for (std::size_t i = 0; i < n; ++i) {
        x[i] = draw(rng);
        y[i] = draw(rng);
        exact += static_cast<long double>(x[i]) * y[i];
    }
    require(close(lab::dot(x, y, false, 1).value, static_cast<double>(exact), 1e-9, 1e-9),
            "ban tuan tu lech qua sai so");
    for (int p : {1, 2, 3, 4}) {
        const auto result = lab::dot(x, y, true, p);
        require(close(result.value, static_cast<double>(exact), 1e-9, 1e-9), "ban OpenMP lech qua sai so");
        require(result.threads == p, "so luong thuc te khac so luong yeu cau");
    }
}
