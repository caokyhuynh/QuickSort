#include "../src/common.h"
#include <climits>
#include <fstream>
#include <iostream>
#include <random>

void require(bool condition, const std::string& message) {
    if (!condition) throw std::runtime_error(message);
}

int probe_calls = 0;
void probe_sort(std::vector<int>& a, unsigned seed) {
    require(seed == 42, "Seed khong duoc khoi tao lai");
    require(a.front() == 2 && a.back() == 1, "Dau vao khong duoc phuc hoi");
    ++probe_calls;
    Scope scope;
    if (GT(a.front(), a.back())) SWAP(a.front(), a.back());
}

void incorrect_sort(std::vector<int>&, unsigned) {}
void wrong_timed_sort(std::vector<int>& a, unsigned) {
    if (measurement::counters.enabled) std::sort(a.begin(), a.end());
}
void throwing_sort(std::vector<int>&, unsigned) {
    Scope scope;
    throw std::runtime_error("Test exception");
}

int main() {
    try {
        const std::vector<std::string> ids = {"QS1", "QS2", "QS3", "QS4", "QS5", "QS6"};
        const std::vector<std::vector<int>> edges = {
            {}, {7}, {2, 1}, {1, 2}, {5, 5, 5, 5, 5},
            {1, 2, 3, 4, 5}, {5, 4, 3, 2, 1},
            {INT_MAX, 0, INT_MIN, -1, INT_MAX}, {3, 1, 3, 2, 1}
        };
        for (const auto& id : ids) {
            std::mt19937 rng(2026);
            for (const auto& values : edges) {
                const auto result = run(id, values, 0);
                require(result.ok, id + " sai truong hop bien");
                require(result.time_ms >= 0, "Thoi gian am");
                if (values.size() <= 1) {
                    require(result.cmp == 0 && result.assign == 0 &&
                            result.calls == 1 && result.max_depth == 1, "Dem doan co so sai");
                }
            }
            for (int test = 0; test < 1000; ++test) {
                std::vector<int> values(rng() % 51);
                for (auto& value : values) value = static_cast<int>(rng() % 101) - 50;
                require(run(id, values, test % 5).ok, id + " sai test ngau nhien");
            }
            for (int size : {0, 1, 2, 3, 10, 50, 1000}) {
                require(run(id, std::vector<int>(size, 7), 0).ok,
                        id + " sai mang toan phan tu bang nhau");
            }
            // Dùng trực tiếp dữ liệu nhóm đã cung cấp, đủ bốn loại.
            for (const std::string type : {"random", "sorted", "reversed", "dup"}) {
                std::ifstream file("data_test/" + type + "_1000_0.txt");
                int n = 0;
                require(static_cast<bool>(file >> n) && n == 1000, "Thieu file du lieu mau");
                std::vector<int> values(n);
                for (auto& value : values) require(static_cast<bool>(file >> value), "Thieu phan tu");
                require(run(id, values, 0).ok, id + " sai du lieu " + type);
            }
            std::cout << id << ": PASS 1000 random, 9 edge, 7 all-equal, 4 dataset cases\n";
        }

        const auto qs1 = run("QS1", {1, 2, 3, 4, 5}, 0);
        require(qs1.cmp == 10 && qs1.assign == 42 && qs1.calls == 9 && qs1.max_depth == 5,
                "QS1 sai bo dem tinh tay");
        const auto qs6 = run("QS6", {5, 5, 5, 5, 5}, 0);
        require(qs6.cmp == 10 && qs6.assign == 0 && qs6.calls == 3 && qs6.max_depth == 2,
                "QS6 sai bo dem tinh tay");
        const auto qs3 = run("QS3", {1, 2, 3}, 0);
        require(qs3.cmp == 4 && qs3.assign == 9 && qs3.calls == 3, "QS3 thieu dem chon chot");
        const auto first = run("QS2", {9, 3, 7, 1, 5, 2, 4, 6}, 4);
        const auto second = run("QS2", {9, 3, 7, 1, 5, 2, 4, 6}, 4);
        require(first.cmp == second.cmp && first.assign == second.assign &&
                first.calls == second.calls && first.max_depth == second.max_depth,
                "QS2 khong tai lap cung seed");

        // Với [1,2], chốt tại 0 gây 2 swap, chốt tại 1 gây 3 swap.
        // Đối chiếu trực tiếp với cách chọn chốt được yêu cầu trong sheet.
        for (unsigned seed = 0; seed < 10; ++seed) {
            std::mt19937 rng(seed);
            std::uniform_int_distribution<int> distribution(0, 1);
            const int chosen = distribution(rng);
            const auto result = run("QS2", {1, 2}, seed);
            const long long expected_assign = chosen == 0 ? 6 : 9;
            require(result.assign == expected_assign && result.cmp == 1 && result.calls == 3,
                    "QS2 khong chon chot theo uniform_int_distribution");
        }

        for (int size : {2, 4000, 4001}) {
            std::vector<int> values(size, 1);
            values.front() = 2;
            probe_calls = 0;
            const auto result = run(probe_sort, values, 42);
            require(result.ok && result.cmp == 1 && result.assign == 3 && result.calls == 1,
                    "Luot do thoi gian lam thay doi bo dem");
            require(probe_calls == (size <= 4000 ? 21 : 2), "Sai so lan do");
            require(values.front() == 2, "run thay doi dau vao");
        }
        require(!run(incorrect_sort, {2, 1}, 0).ok, "Khong phat hien sap xep sai");
        require(!run(wrong_timed_sort, {2, 1}, 0).ok, "Khong kiem tra luot do thoi gian");
        bool rejected = false;
        try { run("UNKNOWN", {2, 1}, 0); }
        catch (const std::invalid_argument&) { rejected = true; }
        require(rejected, "Khong bao ID sai");
        measurement::counters.cmp = 17;
        try { run(throwing_sort, {2, 1}, 0); }
        catch (const std::runtime_error&) {}
        require(measurement::counters.cmp == 17 && !measurement::counters.enabled &&
                measurement::counters.depth == 0, "Khong phuc hoi bo dem sau loi");
        measurement::counters = {};
        measurement::counters.enabled = true;
        int value = 0;
        SET(value, 4);
        SWAP(value, value);
        require(GE(value, 4) && LT(3, value) && LE(value, 4) && GT(value, 3), "Sai wrapper");
        require(measurement::counters.assign == 4 && measurement::counters.cmp == 4,
                "Sai so dem wrapper");
        measurement::counters = {};
        std::cout << "PASS exact counters, seed replay, two-pass timing, input preservation, errors\n";
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
}
