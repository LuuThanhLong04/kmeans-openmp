// Kiem thu sinh du lieu va doc CSV.

#include "parallel_lab.hpp"

#include "test_util.hpp"


#include <cstdio>

#include <fstream>


using testing::require;

using testing::rejects;


namespace {

// Ghi mot tep CSV tam trong thu muc hien tai, tra ve ten tep.

std::string write_temp(const std::string& name, const std::string& content) {

    std::ofstream file(name);

    file << content;

    return name;

}

}  // namespace


TEST_CASE(doc_csv_mau_4_diem) {

    const auto data = lab::load_csv(testing::sample_csv_path());

    require(data.n == 4 && data.d == 2, "sample.csv phai co 4 diem 2 chieu");

    require(data.values == std::vector<double>{0, 0, 0, 2, 10, 10, 10, 12}, "sai gia tri trong sample.csv");

    require(data.point(3)[1] == 12, "point(i) tra sai vi tri");

}


TEST_CASE(csv_loi_bi_tu_choi) {

    rejects([] { lab::load_csv("khong_ton_tai.csv"); }, "tep khong ton tai");

    const auto lech = write_temp("tmp_lech_cot.csv", "1,2\n3\n");

    const auto chu = write_temp("tmp_chu.csv", "1,abc\n");

    const auto rong = write_temp("tmp_rong.csv", "\n\n");

    const auto phay = write_temp("tmp_phay.csv", "1,2,\n");

    rejects([&] { lab::load_csv(lech); }, "dong lech cot");

    rejects([&] { lab::load_csv(chu); }, "o khong phai so");

    rejects([&] { lab::load_csv(rong); }, "tep rong");

    rejects([&] { lab::load_csv(phay); }, "dau phay cuoi dong");

    for (const auto& name : {lech, chu, rong, phay})

        std::remove(name.c_str());

}


TEST_CASE(csv_windows_crlf_va_dong_trong) {

    const auto name = write_temp("tmp_crlf.csv", "1.5,2\r\n\r\n-3,4e1\r\n");

    const auto data = lab::load_csv(name);

    std::remove(name.c_str());

    require(data.n == 2 && data.d == 2, "phai doc duoc 2 dong");

    require(data.values == std::vector<double>{1.5, 2, -3, 40}, "sai gia tri khi co CRLF");

}


TEST_CASE(sinh_du_lieu_dung_kich_thuoc_va_tai_lap) {

    const auto a = lab::make_data(1000, 3, 4, 2026);

    const auto b = lab::make_data(1000, 3, 4, 2026);

    const auto c = lab::make_data(1000, 3, 4, 7);

    require(a.n == 1000 && a.d == 3 && a.values.size() == 3000, "sai kich thuoc");

    require(a.values == b.values, "cung seed phai cho cung du lieu");

    require(a.values != c.values, "khac seed phai cho du lieu khac");

    rejects([] { lab::make_data(0, 3, 1, 1); }, "n = 0");

    rejects([] { lab::make_data(10, 0, 1, 1); }, "d = 0");

    rejects([] { lab::make_data(3, 2, 5, 1); }, "so nhom lon hon so diem");

}