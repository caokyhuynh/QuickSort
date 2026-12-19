// TV1 benchmark runner (C++17). Run from the repository root.
// Uses the shared two-pass measurement in src/common.h.
#include "../src/common.h"

#include <array>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <locale>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>

namespace fs = std::filesystem;

namespace {
constexpr const char* CSV_HEADER =
    "algo,datatype,n,rep,time_ms,cmp,assign,calls,max_depth,ok";
const std::array<int, 8> SIZES = {
    1000, 2000, 4000, 8000, 16000, 32000, 64000, 128000
};
const std::array<std::string, 4> TYPES = {
    "random", "sorted", "reversed", "dup"
};

struct Algorithm {
    const char* name;
    SortFunction sort;
};
const std::array<Algorithm, 3> ALGORITHMS = {{
    {"QS1", sort_QS1}, {"QS4", sort_QS4}, {"QS5", sort_QS5}
}};

using RecordKey = std::tuple<std::string, std::string, int, int>;

int parse_positive_int(const std::string& text) {
    std::size_t used = 0;
    const int value = std::stoi(text, &used);
    if (used != text.size() || value <= 0)
        throw std::invalid_argument("max_n phai la so nguyen duong");
    return value;
}

std::vector<int> read_dataset(const fs::path& path, int expected_n) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Khong mo duoc: " + path.string());

    int n = -1;
    if (!(file >> n) || n != expected_n)
        throw std::runtime_error("Sai n trong file: " + path.string());
    std::vector<int> values(static_cast<std::size_t>(n));
    for (int& value : values) {
        if (!(file >> value))
            throw std::runtime_error("Thieu/loi du lieu: " + path.string());
    }
    int extra = 0;
    if (file >> extra)
        throw std::runtime_error("Du phan tu: " + path.string());
    return values;
}

// Distinct from an observed stack overflow: proactively skip dangerous cases.
// Worst-case Lomuto recursion may exceed a typical Windows process stack.
bool skip_stack_risk(const std::string& algo,
                     const std::string& datatype, int n) {
    if (algo == "QS1" && (datatype == "sorted" || datatype == "reversed"))
        return n > 4000;
    if ((algo == "QS1" || algo == "QS4") && datatype == "dup")
        return n > 16000;
    return false;
}

std::vector<std::string> csv_fields(const std::string& line) {
    std::vector<std::string> fields;
    std::istringstream stream(line);
    std::string field;
    while (std::getline(stream, field, ',')) fields.push_back(field);
    return fields;
}

std::set<RecordKey> previous_records(const fs::path& csv_path) {
    std::set<RecordKey> completed;
    if (!fs::exists(csv_path)) return completed;

    std::ifstream file(csv_path);
    std::string line;
    if (!file || !std::getline(file, line) || line != CSV_HEADER)
        throw std::runtime_error("CSV cu sai header: " + csv_path.string());
    int row = 1;
    while (std::getline(file, line)) {
        ++row;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        const auto fields = csv_fields(line);
        if (fields.size() != 10 || (fields[9] != "1" && fields[9] != "true"))
            throw std::runtime_error("CSV cu sai o dong " + std::to_string(row));
        const int n = parse_positive_int(fields[2]);
        const int rep = std::stoi(fields[3]);
        if (rep < 0 || rep > 4)
            throw std::runtime_error("CSV cu co rep khong hop le");
        const RecordKey key{fields[0], fields[1], n, rep};
        if (!completed.insert(key).second)
            throw std::runtime_error("CSV cu trung dong: " + std::to_string(row));
    }
    if (file.bad()) throw std::runtime_error("Loi doc CSV cu");
    return completed;
}
}  // namespace

int main(int argc, char* argv[]) {
    try {
        if (argc > 4) {
            std::cerr << "Cach dung: run_tv1 [max_n] [data_dir] [output_csv]\n"
                      << "Vi du: run_tv1 1000 data_test results/raw_TV1.csv\n";
            return 1;
        }
        const int max_n = argc > 1 ? parse_positive_int(argv[1]) : 1000;
        const fs::path data_dir = argc > 2 ? fs::path(argv[2]) : fs::path("data_test");
        const fs::path output_path = argc > 3 ? fs::path(argv[3])
                                               : fs::path("results/raw_TV1.csv");
        if (max_n > SIZES.back())
            throw std::invalid_argument("max_n khong vuot qua 128000");
        if (output_path.has_parent_path())
            fs::create_directories(output_path.parent_path());

        auto completed = previous_records(output_path);
        const bool new_file = !fs::exists(output_path);
        std::ofstream out(output_path, std::ios::app);
        if (!out) throw std::runtime_error("Khong mo duoc CSV de ghi");
        out.imbue(std::locale::classic());
        out << std::setprecision(12);
        if (new_file) { out << CSV_HEADER << '\n'; out.flush(); }

        int saved = 0, reused = 0, skipped = 0;
        for (int n : SIZES) {
            if (n > max_n) break;
            for (const auto& datatype : TYPES) {
                for (int rep = 0; rep < 5; ++rep) {
                    bool any_needed = false;
                    for (const auto& algo : ALGORITHMS) {
                        if (!completed.count({algo.name, datatype, n, rep}) &&
                            !skip_stack_risk(algo.name, datatype, n))
                            any_needed = true;
                    }
                    std::vector<int> data;
                    if (any_needed) {
                        const fs::path path = data_dir /
                            (datatype + "_" + std::to_string(n) + "_" +
                             std::to_string(rep) + ".txt");
                        data = read_dataset(path, n);
                    }
                    for (const auto& algo : ALGORITHMS) {
                        RecordKey key{algo.name, datatype, n, rep};
                        if (completed.count(key)) { ++reused; continue; }
                        if (skip_stack_risk(algo.name, datatype, n)) {
                            ++skipped;
                            std::cout << "SKIP (nguy co stack overflow): " << algo.name
                                      << ' ' << datatype << " n=" << n
                                      << " rep=" << rep << '\n';
                            continue;
                        }
                        const Result result = run(algo.sort, data,
                                                  static_cast<unsigned>(rep));
                        if (!result.ok)
                            throw std::runtime_error(std::string("Sort FAIL: ") +
                                algo.name + " " + datatype + " n=" + std::to_string(n) +
                                " rep=" + std::to_string(rep));
                        out << algo.name << ',' << datatype << ',' << n << ',' << rep
                            << ',' << result.time_ms << ',' << result.cmp
                            << ',' << result.assign << ',' << result.calls
                            << ',' << result.max_depth << ",1\n";
                        out.flush();  // Keep completed rows even after an interruption.
                        if (!out) throw std::runtime_error("Loi ghi CSV");
                        completed.insert(key);
                        ++saved;
                        std::cout << "OK " << algo.name << ' ' << datatype
                                  << " n=" << n << " rep=" << rep
                                  << " cmp=" << result.cmp
                                  << " depth=" << result.max_depth << '\n';
                    }
                }
            }
        }
        std::cout << "DONE: added=" << saved << ", existing=" << reused
                  << ", risk_skipped=" << skipped
                  << ", CSV=" << output_path.string() << '\n';
    } catch (const std::exception& error) {
        std::cerr << "ERROR: " << error.what() << '\n';
        return 1;
    }
}
