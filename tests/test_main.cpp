// Chay tat ca test da dang ky. Tham so 1 (tuy chon): duong dan data/sample.csv.
#include "test_util.hpp"

#include <iostream>
#include <omp.h>

namespace testing {
std::string& sample_csv_path() {
    static std::string path = "data/sample.csv";
    return path;
}
}  // namespace testing

// Test dau tien: OpenMP tao duoc dung so luong yeu cau.
TEST_CASE(openmp_tao_dung_so_luong) {
    for (int requested : {1, 2, 4}) {
        int team = 0;
        #pragma omp parallel num_threads(requested)
        {
            #pragma omp single
            team = omp_get_num_threads();
        }
        testing::require(team == requested, "OpenMP khong tao du so luong yeu cau");
    }
}

int main(int argc, char** argv) {
    if (argc > 1)
        testing::sample_csv_path() = argv[1];
    omp_set_dynamic(0);  // khong cho runtime tu giam so luong

    int failed = 0;
    for (const auto& test : testing::registry()) {
        try {
            test.run();
            std::cout << "PASS " << test.name << '\n';
        } catch (const std::exception& error) {
            std::cout << "FAIL " << test.name << ": " << error.what() << '\n';
            ++failed;
        }
    }
    const auto total = static_cast<int>(testing::registry().size());
    std::cout << (total - failed) << "/" << total << " test dat\n";
    return failed == 0 ? 0 : 1;
}
