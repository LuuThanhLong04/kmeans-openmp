// Lenh a2: du lieu, khoi tao tam, K-means va thoi gian tung pham vi.
#include "cli.hpp"
#include "parallel_lab.hpp"

#include <cmath>
#include <fstream>
#include <limits>

namespace cli {

void run_kmeans(Args args) {
    // Khong nham gia tri rong do nguoi dung truyen voi tham so bi bo qua.
    for (const auto& arg : args)
        if (arg.second.empty())
            throw std::invalid_argument(arg.first + " khong duoc rong");
    const std::string mode_text = take_text(args, "--mode", "serial");
    const std::string init_text = take_text(args, "--init", "kpp");
    const auto n = take_uint(args, "--n", 100000);
    const auto d = take_uint(args, "--d", 12);
    const auto k = take_uint(args, "--k", 8);
    const auto groups = take_uint(args, "--groups", 8);
    const auto data_seed = take_uint(args, "--data-seed", 2026);
    const auto seed = take_uint(args, "--seed", 42);
    const auto max_iters = take_uint(args, "--max-iters", 80);
    const double tol = take_double(args, "--tol", 0.001);
    const int threads = take_threads(args);
    const std::string csv = take_text(args, "--csv", "");
    const std::string labels_out = take_text(args, "--labels-out", "");
    const std::string trace_out = take_text(args, "--trace-out", "");
    finish(args);

    lab::Mode mode;
    if (mode_text == "serial") mode = lab::Mode::serial;
    else if (mode_text == "local") mode = lab::Mode::local;
    else if (mode_text == "atomic") mode = lab::Mode::atomic;
    else if (mode_text == "reduction") mode = lab::Mode::reduction;
    else throw std::invalid_argument("a2: --mode phai la serial, local, atomic hoac reduction");
    if (init_text != "kpp" && init_text != "random")
        throw std::invalid_argument("a2: --init phai la kpp hoac random");
    const lab::Init init = init_text == "kpp" ? lab::Init::plus_plus : lab::Init::random;
    if (n == 0 || d == 0 || k == 0 || groups == 0 || max_iters == 0)
        throw std::invalid_argument("a2: --n, --d, --k, --groups, --max-iters phai lon hon 0");
    if (!std::isfinite(tol) || tol < 0.0)
        throw std::invalid_argument("a2: --tol phai huu han va khong am");
    const auto size_limit = std::numeric_limits<std::size_t>::max();
    const auto loop_limit = static_cast<std::uint64_t>(std::numeric_limits<std::ptrdiff_t>::max());
    if (n > loop_limit || d > size_limit || k > size_limit ||
        groups > size_limit || max_iters > size_limit)
        throw std::invalid_argument("a2: kich thuoc vuot mien bieu dien");
    if (csv.empty() && (k > n || groups > n || n > size_limit / d))
        throw std::invalid_argument("a2: can k <= n, groups <= n va n*d khong tran");

    // Local giu schedule(runtime) trong thu vien, CLI Ngay 6 chon static
    // de so sanh cung lich voi atomic/reduction, khong them tuy chon lich chia.
    omp_set_schedule(omp_sched_static, 0);
    Row row;
    const auto start = Clock::now();
    const lab::Data data = csv.empty() ? lab::make_data(n, d, groups, data_seed) : lab::load_csv(csv);
    const auto loaded = Clock::now();
    if (csv.empty())
        row.prepare_ms = ms(start, loaded);
    else
        row.io_ms = ms(start, loaded);
    if (k > data.n || data.n > loop_limit)
        throw std::invalid_argument("a2: k phai <= so diem, so diem phai vua bien lap");

    if (mode != lab::Mode::serial)
        row.runtime_ms = warm_up(threads);

    const auto t_init = Clock::now();
    auto centers = lab::initialize(data, k, init, seed);
    const auto t_fit = Clock::now();
    row.init_ms = ms(t_init, t_fit);
    const lab::Fit fit = lab::kmeans(data, std::move(centers), mode, threads, max_iters, tol,
                                    !trace_out.empty());
    const auto end = Clock::now();
    row.compute_ms = ms(t_fit, end);
    row.total_ms = ms(start, end);
    row.threads = fit.threads;
    row.score = fit.sse;
    row.iterations = fit.iterations;
    row.converged = fit.converged;
    row.final_empty = fit.final_empty;
    row.assign_ms = fit.assign_ms;
    row.update_ms = fit.update_ms;

    // Ghi va dong tep ngoai tat ca moc do. Kiem tra ca loi flush khi dong tep.
    if (!labels_out.empty()) {
        std::ofstream file(labels_out);
        if (!file)
            throw std::runtime_error("khong mo duoc tep ghi " + labels_out);
        file << "index,cluster\n";
        for (std::size_t i = 0; i < fit.labels.size(); ++i)
            file << i << ',' << fit.labels[i] << '\n';
        file.close();
        if (!file)
            throw std::runtime_error("khong ghi duoc " + labels_out);
    }
    if (!trace_out.empty()) {
        std::ofstream file(trace_out);
        if (!file)
            throw std::runtime_error("khong mo duoc tep ghi " + trace_out);
        file << std::setprecision(17) << "iteration,sse_before_update,max_center_shift\n";
        for (std::size_t t = 0; t < fit.trace.size(); ++t)
            file << t + 1 << ',' << fit.trace[t].sse_before_update << ','
                 << fit.trace[t].max_center_shift << '\n';
        file.close();
        if (!file)
            throw std::runtime_error("khong ghi duoc " + trace_out);
    }
    print_row(row);
}

}  // namespace cli
