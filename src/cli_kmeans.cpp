// Lenh a2: chuan bi du lieu, chon tam, chay K-means va do thoi gian tung pham vi.
#include "cli.hpp"
#include "parallel_lab.hpp"

#include <fstream>

namespace cli {

void run_kmeans(Args args) {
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
    const std::string schedule = take_text(args, "--schedule", "static");
    const auto chunk = take_uint(args, "--chunk", 0);
    const std::string csv = take_text(args, "--csv", "");
    const std::string labels_out = take_text(args, "--labels-out", "");
    const std::string trace_out = take_text(args, "--trace-out", "");
    finish(args);

    lab::Mode mode;
    if (mode_text == "serial") mode = lab::Mode::serial;
    else if (mode_text == "local") mode = lab::Mode::local;
    else if (mode_text == "atomic") mode = lab::Mode::atomic;
    else if (mode_text == "reduction") mode = lab::Mode::reduction;
    else if (mode_text == "critical") mode = lab::Mode::critical;
    else throw std::invalid_argument("a2: --mode phai la serial, local, atomic, reduction hoac critical");
    if (init_text != "kpp" && init_text != "random")
        throw std::invalid_argument("a2: --init phai la kpp hoac random");
    const lab::Init init = init_text == "kpp" ? lab::Init::plus_plus : lab::Init::random;

    // Lich chia cho cac vong lap schedule(runtime) cua buoc gan (giong bien moi truong OMP_SCHEDULE).
    // chunk = 0: dung kich thuoc mac dinh cua tung kieu lich.
    omp_sched_t kind;
    if (schedule == "static") kind = omp_sched_static;
    else if (schedule == "dynamic") kind = omp_sched_dynamic;
    else if (schedule == "guided") kind = omp_sched_guided;
    else throw std::invalid_argument("a2: --schedule phai la static, dynamic hoac guided");
    if (chunk > 1000000)
        throw std::invalid_argument("a2: --chunk qua lon");
    omp_set_schedule(kind, static_cast<int>(chunk));

    Row row;
    const auto start = Clock::now();

    // 1. Du lieu: doc CSV (I/O) hoac sinh du lieu tong hop (chuan bi).
    const lab::Data data = csv.empty() ? lab::make_data(n, d, groups, data_seed) : lab::load_csv(csv);
    const auto loaded = Clock::now();
    if (csv.empty())
        row.prepare_ms = ms(start, loaded);
    else
        row.io_ms = ms(start, loaded);

    // 2. Ban song song: tao san nhom luong (khong tinh vao phan tinh toan).
    if (mode != lab::Mode::serial)
        row.runtime_ms = warm_up(threads);

    // 3. Chon tam ban dau.
    const auto t_init = Clock::now();
    auto centers = lab::initialize(data, k, init, seed);
    const auto t_fit = Clock::now();
    row.init_ms = ms(t_init, t_fit);

    // 4. Thuat toan Lloyd (gom ca gan lai nhan cuoi va dem cum rong).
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

    // Ghi tep (ngoai moc do thoi gian).
    if (!labels_out.empty()) {
        std::ofstream file(labels_out);
        file << "index,cluster\n";
        for (std::size_t i = 0; i < fit.labels.size(); ++i)
            file << i << ',' << fit.labels[i] << '\n';
        if (!file)
            throw std::runtime_error("khong ghi duoc " + labels_out);
    }
    if (!trace_out.empty()) {
        std::ofstream file(trace_out);
        file << std::setprecision(17) << "iteration,sse_before_update,max_center_shift\n";
        for (std::size_t t = 0; t < fit.trace.size(); ++t)
            file << t + 1 << ',' << fit.trace[t].sse_before_update << ','
                 << fit.trace[t].max_center_shift << '\n';
        if (!file)
            throw std::runtime_error("khong ghi duoc " + trace_out);
    }
    print_row(row);
}

}  // namespace cli
