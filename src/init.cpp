// Chon k tam ban dau cho K-means: Random hoac K-means++.
#include "parallel_lab.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <numeric>
#include <random>
#include <stdexcept>

namespace lab {
namespace {
long double squared_distance(const double* a, const double* b, std::size_t d) {
    long double sum = 0.0L;
    for (std::size_t j = 0; j < d; ++j) {
        const long double diff = static_cast<long double>(a[j]) - b[j];
        sum += diff * diff;
    }
    if (!std::isfinite(sum))
        throw std::runtime_error("initialize: binh phuong khoang cach vuot mien so");
    return sum;
}
}  // namespace

std::vector<double> initialize(const Data& data, std::size_t k, Init method, std::uint64_t seed) {
    if (data.d == 0 || data.n == 0 ||
        data.n > std::numeric_limits<std::size_t>::max() / data.d ||
        data.values.size() != data.n * data.d)
        throw std::invalid_argument("initialize: du lieu khong hop le");
    if (k == 0 || k > data.n)
        throw std::invalid_argument("initialize: k phai tu 1 den n");
    if (method != Init::random && method != Init::plus_plus)
        throw std::invalid_argument("initialize: phuong phap khong hop le");
    for (double value : data.values)
        if (!std::isfinite(value))
            throw std::invalid_argument("initialize: toa do phai huu han");

    std::mt19937_64 rng(seed);
    std::vector<double> centers;
    centers.reserve(k * data.d);
    auto append = [&](std::size_t i) {
        const double* row = data.point(i);
        centers.insert(centers.end(), row, row + data.d);
    };

    if (method == Init::random) {
        // Hoan vi tung phan (Fisher-Yates): lay k chi so khac nhau, moi chi so dong kha nang.
        std::vector<std::size_t> index(data.n);
        std::iota(index.begin(), index.end(), 0);
        for (std::size_t c = 0; c < k; ++c) {
            const std::size_t j = std::uniform_int_distribution<std::size_t>(c, data.n - 1)(rng);
            std::swap(index[c], index[j]);
            append(index[c]);
        }
        return centers;
    }

    // K-means++: tam dau chon deu; moi tam tiep theo chon diem i voi xac suat
    // ti le voi D(i)^2 = binh phuong khoang cach tu i toi tam gan nhat da chon.
    std::vector<long double> nearest(data.n, std::numeric_limits<long double>::infinity());
    std::vector<char> chosen(data.n, 0);
    std::size_t pick = std::uniform_int_distribution<std::size_t>(0, data.n - 1)(rng);
    for (std::size_t c = 0; c < k; ++c) {
        append(pick);
        chosen[pick] = 1;
        if (c + 1 == k)
            break;

        // Cap nhat D(i)^2 theo tam vua chon. Diem da chon co trong so 0.
        std::size_t fallback = data.n;  // diem chua chon xa nhat, dung khi tong = 0
        for (std::size_t i = 0; i < data.n; ++i) {
            nearest[i] = chosen[i] ? 0.0L :
                std::min(nearest[i], squared_distance(data.point(i), data.point(pick), data.d));
            if (!chosen[i] && (fallback == data.n || nearest[i] > nearest[fallback]))
                fallback = i;
        }

        // Chia cung mot he so de tranh tran tong, khong doi ti le xac suat D^2.
        const long double scale = nearest[fallback];
        pick = fallback;
        if (scale > 0.0L) {
            long double total = 0.0L;
            for (long double weight : nearest)
                total += weight / scale;
            // Quay "banh xe": rut trong [0, total), tim tong dau tien vuot target.
            const long double target = std::uniform_real_distribution<long double>(0.0L, total)(rng);
            long double running = 0.0L;
            for (std::size_t i = 0; i < data.n; ++i) {
                running += nearest[i] / scale;
                if (!chosen[i] && running > target && nearest[i] > 0.0L) {
                    pick = i;
                    break;
                }
            }
        }
    }
    return centers;
}

}  // namespace lab
