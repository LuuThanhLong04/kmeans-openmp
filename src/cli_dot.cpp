// Lenh a1: sinh hai vecto, do thoi gian tich vo huong.
#include "cli.hpp"
#include "parallel_lab.hpp"

#include <random>

namespace cli {

void run_dot(Args args) {
    const std::string mode = take_text(args, "--mode", "serial");
    const auto n = take_uint(args, "--n", 1000000);
    const int threads = take_threads(args);
    const auto seed = take_uint(args, "--data-seed", 2026);
    const auto reps = take_uint(args, "--reps", 10);
    finish(args);
    if (mode != "serial" && mode != "omp")
        throw std::invalid_argument("a1: --mode phai la serial hoac omp");
    if (n == 0 || reps == 0)
        throw std::invalid_argument("a1: --n va --reps phai lon hon 0");
    const bool parallel = mode == "omp";

    Row row;

    // 1. Chuan bi du lieu: hai vecto U(-1, 1), tuan tu, co seed de tai lap.
    const auto start = Clock::now();
    std::vector<double> x(n), y(n);
    std::mt19937_64 rng(seed);
    std::uniform_real_distribution<double> draw(-1.0, 1.0);
    for (std::size_t i = 0; i < n; ++i) {
        x[i] = draw(rng);
        y[i] = draw(rng);
    }
    row.prepare_ms = ms(start, Clock::now());

    // 2. Ban OpenMP: tao san nhom luong, ghi rieng chi phi nay.
    if (parallel)
        row.runtime_ms = warm_up(threads);

    // 3. Lap phep tinh `reps` lan trong cung tien trinh, lay median.
    std::vector<double> times;
    lab::DotResult result;
    for (std::uint64_t r = 0; r < reps; ++r) {
        const auto t = Clock::now();
        result = lab::dot(x, y, parallel, threads);
        times.push_back(ms(t, Clock::now()));
    }

    row.threads = result.threads;
    row.compute_ms = median(times);
    row.total_ms = row.prepare_ms + row.runtime_ms + row.compute_ms;
    row.score = result.value;
    print_row(row);
}

}  // namespace cli
