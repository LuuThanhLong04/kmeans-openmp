// Kiem thu chon tam ban dau.
#include "parallel_lab.hpp"
#include "test_util.hpp"

#include <algorithm>
#include <limits>
#include <set>

using testing::rejects;
using testing::require;

namespace {
// Kiem tra moi tam la mot diem co trong du lieu.
bool centers_are_points(const lab::Data& data, const std::vector<double>& centers) {
    for (std::size_t c = 0; c < centers.size() / data.d; ++c) {
        bool found = false;
        for (std::size_t i = 0; i < data.n && !found; ++i) {
            found = std::equal(data.point(i), data.point(i) + data.d, centers.begin() + c * data.d);
        }
        if (!found)
            return false;
    }
    return true;
}

// Ghep moi tam voi mot hang chua dung: chap nhan toa do trung, khong vuot so ban sao.
void require_without_replacement(const lab::Data& data, const std::vector<double>& centers,
                                 std::size_t k) {
    require(centers.size() == k * data.d, "phai co k * d toa do");
    std::vector<bool> used(data.n, false);
    for (std::size_t c = 0; c < k; ++c) {
        std::size_t i = 0;
        for (; i < data.n; ++i) {
            if (!used[i] && std::equal(data.point(i), data.point(i) + data.d,
                                      centers.begin() + c * data.d)) {
                used[i] = true;
                break;
            }
        }
        require(i < data.n, "tam phai ung voi mot hang du lieu chua dung");
    }
}

void require_invalid(const lab::Data& data, std::size_t k, lab::Init method) {
    try {
        lab::initialize(data, k, method, 1);
    } catch (const std::invalid_argument&) {
        return;
    }
    require(false, "dau vao sai phai nem invalid_argument");
}
}  // namespace

TEST_CASE(khoi_tao_random_tai_lap_va_khac_nhau) {
    const auto data = lab::make_data(500, 3, 4, 2026);
    const auto a = lab::initialize(data, 8, lab::Init::random, 42);
    const auto b = lab::initialize(data, 8, lab::Init::random, 42);
    const auto c = lab::initialize(data, 8, lab::Init::random, 43);
    require(a.size() == 8 * 3, "phai co k * d toa do");
    require(a == b, "cung seed phai cho cung tam");
    require(a != c, "khac seed phai cho tam khac");
    require(centers_are_points(data, a), "tam Random phai la diem du lieu");
    std::set<std::vector<double>> distinct;
    for (std::size_t c = 0; c < 8; ++c)
        distinct.insert(std::vector<double>(a.begin() + c * 3, a.begin() + (c + 1) * 3));
    require(distinct.size() == 8, "Random khong duoc chon trung diem");
    const lab::Data rows{6, 2, {0, 1, 0, 1, 2, 3, 4, 5, 4, 5, 6, 7}};
    for (std::uint64_t seed = 0; seed < 32; ++seed)
        for (std::size_t k = 1; k <= rows.n; ++k)
            require_without_replacement(rows, lab::initialize(rows, k, lab::Init::random, seed), k);
}

TEST_CASE(khoi_tao_kmeanspp_tai_lap) {
    const auto data = lab::make_data(500, 3, 4, 2026);
    const auto a = lab::initialize(data, 8, lab::Init::plus_plus, 42);
    const auto b = lab::initialize(data, 8, lab::Init::plus_plus, 42);
    require(a.size() == 8 * 3 && a == b, "K-means++ phai tai lap theo seed");
    require(centers_are_points(data, a), "tam K-means++ phai la diem du lieu");
    require_without_replacement(data, a, 8);

    // Khi tam dau = 0, D^2 cua 1 va 3 la 1 va 9: xac suat chon 3 phai gan 0.9.
    // Nhieu seed co dinh giup phat hien chon deu hoac dung D thay cho D^2.
    for (double scale : {1.0, 1e-200, 1e200}) {
        const lab::Data weighted{3, 1, {0, scale, 3 * scale}};
        int first_zero = 0, second_three = 0;
        for (std::uint64_t seed = 0; seed < 4096; ++seed) {
            const auto centers = lab::initialize(weighted, 2, lab::Init::plus_plus, seed);
            if (centers[0] == 0) {
                ++first_zero;
                second_three += centers[1] == 3 * scale;
            }
        }
        require(first_zero > 1100 && first_zero < 1650, "tam dau phai chon deu");
        const double ratio = static_cast<double>(second_three) / first_zero;
        require(ratio > 0.85 && ratio < 0.95, "tam tiep phai chon theo D^2 o moi thang do");
    }
}

