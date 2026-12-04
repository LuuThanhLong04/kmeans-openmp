// A1: tich vo huong s = x[0]*y[0] + x[1]*y[1] + ... + x[n-1]*y[n-1].
#include "parallel_lab.hpp"

#include <cstddef>
#include <omp.h>
#include <stdexcept>

namespace lab {

DotResult dot(const std::vector<double>& x, const std::vector<double>& y,
              bool parallel, int threads) {
    if (x.size() != y.size())
        throw std::invalid_argument("dot: hai vecto phai cung do dai");
    if (threads < 1)
        throw std::invalid_argument("dot: so luong phai >= 1");

    const auto n = static_cast<std::ptrdiff_t>(x.size());
    double sum = 0.0;
    int actual = 1;

    if (!parallel) {
        for (std::ptrdiff_t i = 0; i < n; ++i)
            sum += x[i] * y[i];
        return {sum, actual};
    }

    // Moi luong co mot ban sao rieng cua `sum` (khoi tao 0), cong tren doan chi so cua minh.
    // Ket thuc vung song song, OpenMP cong cac ban sao rieng vao `sum` goc.
    #pragma omp parallel num_threads(threads) reduction(+:sum)
    {
        #pragma omp single nowait
        actual = omp_get_num_threads();

        #pragma omp for schedule(static)
        for (std::ptrdiff_t i = 0; i < n; ++i)
            sum += x[i] * y[i];
    }
    return {sum, actual};
}

}  // namespace lab
