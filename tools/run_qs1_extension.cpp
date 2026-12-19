// TV1 extension: paired QS1 vs QS1_SMALL_FIRST measurements (C++17).
// Run from repository root; independent of the eight main benchmark algorithms.
#include "../src/common.h"
#include <array>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <locale>
#include <stdexcept>
#include <string>
#include <vector>

namespace fs = std::filesystem;

// Existing implementation in src/qs1.cpp. No change to the main QS1 algorithm.
void quickSortSmallFirst(std::vector<int>& a, int left, int right);

namespace {
void sort_small_first(std::vector<int>& a, unsigned) {
    quickSortSmallFirst(a, 0, last_index(a));
}

std::vector<int> read_dataset(const fs::path& path, int expected_n) {
    std::ifstream input(path);
    int n = 0;
    if (!(input >> n) || n != expected_n)
        throw std::runtime_error("Khong doc duoc n dung: " + path.string());
    std::vector<int> a(static_cast<std::size_t>(n));
    for (int& value : a)
        if (!(input >> value))
            throw std::runtime_error("Thieu/loi du lieu: " + path.string());
    input >> std::ws;
    if (!input.eof() || input.bad())
        throw std::runtime_error("Du du lieu hoac loi doc: " + path.string());
    return a;
}

void save_row(std::ofstream& out, const char* algo, const std::string& type,
              int n, int rep, const Result& r) {
    if (!r.ok) throw std::runtime_error(std::string("Sort FAIL: ") + algo);
    out << algo << ',' << type << ',' << n << ',' << rep << ','
        << r.time_ms << ',' << r.cmp << ',' << r.assign << ','
        << r.calls << ',' << r.max_depth << ",1\n";
    out.flush();
    if (!out) throw std::runtime_error("Loi ghi CSV");
}
}

int main() {
    try {
        const std::array<int, 5> sizes = {1000, 2000, 4000, 8000, 16000};
        const std::array<std::string, 4> types = {"random", "sorted", "reversed", "dup"};
        const fs::path output = "results/raw_QS1_extension.csv";
        const fs::path temp = "results/raw_QS1_extension.csv.tmp";
        if (fs::exists(output))
            throw std::runtime_error("CSV da ton tai. Hay doi ten file cu truoc khi do lai.");
        fs::create_directories(output.parent_path());
        std::ofstream out(temp);
        if (!out) throw std::runtime_error("Khong mo duoc CSV tam");
        out.imbue(std::locale::classic());
        out << std::setprecision(12);
        out << "algo,datatype,n,rep,time_ms,cmp,assign,calls,max_depth,ok\n";
        int rows = 0, pairs = 0, skipped = 0;
        for (int n : sizes) {
            for (const auto& type : types) {
                for (int rep = 0; rep < 5; ++rep) {
                    const auto data = read_dataset(fs::path("data_test") /
                        (type + "_" + std::to_string(n) + "_" + std::to_string(rep) + ".txt"), n);
                    // Same proactive safety limit as run_tv1.cpp for the baseline.
                    const bool skip_baseline = n > 4000 &&
                        (type == "sorted" || type == "reversed");
                    Result base, improved;
                    const unsigned seed = static_cast<unsigned>(rep);
                    // Alternate the order within paired trials to reduce order bias.
                    if (!skip_baseline && rep % 2 == 0) {
                        base = run(sort_QS1, data, seed);
                        improved = run(sort_small_first, data, seed);
                    } else {
                        improved = run(sort_small_first, data, seed);
                        if (!skip_baseline) base = run(sort_QS1, data, seed);
                    }
                    // Both variants must sort correctly. Same partition work on each pair.
                    if (!improved.ok || (!skip_baseline && !base.ok))
                        throw std::runtime_error("Sort FAIL: " + type + " n=" + std::to_string(n));
                    if (!skip_baseline) {
                        if (base.cmp != improved.cmp || base.assign != improved.assign)
                            throw std::runtime_error("So phep toan phan hoach khong khop");
                        save_row(out, "QS1", type, n, rep, base);
                        ++rows;
                        ++pairs;
                    } else {
                        ++skipped;
                    }
                    save_row(out, "QS1_SMALL_FIRST", type, n, rep, improved);
                    ++rows;
                    std::cout << "OK " << type << " n=" << n << " rep=" << rep << " depth: ";
                    if (skip_baseline) std::cout << "SKIP (stack risk)";
                    else std::cout << base.max_depth;
                    std::cout << " -> " << improved.max_depth << '\n';
                }
            }
        }
        out.close();
        if (!out || rows != 180 || pairs != 80 || skipped != 20)
            throw std::runtime_error("CSV khong day du hoac loi ghi");
        fs::rename(temp, output);
        std::cout << "DONE: rows=" << rows << ", paired_inputs=" << pairs
                  << ", baseline_skipped=" << skipped << '\n'
                  << "CSV: " << output.string() << '\n';
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "ERROR: " << e.what() << '\n';
        return 1;
    }
}
