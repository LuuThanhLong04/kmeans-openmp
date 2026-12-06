#pragma once
// Kiem tra doc lap ket qua K-means (dung chung cho cac tep test K-means).

#include "parallel_lab.hpp"
#include "test_util.hpp"

#include <limits>
#include <omp.h>

namespace testing {

// Dat lich chia cho cac vong lap schedule(runtime) trong kmeans.
// Mac dinh cua libgomp khi chua dat OMP_SCHEDULE la dynamic,1, nen test dat ro rang.
inline void use_schedule(omp_sched_t kind = omp_sched_static, int chunk = 0) {
    omp_set_schedule(kind, chunk);
}

// 1) Moi nhan phai la tam gan nhat (tinh lai bang long double).
// 2) SSE tra ve phai bang SSE tinh lai.
// 3) Neu co trace: SSE khong tang qua cac vong.
inline void check_fit(const lab::Data& data, const lab::Fit& fit) {
    const std::size_t k = fit.centers.size() / data.d;
    long double total = 0;
    for (std::size_t i = 0; i < data.n; ++i) {
        long double best = std::numeric_limits<long double>::infinity();
        long double assigned = -1;
        for (std::size_t c = 0; c < k; ++c) {
            long double sum = 0;
            for (std::size_t j = 0; j < data.d; ++j) {
                const long double diff = static_cast<long double>(data.point(i)[j]) - fit.centers[c * data.d + j];
                sum += diff * diff;
            }
            if (c == fit.labels[i])
                assigned = sum;
            best = std::min(best, sum);
        }
        require(assigned >= 0 && close(static_cast<double>(assigned), static_cast<double>(best)),
                "nhan khong phai tam gan nhat");
        total += best;
    }
    require(close(static_cast<double>(total), fit.sse), "SSE khac voi tinh lai doc lap");
    if (!fit.trace.empty()) {
        require(fit.trace.size() == fit.iterations, "trace thieu vong");
        for (std::size_t t = 0; t < fit.trace.size(); ++t) {
            const double now = fit.trace[t].sse_before_update;
            const double next = t + 1 < fit.trace.size() ? fit.trace[t + 1].sse_before_update : fit.sse;
            require(next <= now || close(next, now), "SSE tang sau mot vong Lloyd");
        }
    }
}

// So sanh ket qua song song voi ket qua tuan tu.
inline void check_same(const lab::Fit& fit, const lab::Fit& ref) {
    require(fit.converged == ref.converged && fit.iterations == ref.iterations, "khac trang thai dung");
    require(fit.labels == ref.labels, "khac nhan");
    require(close(fit.sse, ref.sse), "khac SSE");
    for (std::size_t j = 0; j < fit.centers.size(); ++j)
        require(close(fit.centers[j], ref.centers[j]), "khac tam");
}

}  // namespace testing
