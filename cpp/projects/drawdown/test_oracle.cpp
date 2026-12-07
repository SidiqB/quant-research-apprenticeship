#ifdef NDEBUG
#error "These tests require assertions; remove -DNDEBUG from test compiler flags."
#endif

#include "drawdown.hpp"
#include <cassert>
#include <random>

// Independent quadratic oracle: compare every earlier peak candidate.
double oracle(const std::vector<double>& values) {
    double worst = 0.0;
    for (std::size_t end = 0; end < values.size(); ++end)
        for (std::size_t start = 0; start <= end; ++start)
            worst = std::max(worst, (values[start] - values[end]) / values[start]);
    return worst;
}
int main() {
    std::mt19937 rng(20261127);
    for (int trial = 0; trial < 1000; ++trial) {
        std::vector<double> values;
        for (unsigned i = 0, n = 1 + rng() % 64; i < n; ++i)
            values.push_back(1.0 + rng() % 10000);
        const double result = maximum_drawdown(values);
        assert(std::abs(result - oracle(values)) < 1e-12);
        // Currency-unit changes must not change percentage drawdown.
        auto scaled = values;
        for (double& value : scaled) value *= 8.0;
        assert(std::abs(result - maximum_drawdown(scaled)) < 1e-12);
        // Extending a history cannot erase an earlier loss.
        values.push_back(20000.0);
        assert(maximum_drawdown(values) >= result);
    }
}
