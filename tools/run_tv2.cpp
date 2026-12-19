// TV2 - Chạy thực nghiệm cụm 2: QS2, QS3, QS6 (C++17). Chạy tại thư mục gốc repo.
// Dùng hàm run() hai lượt trong src/common.h (lượt đếm, lượt đo thời gian).
// Đầu ra: results/raw_QS2.csv, results/raw_QS3.csv, results/raw_QS6.csv
// Schema: algo,datatype,n,rep,time_ms,cmp,assign,calls,max_depth,ok
//
// Cách biên dịch và chạy: xem tools/README_TV2.md.
// Mã được soạn với sự hỗ trợ của Claude (Anthropic); TV2 đọc, chạy và ghi nguồn vào TLTK.
#include "../src/common.h"

#include <array>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <locale>
#include <map>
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
const std::array<int, 8> SIZES = {1000, 2000, 4000, 8000, 16000, 32000, 64000, 128000};
const std::array<std::string, 4> TYPES = {"random", "sorted", "reversed", "dup"};

struct Algorithm {
    const char* name;
    SortFunction sort;
};
const std::array<Algorithm, 3> ALGORITHMS = {{
    {"QS2", sort_QS2}, {"QS3", sort_QS3}, {"QS6", sort_QS6}
}};

// Khóa một dòng CSV: (datatype, n, rep). Mỗi thuật toán có một file riêng.
using RecordKey = std::tuple<std::string, int, int>;

int parse_positive_int(const std::string& text) {
    std::size_t used = 0;
    const int value = std::stoi(text, &used);
    if (used != text.size() || value <= 0)
        throw std::invalid_argument("max_n phai la so nguyen duong: " + text);
    return value;
}

std::vector<int> read_dataset(const fs::path& path, int expected_n) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Khong mo duoc: " + path.string());
    int n = -1;
    if (!(file >> n) || n != expected_n)
        throw std::runtime_error("Sai n trong file: " + path.string());
    std::vector<int> values(static_cast<std::size_t>(n));
    for (int& value : values)
        if (!(file >> value)) throw std::runtime_error("Thieu/loi du lieu: " + path.string());
    int extra = 0;
    if (file >> extra) throw std::runtime_error("Du phan tu: " + path.string());
    return values;
}

std::vector<std::string> csv_fields(const std::string& line) {
    std::vector<std::string> fields;
    std::istringstream stream(line);
    std::string field;
    while (std::getline(stream, field, ',')) fields.push_back(field);
    return fields;
}

// Đọc các dòng đã đo ở lần chạy trước để chạy tiếp, không ghi trùng.
std::set<RecordKey> previous_records(const fs::path& csv_path, const std::string& algo) {
    std::set<RecordKey> done;
    if (!fs::exists(csv_path)) return done;
    std::ifstream file(csv_path);
    std::string line;
    if (!file || !std::getline(file, line)) throw std::runtime_error("CSV cu rong: " + csv_path.string());
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line != CSV_HEADER) throw std::runtime_error("CSV cu sai header: " + csv_path.string());
    int row = 1;
    while (std::getline(file, line)) {
        ++row;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        const auto f = csv_fields(line);
        if (f.size() != 10 || f[0] != algo || (f[9] != "1" && f[9] != "true"))
            throw std::runtime_error("CSV cu sai o dong " + std::to_string(row) + ": " + csv_path.string());
        const RecordKey key{f[1], parse_positive_int(f[2]), std::stoi(f[3])};
        if (!done.insert(key).second)
            throw std::runtime_error("CSV cu trung dong " + std::to_string(row) + ": " + csv_path.string());
    }
    return done;
}
}  // namespace

int main(int argc, char* argv[]) {
    try {
        if (argc > 4) {
            std::cerr << "Cach dung: run_tv2 [max_n] [data_dir] [output_dir]\n"
                      << "Vi du:     run_tv2 128000 data_test results\n";
            return 1;
        }
        const int max_n = argc > 1 ? parse_positive_int(argv[1]) : 1000;
        const fs::path data_dir = argc > 2 ? fs::path(argv[2]) : fs::path("data_test");
        const fs::path out_dir = argc > 3 ? fs::path(argv[3]) : fs::path("results");
        if (max_n > SIZES.back()) throw std::invalid_argument("max_n khong vuot qua 128000");
        if (!fs::is_directory(data_dir)) throw std::runtime_error("Khong thay thu muc du lieu: " + data_dir.string());
        fs::create_directories(out_dir);

        // Mở ba file CSV (ghi nối tiếp), nạp các dòng đã có.
        std::map<std::string, std::set<RecordKey>> done;
        std::map<std::string, std::ofstream> outs;
        for (const auto& algo : ALGORITHMS) {
            const fs::path path = out_dir / (std::string("raw_") + algo.name + ".csv");
            done[algo.name] = previous_records(path, algo.name);
            const bool is_new = !fs::exists(path);
            auto& out = outs[algo.name];
            out.open(path, std::ios::app);
            if (!out) throw std::runtime_error("Khong mo duoc de ghi: " + path.string());
            out.imbue(std::locale::classic());
            out << std::setprecision(12);
            if (is_new) out << CSV_HEADER << '\n' << std::flush;
        }

        int added = 0, reused = 0;
        for (int n : SIZES) {
            if (n > max_n) break;
            for (const auto& type : TYPES) {
                for (int rep = 0; rep < 5; ++rep) {
                    const RecordKey key{type, n, rep};
                    bool needed = false;
                    for (const auto& algo : ALGORITHMS)
                        if (!done[algo.name].count(key)) needed = true;
                    if (!needed) { reused += 3; continue; }

                    const fs::path file = data_dir /
                        (type + "_" + std::to_string(n) + "_" + std::to_string(rep) + ".txt");
                    const std::vector<int> data = read_dataset(file, n);

                    for (const auto& algo : ALGORITHMS) {
                        if (done[algo.name].count(key)) { ++reused; continue; }
                        // Seed = rep theo STANDARDS.md (chỉ QS2 dùng seed).
                        const Result r = run(algo.sort, data, static_cast<unsigned>(rep));
                        if (!r.ok)
                            throw std::runtime_error(std::string("Sap xep SAI: ") + algo.name + " " +
                                                     file.filename().string());
                        auto& out = outs[algo.name];
                        out << algo.name << ',' << type << ',' << n << ',' << rep << ','
                            << r.time_ms << ',' << r.cmp << ',' << r.assign << ',' << r.calls
                            << ',' << r.max_depth << ",1\n";
                        out.flush();  // Giữ các dòng đã đo nếu bị ngắt giữa chừng.
                        if (!out) throw std::runtime_error("Loi ghi CSV");
                        done[algo.name].insert(key);
                        ++added;
                        std::cout << "OK " << algo.name << ' ' << type << " n=" << n
                                  << " rep=" << rep << " time_ms=" << r.time_ms
                                  << " cmp=" << r.cmp << " depth=" << r.max_depth << '\n';
                    }
                }
            }
        }
        std::cout << "DONE: them " << added << " dong, da co " << reused
                  << " dong. File: " << (out_dir / "raw_QS2.csv").string() << ", raw_QS3.csv, raw_QS6.csv\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "ERROR: " << e.what() << '\n';
        return 1;
    }
}
