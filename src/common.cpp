#include "common.h"

Result run(const std::string& algo_id, std::vector<int> a, unsigned seed) {
    struct Entry { const char* id; SortFunction sort; };
    const Entry algorithms[] = {
        {"QS1", sort_QS1}, {"QS2", sort_QS2}, {"QS3", sort_QS3},
        {"QS4", sort_QS4}, {"QS5", sort_QS5}, {"QS6", sort_QS6}
    };
    for (const auto& algorithm : algorithms) {
        if (algo_id == algorithm.id) return run(algorithm.sort, a, seed);
    }
    throw std::invalid_argument("Chua ho tro thuat toan: " + algo_id);
}
