// Chuong trinh chinh. Ngay 1 chi co lenh `info` de kiem tra OpenMP.
#include <iostream>
#include <string>
#include <omp.h>

int main(int argc, char** argv) {
    const std::string command = argc > 1 ? argv[1] : "--help";
    if (command == "info") {
        std::cout << "_OPENMP=" << _OPENMP << '\n'
                  << "compiler=" << __VERSION__ << '\n'
                  << "omp_get_num_procs=" << omp_get_num_procs() << '\n'
                  << "omp_get_max_threads=" << omp_get_max_threads() << '\n';
        return 0;
    }
    std::cout << "Cach dung: parallel_lab info\n";
    return command == "--help" ? 0 : 2;
}
