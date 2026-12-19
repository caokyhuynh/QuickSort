#pragma once
#include <string>
#include <vector>

// Chỉ số từ 0. lo và hi là hai đầu đoạn đang xét. -1 nghĩa là không đánh dấu.
struct Frame {
    std::vector<int> a;
    int lo, hi, pivot, i, j;
    std::string note;
};

// Mỗi hàm trả về các bước trên mảng nhỏ (tối đa 30 số).
std::vector<Frame> frames_qs1(std::vector<int> a);
std::vector<Frame> frames_qs2(std::vector<int> a);
std::vector<Frame> frames_qs3(std::vector<int> a);
std::vector<Frame> frames_qs4(std::vector<int> a);
std::vector<Frame> frames_qs5(std::vector<int> a);
std::vector<Frame> frames_qs6(std::vector<int> a);
std::vector<Frame> frames_ms(std::vector<int> a);
std::vector<Frame> frames_hs(std::vector<int> a);
