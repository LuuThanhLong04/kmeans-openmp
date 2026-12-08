// A2: thuat toan Lloyd K-means voi 5 che do cong don:
//   serial    : tuan tu, lam chuan so sanh
//   local     : moi luong cong vao vung nho rieng, sau rao gop theo cum
//   atomic    : moi phep cong vao mang chung duoc bao ve bang omp atomic
//   reduction : OpenMP tu tao ban sao rieng cua mang (reduction tren doan mang)
//   critical  : ca doan cap nhat cum cua mot diem nam trong omp critical
// Buoc gan dung schedule(runtime): lich chia lay tu omp_set_schedule / OMP_SCHEDULE
// (lenh a2 dat mac dinh static; xem --schedule, --chunk trong cli_kmeans.cpp).
#include "parallel_lab.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <limits>
#include <omp.h>
#include <stdexcept>

namespace lab {
namespace {

using Clock = std::chrono::steady_clock;

double ms_since(Clock::time_point start) {
    return std::chrono::duration<double, std::milli>(Clock::now() - start).count();
}

struct Nearest {
    std::size_t cluster;
    double distance;  // binh phuong khoang cach
};

// Tim tam gan nhat theo binh phuong khoang cach Euclid (khong can khai can).
// Khi hoa, giu tam co chi so nho hon (vi chi thay khi nho hon HAN).
Nearest nearest(const double* row, const double* centers, std::size_t k, std::size_t d) {
    Nearest best{0, std::numeric_limits<double>::infinity()};
    for (std::size_t c = 0; c < k; ++c) {
        const double* center = centers + c * d;
        double squared = 0.0;
        for (std::size_t j = 0; j < d; ++j) {
            const double diff = row[j] - center[j];
            squared += diff * diff;
        }
        if (squared < best.distance)
            best = {c, squared};
    }
    return best;
}

void add_point(const double* row, std::size_t d, double* sum) {
    for (std::size_t j = 0; j < d; ++j)
        sum[j] += row[j];
}

// Dat tam = tong toa do / so diem. Tra ve binh phuong do dich chuyen.
// Cum rong (count = 0) giu nguyen tam cu de tranh chia cho 0.
double update_center(double* center, const double* sum, std::size_t count, std::size_t d) {
    if (count == 0)
        return 0.0;
    double moved = 0.0;
    for (std::size_t j = 0; j < d; ++j) {
        const double next = sum[j] / static_cast<double>(count);
        const double diff = next - center[j];
        moved += diff * diff;
        center[j] = next;
    }
    return moved;
}

}  // namespace

Fit kmeans(const Data& data, std::vector<double> centers, Mode mode, int threads,
           std::size_t max_iterations, double tolerance, bool trace) {
    const std::size_t n = data.n;
    const std::size_t d = data.d;
    if (n == 0 || d == 0 || data.values.size() != n * d)
        throw std::invalid_argument("kmeans: du lieu khong hop le");
    if (centers.empty() || centers.size() % d != 0 || centers.size() / d > n)
        throw std::invalid_argument("kmeans: so tam khong hop le");
    if (threads < 1 || max_iterations == 0 || !std::isfinite(tolerance) || tolerance < 0.0)
        throw std::invalid_argument("kmeans: tham so khong hop le");

    const std::size_t k = centers.size() / d;
    const std::size_t slots = k * d;
    const auto n_loop = static_cast<std::ptrdiff_t>(n);  // OpenMP for dung bien dem co dau
    const auto k_loop = static_cast<std::ptrdiff_t>(k);

    Fit fit;
    fit.centers = std::move(centers);
    fit.labels.assign(n, 0);
    double* C = fit.centers.data();  // con tro toi bo tam (khong doi kich thuoc nua)

    std::vector<double> sums(slots);         // tong toa do theo cum (serial, atomic, reduction, critical)
    std::vector<std::size_t> counts(k);      // so diem theo cum
    double* S = sums.data();
    std::size_t* N = counts.data();

    // Che do local: moi luong mot khoi [tong k*d] va [dem k].
    // Them 8 phan tu dem (64 byte = 1 cache line) giua cac khoi de tranh chia se gia (false sharing).
    const std::size_t pad = 8;
    const std::size_t sum_stride = slots + pad;
    const std::size_t count_stride = k + pad;
    const std::size_t team_max = static_cast<std::size_t>(threads);
    std::vector<double> local_sums(mode == Mode::local ? sum_stride * team_max : 0);
    std::vector<std::size_t> local_counts(mode == Mode::local ? count_stride * team_max : 0);

    const double tolerance_squared = tolerance * tolerance;

    while (fit.iterations < max_iterations) {
        double sse = 0.0;    // SSE cua phep gan theo bo tam cu
        double shift = 0.0;  // binh phuong do dich lon nhat

        if (mode == Mode::serial) {
            auto t = Clock::now();
            std::fill(sums.begin(), sums.end(), 0.0);
            std::fill(counts.begin(), counts.end(), 0);
            for (std::ptrdiff_t i = 0; i < n_loop; ++i) {
                const double* row = data.point(i);
                const Nearest m = nearest(row, C, k, d);
                ++N[m.cluster];
                add_point(row, d, S + m.cluster * d);
                sse += m.distance;
            }
            fit.assign_ms += ms_since(t);
            t = Clock::now();
            for (std::size_t c = 0; c < k; ++c)
                shift = std::max(shift, update_center(C + c * d, S + c * d, N[c], d));
            fit.update_ms += ms_since(t);

        } else if (mode == Mode::local) {
            const auto t = Clock::now();
            double assign_done = 0.0;
            #pragma omp parallel num_threads(threads) reduction(+:sse) reduction(max:shift)
            {
                const int me = omp_get_thread_num();
                const int team = omp_get_num_threads();
                double* my_sums = local_sums.data() + me * sum_stride;
                std::size_t* my_counts = local_counts.data() + me * count_stride;
                std::fill_n(my_sums, slots, 0.0);
                std::fill_n(my_counts, k, 0);

                // Buoc gan: chia diem cho cac luong; moi luong chi ghi vao vung cua minh.
                #pragma omp for schedule(runtime)
                for (std::ptrdiff_t i = 0; i < n_loop; ++i) {
                    const double* row = data.point(i);
                    const Nearest m = nearest(row, C, k, d);
                    ++my_counts[m.cluster];
                    add_point(row, d, my_sums + m.cluster * d);
                    sse += m.distance;
                }
                // RAO NGAM cuoi omp for: moi luong da gan xong va khong con doc tam cu.

                #pragma omp master
                {
                    assign_done = ms_since(t);
                    fit.threads = team;
                }

                // Buoc cap nhat: chia cum cho cac luong; cum c chi do 1 luong gop va ghi.
                #pragma omp for schedule(static)
                for (std::ptrdiff_t c = 0; c < k_loop; ++c) {
                    double* total = S + c * d;
                    std::fill_n(total, d, 0.0);
                    std::size_t count = 0;
                    for (int t2 = 0; t2 < team; ++t2) {
                        count += local_counts[t2 * count_stride + c];
                        add_point(local_sums.data() + t2 * sum_stride + c * d, d, total);
                    }
                    N[c] = count;
                    shift = std::max(shift, update_center(C + c * d, total, count, d));
                }
                // RAO NGAM: moi tam moi da ghi xong truoc khi ket thuc vung song song.
            }
            fit.assign_ms += assign_done;
            fit.update_ms += ms_since(t) - assign_done;

        } else if (mode == Mode::atomic) {
            const auto t = Clock::now();
            double assign_done = 0.0;
            std::fill(sums.begin(), sums.end(), 0.0);
            std::fill(counts.begin(), counts.end(), 0);
            #pragma omp parallel num_threads(threads) reduction(+:sse) reduction(max:shift)
            {
                #pragma omp for schedule(runtime)
                for (std::ptrdiff_t i = 0; i < n_loop; ++i) {
                    const double* row = data.point(i);
                    const Nearest m = nearest(row, C, k, d);
                    const std::size_t c = m.cluster;
                    #pragma omp atomic update
                    N[c] += 1;
                    for (std::size_t j = 0; j < d; ++j) {
                        #pragma omp atomic update
                        S[c * d + j] += row[j];
                    }
                    sse += m.distance;
                }
                // RAO NGAM: atomic chi bao ve tung phep cong; rao moi bao dam
                // MOI phep cong da xong truoc khi doc tong de tinh tam.

                #pragma omp master
                {
                    assign_done = ms_since(t);
                    fit.threads = omp_get_num_threads();
                }

                #pragma omp for schedule(static)
                for (std::ptrdiff_t c = 0; c < k_loop; ++c)
                    shift = std::max(shift, update_center(C + c * d, S + c * d, N[c], d));
            }
            fit.assign_ms += assign_done;
            fit.update_ms += ms_since(t) - assign_done;

        } else if (mode == Mode::critical) {
            const auto t = Clock::now();
            double assign_done = 0.0;
            std::fill(sums.begin(), sums.end(), 0.0);
            std::fill(counts.begin(), counts.end(), 0);
            #pragma omp parallel num_threads(threads) reduction(+:sse) reduction(max:shift)
            {
                #pragma omp for schedule(runtime)
                for (std::ptrdiff_t i = 0; i < n_loop; ++i) {
                    const double* row = data.point(i);
                    const Nearest m = nearest(row, C, k, d);
                    // Moi luc chi MOT luong duoc vao doan nay (khoa chung cho moi cum):
                    // an toan nhung cac luong phai xep hang cho nhau.
                    #pragma omp critical(kmeans_cap_nhat)
                    {
                        ++N[m.cluster];
                        add_point(row, d, S + m.cluster * d);
                    }
                    sse += m.distance;
                }
                // RAO NGAM: moi diem da duoc cong xong truoc khi tinh tam.

                #pragma omp master
                {
                    assign_done = ms_since(t);
                    fit.threads = omp_get_num_threads();
                }

                #pragma omp for schedule(static)
                for (std::ptrdiff_t c = 0; c < k_loop; ++c)
                    shift = std::max(shift, update_center(C + c * d, S + c * d, N[c], d));
            }
            fit.assign_ms += assign_done;
            fit.update_ms += ms_since(t) - assign_done;

        } else {  // Mode::reduction
            auto t = Clock::now();
            std::fill(sums.begin(), sums.end(), 0.0);
            std::fill(counts.begin(), counts.end(), 0);
            // OpenMP 4.5: reduction tren doan mang S[0..slots) va N[0..k).
            // Moi luong nhan ban sao rieng (khoi tao 0); cuoi vung, OpenMP cong cac ban sao vao mang goc.
            #pragma omp parallel num_threads(threads) reduction(+:S[:slots], N[:k], sse)
            {
                #pragma omp master
                fit.threads = omp_get_num_threads();

                #pragma omp for schedule(runtime)
                for (std::ptrdiff_t i = 0; i < n_loop; ++i) {
                    const double* row = data.point(i);
                    const Nearest m = nearest(row, C, k, d);
                    ++N[m.cluster];
                    add_point(row, d, S + m.cluster * d);
                    sse += m.distance;
                }
            }
            fit.assign_ms += ms_since(t);
            // Cap nhat chi co k*d phep tinh (rat nho) nen lam tuan tu.
            t = Clock::now();
            for (std::size_t c = 0; c < k; ++c)
                shift = std::max(shift, update_center(C + c * d, S + c * d, N[c], d));
            fit.update_ms += ms_since(t);
        }

        if (trace)
            fit.trace.push_back({sse, std::sqrt(shift)});
        ++fit.iterations;
        // Xet nguong truoc: dat nguong o dung vong cuoi van tinh la hoi tu.
        if (shift <= tolerance_squared) {
            fit.converged = true;
            break;
        }
    }

    // Gan lai nhan theo bo tam CUOI de nhan va SSE tra ve khop voi tam tra ve.
    double final_sse = 0.0;
    std::size_t* L = fit.labels.data();
    if (mode == Mode::serial) {
        for (std::ptrdiff_t i = 0; i < n_loop; ++i) {
            const Nearest m = nearest(data.point(i), C, k, d);
            L[i] = m.cluster;
            final_sse += m.distance;
        }
    } else {
        #pragma omp parallel for num_threads(threads) schedule(static) reduction(+:final_sse)
        for (std::ptrdiff_t i = 0; i < n_loop; ++i) {
            const Nearest m = nearest(data.point(i), C, k, d);
            L[i] = m.cluster;
            final_sse += m.distance;
        }
    }
    fit.sse = final_sse;

    std::fill(counts.begin(), counts.end(), 0);
    for (std::size_t i = 0; i < n; ++i)
        ++counts[L[i]];
    fit.final_empty = static_cast<std::size_t>(std::count(counts.begin(), counts.end(), 0));
    return fit;
}

}  // namespace lab
