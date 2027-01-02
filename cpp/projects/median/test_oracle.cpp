#ifdef NDEBUG
#error Tests require assertions
#endif
#include "median.hpp"
#include <array>
#include <cassert>
#include <random>

int main() {
    std::mt19937 rng(20270102);
    for (int trial = 0; trial < 1000; ++trial) {
        const int n = 1 + trial % 100;
        std::array<int, 21> counts{};
        std::vector<double> values;
        for (int i = 0; i < n; ++i) {
            const auto bucket = rng() % counts.size();
            ++counts[bucket];
            values.push_back(static_cast<double>(bucket) - 10.0);
        }
        // Independent rank lookup in a fixed histogram; no sorting.
        auto rank = [&](int position) {
            int seen = 0;
            for (int bucket = 0; bucket < 21; ++bucket) {
                seen += counts[bucket];
                if (seen > position) return static_cast<double>(bucket - 10);
            }
            throw std::runtime_error("rank outside histogram");
        };
        const double expected = (rank((n - 1) / 2) + rank(n / 2)) / 2;
        assert(median(values) == expected);
        std::reverse(values.begin(), values.end());
        assert(median(values) == expected);
        for (double& value : values) value = 2 * value + 3;
        assert(median(values) == 2 * expected + 3);
    }
}
