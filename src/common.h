#ifndef QUICKSORT_COMMON_H
#define QUICKSORT_COMMON_H

#include <algorithm>
#include <chrono>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

struct Result {
    double time_ms = 0;
    long long cmp = 0;
    long long assign = 0;
    long long calls = 0;
    int max_depth = 0;
    bool ok = false;
};

namespace measurement {
struct Counters {
    bool enabled = false;
    long long cmp = 0;
    long long assign = 0;
    long long calls = 0;
    int depth = 0;
    int max_depth = 0;
};

// C++17 inline tránh lỗi nhiều định nghĩa khi include ở nhiều file.
// Mỗi thread có bộ đếm riêng.
inline thread_local Counters counters;

class RestoreCounters {
    Counters saved = counters;
public:
    RestoreCounters() = default;
    RestoreCounters(const RestoreCounters&) = delete;
    RestoreCounters& operator=(const RestoreCounters&) = delete;
    ~RestoreCounters() { counters = saved; }
};
}

inline bool LT(int a, int b) {
    if (measurement::counters.enabled) ++measurement::counters.cmp;
    return a < b;
}
inline bool LE(int a, int b) {
    if (measurement::counters.enabled) ++measurement::counters.cmp;
    return a <= b;
}
inline bool GT(int a, int b) {
    if (measurement::counters.enabled) ++measurement::counters.cmp;
    return a > b;
}
inline bool GE(int a, int b) {
    if (measurement::counters.enabled) ++measurement::counters.cmp;
    return a >= b;
}
inline void SWAP(int& a, int& b) {
    // Theo quy chuẩn, kể cả đổi một ô với chính nó vẫn tính 3 phép gán.
    if (measurement::counters.enabled) measurement::counters.assign += 3;
    int temporary = a;
    a = b;
    b = temporary;
}
inline void SET(int& destination, int value) {
    if (measurement::counters.enabled) ++measurement::counters.assign;
    destination = value;
}

class Scope {
    bool counted = measurement::counters.enabled;
public:
    Scope() {
        if (counted) {
            auto& counters = measurement::counters;
            ++counters.calls;
            ++counters.depth;
            counters.max_depth = std::max(counters.max_depth, counters.depth);
        }
    }
    ~Scope() {
        if (counted) --measurement::counters.depth;
    }
    Scope(const Scope&) = delete;
    Scope& operator=(const Scope&) = delete;
};

inline int last_index(const std::vector<int>& a) {
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max())) {
        throw std::length_error("Mang qua lon cho chi so int");
    }
    return static_cast<int>(a.size()) - 1;
}

using SortFunction = void (*)(std::vector<int>&, unsigned);
void sort_QS1(std::vector<int>& a, unsigned seed);
void sort_QS2(std::vector<int>& a, unsigned seed);
void sort_QS3(std::vector<int>& a, unsigned seed);
void sort_QS4(std::vector<int>& a, unsigned seed);
void sort_QS5(std::vector<int>& a, unsigned seed);
void sort_QS6(std::vector<int>& a, unsigned seed);

// TV3 có thể truyền sort_MS hoặc sort_HS vào overload này khi đã viết xong.
inline Result run(SortFunction sort_function, const std::vector<int>& input,
                  unsigned seed) {
    if (!sort_function) throw std::invalid_argument("Ham sap xep rong");
    measurement::RestoreCounters restore;
    auto& counters = measurement::counters;
    counters = {};

    std::vector<int> expected = input;
    std::sort(expected.begin(), expected.end());
    std::vector<int> counted = input;
    counters.enabled = true;
    sort_function(counted, seed);

    Result result;
    result.cmp = counters.cmp;
    result.assign = counters.assign;
    result.calls = counters.calls;
    result.max_depth = counters.max_depth;
    result.ok = counted == expected;
    counters.enabled = false;

    const int repetitions = input.size() <= 4000 ? 20 : 1;
    double total_ms = 0;
    for (int repetition = 0; repetition < repetitions; ++repetition) {
        // Sao chép trước khi bấm giờ. Mỗi lượt dùng lại đầu vào và seed gốc.
        std::vector<int> timed = input;
        const auto start = std::chrono::steady_clock::now();
        sort_function(timed, seed);
        const auto finish = std::chrono::steady_clock::now();
        total_ms += std::chrono::duration<double, std::milli>(finish - start).count();
        const bool correct = timed == expected;
        result.ok = result.ok && correct;
    }
    result.time_ms = total_ms / repetitions;
    return result;
}

Result run(const std::string& algo_id, std::vector<int> a, unsigned seed);

#endif
