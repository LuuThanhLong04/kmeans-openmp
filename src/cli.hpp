#pragma once
// Cac ham dung chung cho dong lenh: doc tham so, bam gio, in ket qua.

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>
#include <omp.h>

namespace cli {

using Clock = std::chrono::steady_clock;
using Args = std::map<std::string, std::string>;

inline double ms(Clock::time_point start, Clock::time_point end) {
    return std::chrono::duration<double, std::milli>(end - start).count();
}

// Doc cac cap "--khoa gia_tri" bat dau tu argv[2] (argv[1] la ten lenh).
inline Args parse(int argc, char** argv) {
    if ((argc - 2) % 2 != 0)
        throw std::invalid_argument("tham so phai theo cap: --khoa gia_tri");
    Args args;
    for (int i = 2; i < argc; i += 2) {
        const std::string key = argv[i];
        if (key.rfind("--", 0) != 0)
            throw std::invalid_argument("tham so khong hop le: " + key);
        if (!args.emplace(key, argv[i + 1]).second)
            throw std::invalid_argument("tham so bi lap: " + key);
    }
    return args;
}

// Lay gia tri cua khoa va xoa khoi danh sach (de phat hien tham so thua).
inline std::string take_text(Args& args, const std::string& key, const std::string& fallback) {
    const auto it = args.find(key);
    if (it == args.end())
        return fallback;
    const std::string value = it->second;
    args.erase(it);
    return value;
}

inline std::uint64_t take_uint(Args& args, const std::string& key, std::uint64_t fallback) {
    const std::string text = take_text(args, key, std::to_string(fallback));
    if (text.empty() || text.find_first_not_of("0123456789") != std::string::npos)
        throw std::invalid_argument(key + " phai la so nguyen khong am");
    return std::stoull(text);
}

inline double take_double(Args& args, const std::string& key, double fallback) {
    const std::string text = take_text(args, key, "");
    if (text.empty())
        return fallback;
    std::size_t used = 0;
    const double value = std::stod(text, &used);
    if (used != text.size())
        throw std::invalid_argument(key + " phai la so thuc");
    return value;
}

inline int take_threads(Args& args) {
    const auto threads = take_uint(args, "--threads", 1);
    if (threads < 1 || threads > 256)
        throw std::invalid_argument("--threads phai tu 1 den 256");
    return static_cast<int>(threads);
}

// Bao loi neu con tham so chua dung (go sai ten tham so).
inline void finish(const Args& args) {
    if (!args.empty())
        throw std::invalid_argument("tham so khong ho tro: " + args.begin()->first);
}

inline double median(std::vector<double> values) {
    std::sort(values.begin(), values.end());
    const std::size_t mid = values.size() / 2;
    return values.size() % 2 == 1 ? values[mid] : 0.5 * (values[mid - 1] + values[mid]);
}

// Tao san nhom luong OpenMP truoc khi bam gio phan tinh toan.
// Lan dau mo vung song song, runtime phai tao luong he dieu hanh (ton thoi gian);
// cac vung sau dung lai nhom luong do. Tra ve thoi gian tao (ms).
// Vung song song phai co viec that: trinh bien dich co the bo qua vung rong.
inline double warm_up(int threads) {
    int team = 0;
    const auto start = Clock::now();
    #pragma omp parallel num_threads(threads)
    {
        #pragma omp single
        team = omp_get_num_threads();
    }
    const double elapsed = ms(start, Clock::now());
    if (team != threads)
        throw std::runtime_error("OpenMP khong tao du so luong yeu cau");
    return elapsed;
}

// Mot dong ket qua. Thu tu cot co dinh de script benchmark doc lai.
struct Row {
    int threads = 1;
    double prepare_ms = 0, io_ms = 0, runtime_ms = 0, init_ms = 0;
    double compute_ms = 0, total_ms = 0, score = 0;
    std::size_t iterations = 0;
    bool converged = false;
    std::size_t final_empty = 0;
    double assign_ms = 0, update_ms = 0;
};

inline void print_row(const Row& r) {
    std::cout << "threads,prepare_ms,io_ms,runtime_ms,init_ms,compute_ms,total_ms,"
                 "score,iterations,converged,final_empty,assign_ms,update_ms\n";
    std::cout << std::setprecision(17) << r.threads << ',' << r.prepare_ms << ',' << r.io_ms << ','
              << r.runtime_ms << ',' << r.init_ms << ',' << r.compute_ms << ',' << r.total_ms << ','
              << r.score << ',' << r.iterations << ',' << (r.converged ? 1 : 0) << ','
              << r.final_empty << ',' << r.assign_ms << ',' << r.update_ms << '\n';
}

void run_dot(Args args);     // lenh a1, cai dat trong cli_dot.cpp
void run_kmeans(Args args);  // lenh a2, cai dat trong cli_kmeans.cpp

}  // namespace cli
