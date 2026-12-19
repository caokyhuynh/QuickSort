// TV2 - Các hàm ghi bước minh họa cho QS2, QS3, QS6 (C++17), theo tools/frame.h.
// Mỗi hàm chạy thuật toán trên mảng nhỏ (n <= 30) và ghi một Frame sau mỗi bước:
// chọn chốt, so sánh, hoán đổi, kết thúc phân hoạch.
// Thứ tự phân hoạch giống hệt src/qs2.cpp, src/qs3.cpp, src/qs6.cpp (không dùng bộ đếm).
//
// Quy ước trường Frame {a, lo, hi, pivot, i, j, note}:
//   QS2, QS3 (Lomuto): pivot = vị trí chốt (a[hi] sau khi đưa chốt về cuối),
//                      i = ranh giới vùng <= chốt (biến boundary), j = phần tử đang xét.
//   QS6 (3 nhánh):     pivot = vị trí phần tử đang xét (current), i = lt, j = gt
//                      để viewer tô ba vùng: [lo, lt) < chốt, [lt, current) = chốt, (gt, hi] > chốt.
//                      Giá trị chốt ghi trong note.
//   -1 nghĩa là không đánh dấu.
// Mã được soạn với sự hỗ trợ của Claude (Anthropic); TV2 đọc, chạy và ghi nguồn vào TLTK.
#include "frame.h"

#include <random>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {
using std::to_string;
const std::size_t MAX_FRAME_N = 30;

void check_size(const std::vector<int>& a) {
    if (a.size() > MAX_FRAME_N)
        throw std::invalid_argument("frames: mảng minh họa tối đa 30 phần tử");
}

std::string range_text(int lo, int hi) {
    return "[" + to_string(lo) + ", " + to_string(hi) + "]";
}

// ---------- Phân hoạch Lomuto dùng chung cho QS2 và QS3 ----------
// Giả thiết chốt đã nằm ở a[hi]. Trả về vị trí cuối cùng của chốt.
int lomuto_frames(std::vector<int>& a, int lo, int hi, std::vector<Frame>& steps) {
    const int pivot = a[hi];
    int boundary = lo - 1;
    for (int current = lo; current < hi; ++current) {
        if (a[current] <= pivot) {
            ++boundary;
            steps.push_back({a, lo, hi, hi, boundary, current,
                             "a[" + to_string(current) + "] = " + to_string(a[current]) +
                             " ≤ chốt " + to_string(pivot) + ": tăng i lên " + to_string(boundary) +
                             ", đổi a[i] với a[j]."});
            std::swap(a[boundary], a[current]);
            steps.push_back({a, lo, hi, hi, boundary, current, "Đã đổi chỗ. Vùng " +
                             range_text(lo, boundary) + " gồm các số ≤ chốt."});
        } else {
            steps.push_back({a, lo, hi, hi, boundary, current,
                             "a[" + to_string(current) + "] = " + to_string(a[current]) +
                             " > chốt " + to_string(pivot) + ": giữ nguyên, xét phần tử kế."});
        }
    }
    std::swap(a[boundary + 1], a[hi]);
    steps.push_back({a, lo, hi, boundary + 1, -1, -1,
                     "Đưa chốt về vị trí " + to_string(boundary + 1) + ". Bên trái ≤ " +
                     to_string(pivot) + ", bên phải > " + to_string(pivot) + "."});
    return boundary + 1;
}

// ---------- QS2: chốt ngẫu nhiên ----------
void qs2_rec(std::vector<int>& a, int lo, int hi, std::mt19937& rng, std::vector<Frame>& steps) {
    if (lo >= hi) return;
    // Giống qs2.cpp: chọn đều một chỉ số trong [lo, hi] rồi đổi về a[hi].
    std::uniform_int_distribution<int> distribution(lo, hi);
    const int chosen = distribution(rng);
    steps.push_back({a, lo, hi, chosen, -1, -1,
                     "Đoạn " + range_text(lo, hi) + ": chọn ngẫu nhiên chỉ số " + to_string(chosen) +
                     " (giá trị " + to_string(a[chosen]) + ") làm chốt."});
    std::swap(a[chosen], a[hi]);
    steps.push_back({a, lo, hi, hi, lo - 1, -1,
                     "Đưa chốt " + to_string(a[hi]) + " về cuối đoạn (vị trí " + to_string(hi) +
                     "), bắt đầu phân hoạch Lomuto."});
    const int p = lomuto_frames(a, lo, hi, steps);
    qs2_rec(a, lo, p - 1, rng, steps);
    qs2_rec(a, p + 1, hi, rng, steps);
}

