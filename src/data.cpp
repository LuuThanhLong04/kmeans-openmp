// Tao du lieu tong hop va doc du lieu CSV cho A2.

#include "parallel_lab.hpp"


#include <cmath>

#include <fstream>

#include <limits>

#include <random>

#include <sstream>

#include <stdexcept>


namespace lab {


Data make_data(std::size_t n, std::size_t d, std::size_t groups, std::uint64_t seed) {

    if (n == 0 || d == 0 || groups == 0 || groups > n ||

        n > std::numeric_limits<std::size_t>::max() / d)

        throw std::invalid_argument("make_data: kich thuoc khong hop le");


    std::mt19937_64 rng(seed);                                   // bo sinh co seed -> tai lap

    std::uniform_real_distribution<double> location(-2.5, 2.5);  // vi tri trong tam nhom

    std::normal_distribution<double> noise(0.0, 1.25);           // nhieu Gauss quanh trong tam

    std::uniform_int_distribution<std::size_t> pick(0, groups - 1);


    // 1. Chon `groups` trong tam nhom

    std::vector<double> means(groups * d);

    for (double& value : means)

        value = location(rng);


    // 2. Moi diem: chon mot nhom roi cong nhieu vao tung toa do

    Data data;

    data.n = n;

    data.d = d;

    data.values.resize(n * d);

    for (std::size_t i = 0; i < n; ++i) {

        const std::size_t g = pick(rng);

        for (std::size_t j = 0; j < d; ++j)

            data.values[i * d + j] = means[g * d + j] + noise(rng);

    }

    return data;

}


Data load_csv(const std::string& path) {

    std::ifstream file(path);

    if (!file)

        throw std::runtime_error("khong mo duoc CSV: " + path);


    Data data;

    std::string line;

    while (std::getline(file, line)) {

        if (!line.empty() && line.back() == '\r')  // tep tao tren Windows

            line.pop_back();

        if (line.find_first_not_of(" \t") == std::string::npos)

            continue;  // bo qua dong trong

        if (line.back() == ',')

            throw std::runtime_error("CSV co dau phay o cuoi dong");


        std::istringstream cells(line);

        std::string cell;

        std::size_t count = 0;

        while (std::getline(cells, cell, ',')) {

            std::size_t used = 0;

            double value = 0.0;

            try {

                value = std::stod(cell, &used);

            } catch (const std::exception&) {

                throw std::runtime_error("CSV co o khong phai so: '" + cell + "'");

            }

            if (cell.find_first_not_of(" \t", used) != std::string::npos || !std::isfinite(value))

                throw std::runtime_error("CSV co o khong hop le: '" + cell + "'");

            data.values.push_back(value);

            ++count;

        }

        if (data.n == 0)

            data.d = count;  // dong dau tien quyet dinh so chieu

        if (count == 0 || count != data.d)

            throw std::runtime_error("CSV co dong khac so cot");

        ++data.n;

    }

    if (data.n == 0)

        throw std::runtime_error("CSV khong co du lieu");

    return data;

}


}  // namespace lab