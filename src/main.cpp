// Chuong trinh chinh: chon lenh info | a1 | a2.
#include "cli.hpp"

#include <iostream>
#include <string>
#include <omp.h>

namespace {
void usage() {
    std::cout << "Cach dung:\n"
                 "  parallel_lab info\n"
                 "  parallel_lab a1 [--mode serial|omp] [--n N] [--threads T] [--reps R] [--data-seed S]\n"
                 "  parallel_lab a2 [--mode serial|local|atomic|reduction|critical] [--n N] [--d D] [--k K]\n"
                 "                  [--init kpp|random] [--seed S] [--groups G] [--data-seed S]\n"
                 "                  [--threads T] [--schedule static|dynamic|guided] [--chunk C]\n"
                 "                  [--max-iters I] [--tol E] [--csv FILE]\n"
                 "                  [--labels-out FILE] [--trace-out FILE]\n";
}
}  // namespace

int main(int argc, char** argv) {
    try {
        omp_set_dynamic(0);  // khong cho runtime tu giam so luong
        const std::string command = argc > 1 ? argv[1] : "--help";
        if (command == "info") {
            std::cout << "_OPENMP=" << _OPENMP << '\n'
                      << "compiler=" << __VERSION__ << '\n'
                      << "omp_get_num_procs=" << omp_get_num_procs() << '\n'
                      << "omp_get_max_threads=" << omp_get_max_threads() << '\n';
            return 0;
        }
        if (command == "a1") {
            cli::run_dot(cli::parse(argc, argv));
            return 0;
        }
        if (command == "a2") {
            cli::run_kmeans(cli::parse(argc, argv));
            return 0;
        }
        usage();
        return command == "--help" ? 0 : 2;
    } catch (const std::exception& error) {
        std::cerr << "Loi: " << error.what() << '\n';
        return 2;
    }
}
