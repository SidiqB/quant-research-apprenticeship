#ifdef NDEBUG
#error "These tests require assertions; remove -DNDEBUG from test compiler flags."
#endif

#include "lagged_mean.hpp"
#include <cassert>
#include <random>
#include <vector>
#include <limits>

int main() {
    std::mt19937 random(20261205);
    for (std::size_t window : {1u, 2u, 7u, 31u}) {
        LaggedMean actual(window);
        std::vector<double> history;
        for (std::size_t t = 0; t < 1000; ++t) {
            const double current = 1.0 + random() % 1000000;
            // Invalid inputs must not advance the observation window.
            for (double invalid : {0.0, -1.0, 1e13,
                    std::numeric_limits<double>::infinity()}) {
                bool rejected = false;
                try { actual.observe(invalid); }
                catch (const std::invalid_argument&) { rejected = true; }
                assert(rejected);
            }
            const auto result = actual.observe(current);
            assert(result.has_value() == (t >= window));
            if (result) {
                // Independent long-double sum over explicit preceding indices.
                long double sum = 0;
                for (std::size_t j = t - window; j < t; ++j) sum += history[j];
                const double expected = static_cast<double>(sum / window);
                assert(std::abs(*result - expected) <= 1e-12 * expected);
            }
            history.push_back(current);
        }
    }
}
