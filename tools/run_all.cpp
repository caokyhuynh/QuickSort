// g++ -std=c++17 -O2 tools/run_all.cpp src/qs1.cpp src/qs2.cpp src/qs3.cpp src/qs4.cpp src/qs5.cpp src/qs6.cpp src/ms.cpp src/hs.cpp -o run_all
#include "../src/common.h"
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>

namespace fs = std::filesystem;
void sort_MS(std::vector<int>&, unsigned);
void sort_HS(std::vector<int>&, unsigned);

struct Algorithm {
    std::string id;
    SortFunction sort;
};

const Algorithm algorithms[] = {
    {"QS1", sort_QS1}, {"QS2", sort_QS2}, {"QS3", sort_QS3},
    {"QS4", sort_QS4}, {"QS5", sort_QS5}, {"QS6", sort_QS6},
    {"MS", sort_MS}, {"HS", sort_HS}
};

std::vector<int> readInput(const fs::path& file, int n) {
    std::ifstream input(file);
    int size;
    if (!input) throw std::runtime_error("Khong mo duoc " + file.string());
    if (!(input >> size) || size != n)
        throw std::runtime_error("Sai kich thuoc: " + file.string());
    std::vector<int> a(n);
    for (int& value : a) {
        if (!(input >> value)) throw std::runtime_error("Thieu hoac sai so: " + file.string());
    }
    std::string extra;
    if (input >> extra) throw std::runtime_error("Du du lieu: " + file.string());
    return a;
}

int main(int argc, char** argv) try {
    if (argc != 4) {
        std::cerr << "Cach dung: run_all <thu_muc_data> <thu_muc_moi> <n_lon_nhat>\n";
        return 1;
    }
    const fs::path data = argv[1], output = argv[2];
    const int sizes[] = {1000, 2000, 4000, 8000, 16000, 32000, 64000, 128000};
    int limit = 0;
    for (int n : sizes) {
        if (std::to_string(n) == argv[3]) limit = n;
    }
    if (!limit) throw std::invalid_argument("Chon 1000, 2000, 4000, ..., 128000");
    if (!fs::is_directory(data)) throw std::runtime_error("Khong tim thay thu muc data");
    // Chỉ công bố cả bộ CSV khi đã kiểm tra xong tất cả các lượt.
    const fs::path temp = output.string() + ".partial";
    if (fs::exists(output) || !fs::create_directories(temp))
        throw std::runtime_error("Thu muc da ton tai, hay chon ten ket qua moi");
    try {
        const char* header = "algo,datatype,n,rep,time_ms,cmp,assign,calls,max_depth,ok\n";
        std::ofstream all(temp / "raw_ALL.csv");
        all.exceptions(std::ios::failbit | std::ios::badbit);
        all << header;
        int rows = 0;
        for (const auto& algorithm : algorithms) {
            std::ofstream raw(temp / ("raw_" + algorithm.id + ".csv"));
            raw.exceptions(std::ios::failbit | std::ios::badbit);
            raw << header;
            for (std::string type : {"random", "sorted", "reversed", "dup"}) {
                for (int n : sizes) {
                    if (n > limit) break;
                    for (int rep = 0; rep < 5; ++rep) {
                        const std::string name = type + "_" + std::to_string(n) + "_" +
                                                 std::to_string(rep) + ".txt";
                        const auto a = readInput(data / name, n);
                        const Result r = run(algorithm.sort, a, rep);
                        if (!r.ok) throw std::runtime_error(algorithm.id + " sai ket qua: " + name);
                        for (auto* out : {&raw, &all}) {
                            *out << algorithm.id << ',' << type << ',' << n << ',' << rep
                                 << ',' << std::setprecision(12) << r.time_ms << ',' << r.cmp
                                 << ',' << r.assign << ',' << r.calls << ',' << r.max_depth
                                 << ",true\n";
                        }
                        ++rows;
                    }
                }
            }
            raw.close();
            std::cout << algorithm.id << " OK\n";
        }
        all.close();
        fs::rename(temp, output);
        std::cout << "PASS: " << rows << " rows in " << (output / "raw_ALL.csv") << '\n';
    } catch (...) {
        std::error_code error;
        fs::remove_all(temp, error);
        throw;
    }
    return 0;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
