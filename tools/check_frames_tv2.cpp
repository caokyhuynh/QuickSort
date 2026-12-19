// TV2 - Kiểm tra và in thử các hàm frames_qs2, frames_qs3, frames_qs6 (C++17).
// Không cần viewer của TV3. Hai chế độ:
//   check_frames_tv2                    -> kiểm tra tự động 3000 mảng ngẫu nhiên
//   check_frames_tv2 QS6 4 1 6 2 5 3     -> in từng bước của một mảng (để xem hoặc chụp màn hình)
// Mã được soạn với sự hỗ trợ của Claude (Anthropic); TV2 đọc, chạy và ghi nguồn vào TLTK.
#include "frame.h"

#include <algorithm>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif

namespace {
using FrameFunction = std::vector<Frame> (*)(std::vector<int>);
struct Entry { const char* id; FrameFunction fn; };
const Entry ENTRIES[] = {{"QS2", frames_qs2}, {"QS3", frames_qs3}, {"QS6", frames_qs6}};

void require(bool condition, const std::string& message) {
    if (!condition) throw std::runtime_error(message);
}

// Kiểm tra: frame đầu là mảng gốc, frame cuối đã sắp xếp, mọi frame giữ nguyên
// tập giá trị (chỉ hoán vị), chỉ số nằm trong [-1, n-1], lo <= hi trong đoạn đang xét.
void check_one(const Entry& e, const std::vector<int>& input) {
    const auto steps = e.fn(input);
    const int n = static_cast<int>(input.size());
    std::vector<int> sorted = input;
    std::sort(sorted.begin(), sorted.end());
    require(!steps.empty(), std::string(e.id) + ": khong co frame");
    require(steps.front().a == input, std::string(e.id) + ": frame dau khac mang goc");
    require(steps.back().a == sorted, std::string(e.id) + ": frame cuoi chua sap xep");
    for (const auto& f : steps) {
        std::vector<int> copy = f.a;
        std::sort(copy.begin(), copy.end());
        require(copy == sorted, std::string(e.id) + ": frame lam mat/them gia tri");
        for (int idx : {f.pivot, f.i, f.j})
            require(idx >= -1 && idx <= n, std::string(e.id) + ": chi so ngoai pham vi");
        if (n > 0) require(f.lo >= 0 && f.hi <= n - 1, std::string(e.id) + ": lo/hi sai");
        require(!f.note.empty(), std::string(e.id) + ": thieu note");
    }
}

void print_steps(const Entry& e, const std::vector<int>& a) {
    const auto steps = e.fn(a);
    for (std::size_t k = 0; k < steps.size(); ++k) {
        const Frame& f = steps[k];
        std::cout << "Buoc " << k + 1 << "/" << steps.size() << "  lo=" << f.lo << " hi=" << f.hi
                  << " pivot=" << f.pivot << " i=" << f.i << " j=" << f.j << "\n  [";
        for (std::size_t t = 0; t < f.a.size(); ++t) std::cout << (t ? " " : "") << f.a[t];
        std::cout << "]\n  " << f.note << "\n";
    }
}
}  // namespace

int main(int argc, char** argv) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    try {
        if (argc >= 2) {
            const std::string id = argv[1];
            std::vector<int> a;
            for (int k = 2; k < argc; ++k) a.push_back(std::stoi(argv[k]));
            if (a.empty()) a = {4, 1, 6, 2, 5, 3, 5, 1};
            for (const auto& e : ENTRIES)
                if (id == e.id) { print_steps(e, a); return 0; }
            throw std::invalid_argument("Chon QS2, QS3 hoac QS6");
        }
        std::mt19937 rng(2026);
        int tested = 0;
        for (const auto& e : ENTRIES) {
            // Trường hợp biên: rỗng, 1 phần tử, toàn bằng nhau, đã sắp, sắp ngược.
            check_one(e, {});
            check_one(e, {7});
            check_one(e, std::vector<int>(30, 5));
            std::vector<int> up(30), down(30);
            for (int k = 0; k < 30; ++k) { up[k] = k; down[k] = 30 - k; }
            check_one(e, up);
            check_one(e, down);
            for (int t = 0; t < 1000; ++t) {
                std::vector<int> a(rng() % 31);
                const int range = t % 2 ? 100 : 4;  // Nửa số mảng có nhiều giá trị trùng.
                for (int& x : a) x = static_cast<int>(rng() % range);
                check_one(e, a);
                ++tested;
            }
            std::cout << e.id << ": PASS 1000 mang ngau nhien + 5 truong hop bien\n";
        }
        bool rejected = false;
        try { frames_qs2(std::vector<int>(31, 1)); } catch (const std::invalid_argument&) { rejected = true; }
        require(rejected, "khong chan mang > 30 phan tu");
        std::cout << "PASS tat ca (" << tested << " mang)\n";
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "FAIL: " << ex.what() << '\n';
        return 1;
    }
}
