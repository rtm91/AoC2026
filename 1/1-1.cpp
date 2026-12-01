#include <algorithm>
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <vector>

struct Row {
    int id;
    int count;
};

namespace {

bool more_frequent(const Row& a, const Row& b) {
    if (a.count != b.count) {
        return a.count > b.count;
    }
    return a.id < b.id;
}

}

int main() {

    std::ifstream IDfile("input.txt");

    std::unordered_map<int, int> counts;
    int value;
    while (IDfile >> value) {
        ++counts[value];
    }

    std::vector<Row> rows;
    rows.reserve(counts.size());
    for (const std::pair<const int, int>& entry : counts) {
        rows.push_back({entry.first, entry.second});
    }

    const std::size_t top_n = 3;
    if (rows.size() < top_n) {
        std::cerr << "need at least " << top_n << " distinct IDs, found "
                  << rows.size() << "\n";
        return 1;
    }

    std::partial_sort(rows.begin(), rows.begin() + top_n, rows.end(), more_frequent);

    int product = 1;
    for (std::size_t i = 0; i < top_n; ++i) {
        std::cout << rows[i].id << " " << rows[i].count << "\n";
        product *= rows[i].id;
    }
    std::cout << product << "\n";

    return 0;
}