TEST_CASE(kmeanspp_chon_moi_nhom_mot_tam) {
    // 3 nhom rat xa nhau (quanh 0, 100, 200). Theo D^2, gan nhu chac chan moi nhom co 1 tam.
    lab::Data data;
    data.n = 15;
    data.d = 1;
    for (double base : {0.0, 100.0, 200.0})
        for (double jitter : {-0.2, -0.1, 0.0, 0.1, 0.2})
            data.values.push_back(base + jitter);
    for (std::uint64_t seed : {1, 2, 3, 42}) {
        auto centers = lab::initialize(data, 3, lab::Init::plus_plus, seed);
        std::sort(centers.begin(), centers.end());
        require(centers[0] < 50 && centers[1] > 50 && centers[1] < 150 && centers[2] > 150,
                "K-means++ phai chon moi nhom mot tam");
    }
}

TEST_CASE(kmeanspp_diem_trung_va_tham_so_sai) {
    lab::Data same;
    same.n = 4;
    same.d = 1;
    same.values = {7, 7, 7, 7};
    // Moi khoang cach = 0: van phai tra ve du k tam (dung nhanh du phong).
    require(lab::initialize(same, 4, lab::Init::plus_plus, 1) == std::vector<double>(4, 7),
            "diem trung: phai tra ve du 4 tam");
    rejects([&] { lab::initialize(same, 0, lab::Init::random, 1); }, "k = 0");
    rejects([&] { lab::initialize(same, 5, lab::Init::plus_plus, 1); }, "k > n");

    const lab::Data mixed{6, 2, {0, 0, 0, 0, 10, 10, 10, 10, 20, 20, 20, 20}};
    for (auto method : {lab::Init::random, lab::Init::plus_plus}) {
        require(lab::initialize({1, 2, {3, -4}}, 1, method, 0) ==
                    std::vector<double>({3, -4}), "n = k = 1");
        require(lab::initialize(same, 4, method, 1) == std::vector<double>(4, 7),
                "tat ca diem trung: van du k tam");
        for (std::uint64_t seed = 0; seed < 32; ++seed) {
            for (std::size_t k = 1; k <= mixed.n; ++k) {
                const auto centers = lab::initialize(mixed, k, method, seed);
                require_without_replacement(mixed, centers, k);
                require(centers == lab::initialize(mixed, k, method, seed),
                        "du lieu trung van phai tai lap");
                if (method == lab::Init::plus_plus && k >= 3) {
                    std::set<double> groups{centers[0], centers[2], centers[4]};
                    require(groups.size() == 3, "phai cap nhat D^2 sau moi tam");
                }
            }
        }
        require_invalid(same, 0, method);
        require_invalid(same, 5, method);
        require_invalid({}, 1, method);
        require_invalid({1, 0, {}}, 1, method);
        require_invalid({2, 2, {1, 2, 3}}, 1, method);
        require_invalid({1, 1, {1, 2}}, 1, method);
        require_invalid({std::numeric_limits<std::size_t>::max(), 2, {}}, 1, method);
        require_invalid({1, 1, {std::numeric_limits<double>::infinity()}}, 1, method);
        require_invalid({1, 1, {std::numeric_limits<double>::quiet_NaN()}}, 1, method);
    }
    require_invalid(same, 1, static_cast<lab::Init>(99));

    // GCC UCRT64 co long double rong hon double: tranh tran/underflow khi tinh D^2.
    for (double magnitude : {1e-200, 1e200}) {
        const lab::Data wide{3, 1, {-magnitude, 0, magnitude}};
        require_without_replacement(wide, lab::initialize(wide, 3, lab::Init::plus_plus, 42), 3);
    }
}
