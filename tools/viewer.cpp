// g++ -std=c++17 -O2 tools/viewer.cpp -o viewer.exe
#include "frame.h"
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <thread>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#include <conio.h>
#else
#include <poll.h>
#include <termios.h>
#include <unistd.h>
#endif

namespace {
using Clock = std::chrono::steady_clock;

// Ví dụ phân hoạch Lomuto. Ghi lại từng bước để có thể quay lui.
void record(std::vector<int>& a, int lo, int hi, std::vector<Frame>& steps) {
    if (lo >= hi) return;
    const int pivot = a[hi];
    int i = lo;
    steps.push_back({a, lo, hi, hi, i, -1, "Chọn chốt cuối đoạn = " + std::to_string(pivot)});
    for (int j = lo; j < hi; ++j) {
        if (a[j] <= pivot) {
            steps.push_back({a, lo, hi, hi, i, j, "a[j] ≤ chốt. Đưa a[j] về vùng trái."});
            if (i != j) {
                std::swap(a[i], a[j]);
                steps.push_back({a, lo, hi, hi, i, j, "Đã đổi chỗ a[i] và a[j]."});
            }
            ++i;
        } else {
            steps.push_back({a, lo, hi, hi, i, j, "a[j] > chốt. Tiếp tục xét phần tử kế."});
        }
    }
    std::swap(a[i], a[hi]);
    steps.push_back({a, lo, hi, i, -1, -1, "Chốt đã đúng vị trí " + std::to_string(i) + "."});
    record(a, lo, i - 1, steps);
    record(a, i + 1, hi, steps);
}

struct Terminal {
#ifdef _WIN32
    UINT oldPage = GetConsoleOutputCP();
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD oldMode = 0;
    bool color = GetConsoleMode(output, &oldMode) &&
                 SetConsoleMode(output, oldMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    Terminal() { SetConsoleOutputCP(CP_UTF8); }
    ~Terminal() {
        if (color) SetConsoleMode(output, oldMode);
        SetConsoleOutputCP(oldPage);
    }
#else
    termios original{};
    bool color = isatty(STDOUT_FILENO);
    bool changed = false;
    Terminal() {
        if (tcgetattr(STDIN_FILENO, &original) == 0) {
            auto mode = original;
            mode.c_lflag &= ~(ICANON | ECHO);
            changed = tcsetattr(STDIN_FILENO, TCSANOW, &mode) == 0;
        }
    }
    ~Terminal() {
        if (changed) tcsetattr(STDIN_FILENO, TCSANOW, &original);
    }
#endif
};

int readKey() {
#ifdef _WIN32
    if (!_kbhit()) return 0;
    int c = _getch();
    if (c == 0 || c == 224) {
        int arrow = _getch();
        if (arrow == 75) return 'a';
        if (arrow == 77) return 'd';
        return 0;
    }
#else
    pollfd input{STDIN_FILENO, POLLIN, 0};
    if (poll(&input, 1, 0) <= 0) return 0;
    unsigned char c;
    if (read(STDIN_FILENO, &c, 1) != 1) return 'q';
    if (c == 27 && poll(&input, 1, 30) > 0) {
        if (read(STDIN_FILENO, &c, 1) != 1 || c != '[') return 0;
        if (poll(&input, 1, 30) <= 0 || read(STDIN_FILENO, &c, 1) != 1) return 0;
        if (c == 'D') return 'a';
        if (c == 'C') return 'd';
        return 0;
    }
#endif
    return c;
}

void draw(const std::vector<Frame>& steps, std::size_t index, bool playing, bool color) {
    const Frame& f = steps[index];
    if (color) std::cout << "\033[2J\033[H";
    std::cout << "QUICKSORT   /   Lomuto     Bước " << index + 1 << " / " << steps.size()
              << (playing ? "     Đang chạy" : "     Tạm dừng") << "\n\n";
    std::cout << "   Vị trí    Giá trị     Mảng hiện tại\n";
    const auto bounds = std::minmax_element(f.a.begin(), f.a.end());
    const long long low = f.a.empty() ? 0 : std::min(0, *bounds.first);
    const long long span = f.a.empty() ? 1 : std::max(1LL, *bounds.second - low);
    for (int k = 0; k < static_cast<int>(f.a.size()); ++k) {
        std::string mark;
        if (k == f.pivot) mark += '*';
        if (k == f.i) mark += 'i';
        if (k == f.j) mark += 'j';
        int tone = (k >= f.lo && k <= f.hi) ? 96 : 90;
        if (k == f.i || k == f.j) tone = 93;
        if (k == f.pivot) tone = 91;
        if (color) std::cout << "\033[" << tone << 'm';
        const int width = 1 + 32 * (f.a[k] - low) / span;
        std::cout << std::setw(3) << mark << std::setw(5) << k << std::setw(12)
                  << f.a[k] << "     " << std::string(width, '#') << '\n';
    }
    if (color) std::cout << "\033[0m";
    std::cout << "\n" << f.note << "\n\n* Chốt    i Vị trí nhận    j Phần tử đang xét\n"
              << "← Lùi    → Tiếp    Space Chạy / Dừng    R Từ đầu    Q Thoát\n" << std::flush;
}
}

int main() {
    std::vector<int> a{4, 1, 6, 2, 5, 3};
    std::vector<Frame> steps{{a, 0, 5, -1, -1, -1, "Nhấn Space để chạy hoặc → để xem từng bước."}};
    record(a, 0, static_cast<int>(a.size()) - 1, steps);
    steps.push_back({a, 0, 5, -1, -1, -1, "Đã sắp xếp tăng dần. Nhấn R để xem lại."});
    Terminal terminal;
    std::size_t index = 0;
    bool playing = false;
    const auto interval = std::chrono::milliseconds(850);
    auto next = Clock::now();
    draw(steps, index, playing, terminal.color);
    while (true) {
        const int key = readKey();
        if (key == 'q' || key == 'Q' || key == 27) break;
        if (key == ' ') {
            if (index + 1 == steps.size()) index = 0;
            playing = !playing;
            next = Clock::now() + interval;
        } else if (key == 'r' || key == 'R') {
            index = 0;
            playing = false;
        } else if (key == 'a' || key == 'A') {
            if (index > 0) --index;
            playing = false;
        } else if (key == 'd' || key == 'D' || key == 13 || key == 10 ||
                   (playing && Clock::now() >= next)) {
            if (index + 1 < steps.size()) ++index;
            if (key != 0 || index + 1 == steps.size()) playing = false;
            next = Clock::now() + interval;
        } else {
            std::this_thread::sleep_for(std::chrono::milliseconds(20));
            continue;
        }
        draw(steps, index, playing, terminal.color);
    }
    return 0;
}
