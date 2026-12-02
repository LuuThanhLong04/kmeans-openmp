#pragma once
// Bo cong cu kiem thu nho, khong can thu vien ngoai.
// Moi tep test dang ky ham kiem thu bang TEST_CASE(ten) { ... }.

#include <algorithm>
#include <cmath>
#include <functional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace testing {

struct Case {
    std::string name;
    std::function<void()> run;
};

// Danh sach tat ca test (static trong ham nen an toan voi thu tu khoi tao).
inline std::vector<Case>& registry() {
    static std::vector<Case> cases;
    return cases;
}

struct Register {
    Register(std::string name, std::function<void()> run) {
        registry().push_back({std::move(name), std::move(run)});
    }
};

// Duong dan toi data/sample.csv, do test_main.cpp gan tu tham so dong lenh.
std::string& sample_csv_path();

// Nem loi neu dieu kien sai.
inline void require(bool ok, const std::string& message) {
    if (!ok)
        throw std::runtime_error(message);
}

// So sanh hai so thuc theo sai so tuong doi va tuyet doi.
inline bool close(double a, double b, double rel = 1e-9, double abs = 1e-10) {
    return std::abs(a - b) <= abs + rel * std::max(std::abs(a), std::abs(b));
}

// Kiem tra mot thao tac phai nem ngoai le (dau vao sai phai bi tu choi).
inline void rejects(const std::function<void()>& action, const std::string& message) {
    try {
        action();
    } catch (const std::exception&) {
        return;
    }
    throw std::runtime_error("khong bao loi: " + message);
}

}  // namespace testing

#define TEST_CASE(name)                                        \
    static void name();                                        \
    static testing::Register register_##name(#name, name);     \
    static void name()
