#pragma once
// Giao dien chung cua du an: A1 (tich vo huong) va A2 (K-means song song).
// Moi ham bao loi bang ngoai le std::invalid_argument hoac std::runtime_error.

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace lab {

// ---------------- Du lieu ----------------
// n diem, moi diem co d toa do, luu lien tiep theo hang:
// toa do j cua diem i nam o values[i * d + j].
struct Data {
    std::size_t n = 0;
    std::size_t d = 0;
    std::vector<double> values;
    const double* point(std::size_t i) const { return values.data() + i * d; }
};

// ---------------- A1: tich vo huong ----------------
struct DotResult {
    double value = 0.0;  // ket qua tong x[i] * y[i]
    int threads = 1;     // so luong thuc te da chay
};

// parallel = false: ban tuan tu; parallel = true: ban OpenMP voi `threads` luong.
DotResult dot(const std::vector<double>& x, const std::vector<double>& y,
              bool parallel, int threads);

// ---------------- A2: K-means ----------------
// Cach xu ly tranh chap khi nhieu luong cung cong vao tong cua mot cum.
enum class Mode { serial, local, atomic, reduction, critical };
enum class Init { random, plus_plus };

struct IterationTrace {
    double sse_before_update;  // SSE cua phep gan theo bo tam cu
    double max_center_shift;   // do dich chuyen lon nhat cua mot tam sau cap nhat
};

struct Fit {
    std::vector<double> centers;        // k * d toa do tam cuoi
    std::vector<std::size_t> labels;    // nhan cum cua n diem (theo bo tam cuoi)
    std::vector<IterationTrace> trace;  // chi ghi khi trace = true
    double sse = 0.0;                   // tong binh phuong khoang cach toi tam cuoi
    std::size_t iterations = 0;         // so vong Lloyd da chay
    bool converged = false;             // true: dat nguong; false: cham tran vong
    std::size_t final_empty = 0;        // so cum khong co diem sau lan gan cuoi
    int threads = 1;                    // so luong thuc te
    double assign_ms = 0.0;             // tong thoi gian buoc gan qua cac vong
    double update_ms = 0.0;             // tong thoi gian buoc cap nhat qua cac vong
};

// Sinh n diem d chieu quanh `groups` trong tam ngau nhien (co seed de tai lap).
Data make_data(std::size_t n, std::size_t d, std::size_t groups, std::uint64_t seed);
// Doc CSV so thuc, phan cach dau phay, khong tieu de, moi dong cung so cot.
Data load_csv(const std::string& path);
// Chon k tam ban dau bang Random hoac K-means++.
std::vector<double> initialize(const Data& data, std::size_t k, Init method, std::uint64_t seed);
// Thuat toan Lloyd. Dung khi do dich tam lon nhat <= tolerance hoac het max_iterations vong.
Fit kmeans(const Data& data, std::vector<double> centers, Mode mode, int threads,
           std::size_t max_iterations, double tolerance, bool trace = false);

}  // namespace lab