// ---------- QS3: median-of-three ----------
int median_index(const std::vector<int>& a, int lo, int mid, int hi) {
    // Cùng nhánh so sánh với qs3.cpp.
    if (a[lo] < a[mid]) {
        if (a[mid] < a[hi]) return mid;
        if (a[lo] < a[hi]) return hi;
        return lo;
    }
    if (a[lo] < a[hi]) return lo;
    if (a[mid] < a[hi]) return hi;
    return mid;
}

void qs3_rec(std::vector<int>& a, int lo, int hi, std::vector<Frame>& steps) {
    if (lo >= hi) return;
    const int mid = lo + (hi - lo) / 2;
    const int chosen = median_index(a, lo, mid, hi);
    steps.push_back({a, lo, hi, chosen, lo, hi,
                     "Đoạn " + range_text(lo, hi) + ": xét a[lo]=" + to_string(a[lo]) + ", a[mid]=" +
                     to_string(a[mid]) + ", a[hi]=" + to_string(a[hi]) + "; trung vị ở vị trí " +
                     to_string(chosen) + "."});
    std::swap(a[chosen], a[hi]);
    steps.push_back({a, lo, hi, hi, lo - 1, -1,
                     "Đưa trung vị " + to_string(a[hi]) + " về cuối đoạn, bắt đầu phân hoạch Lomuto."});
    const int p = lomuto_frames(a, lo, hi, steps);
    qs3_rec(a, lo, p - 1, steps);
    qs3_rec(a, p + 1, hi, steps);
}

// ---------- QS6: phân hoạch 3 nhánh (Dijkstra) ----------
void qs6_rec(std::vector<int>& a, int lo, int hi, std::vector<Frame>& steps) {
    if (lo >= hi) return;
    const int pivot = a[lo + (hi - lo) / 2];
    int less = lo, current = lo, greater = hi;
    const std::string pv = to_string(pivot);
    steps.push_back({a, lo, hi, current, less, greater,
                     "Đoạn " + range_text(lo, hi) + ": chốt = a[mid] = " + pv +
                     ". lt = " + to_string(less) + ", gt = " + to_string(greater) + "."});
    while (current <= greater) {
        const int value = a[current];
        if (value < pivot) {
            std::swap(a[less], a[current]);
            ++less;
            ++current;
            steps.push_back({a, lo, hi, current, less, greater,
                             to_string(value) + " < " + pv + ": đổi vào vùng nhỏ hơn, tăng lt và cur."});
        } else if (value > pivot) {
            std::swap(a[current], a[greater]);
            --greater;
            steps.push_back({a, lo, hi, current, less, greater,
                             to_string(value) + " > " + pv + ": đổi ra cuối, giảm gt; giá trị mới ở cur xét lại."});
        } else {
            ++current;
            steps.push_back({a, lo, hi, current, less, greater,
                             to_string(value) + " = " + pv + ": giữ ở vùng bằng, tăng cur."});
        }
    }
    steps.push_back({a, lo, hi, -1, less, greater,
                     "Xong phân hoạch: " + range_text(lo, less - 1) + " < " + pv + ", " +
                     range_text(less, greater) + " = " + pv + ", " + range_text(greater + 1, hi) +
                     " > " + pv + ". Vùng bằng không cần đệ quy."});
    qs6_rec(a, lo, less - 1, steps);
    qs6_rec(a, greater + 1, hi, steps);
}

std::vector<Frame> start(const std::vector<int>& a, const std::string& name) {
    const int hi = static_cast<int>(a.size()) - 1;
    return {{a, 0, hi, -1, -1, -1, name + ": mảng ban đầu. Nhấn → để xem từng bước."}};
}

void finish(std::vector<Frame>& steps, const std::vector<int>& a) {
    steps.push_back({a, 0, static_cast<int>(a.size()) - 1, -1, -1, -1, "Đã sắp xếp tăng dần."});
}
}  // namespace

std::vector<Frame> frames_qs2(std::vector<int> a) {
    check_size(a);
    auto steps = start(a, "QS2 chốt ngẫu nhiên");
    std::mt19937 rng(0);  // seed = 0 (rep 0), giống lượt đo đầu tiên của QS2.
    qs2_rec(a, 0, static_cast<int>(a.size()) - 1, rng, steps);
    finish(steps, a);
    return steps;
}

std::vector<Frame> frames_qs3(std::vector<int> a) {
    check_size(a);
    auto steps = start(a, "QS3 median-of-three");
    qs3_rec(a, 0, static_cast<int>(a.size()) - 1, steps);
    finish(steps, a);
    return steps;
}

std::vector<Frame> frames_qs6(std::vector<int> a) {
    check_size(a);
    auto steps = start(a, "QS6 phân hoạch 3 nhánh");
    qs6_rec(a, 0, static_cast<int>(a.size()) - 1, steps);
    finish(steps, a);
    return steps;
}
