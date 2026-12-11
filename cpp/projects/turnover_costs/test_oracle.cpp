#ifdef NDEBUG
#error "Tests require assertions"
#endif
#include "costs.hpp"
#include <algorithm>
#include <cassert>
#include <random>

int main() {
    std::mt19937 rng(20261211);
    for (int trial = 0; trial < 1000; ++trial) {
        // Integer holdings and residual cash make an independent notional oracle.
        const unsigned budget = 100000;
        unsigned old_left = budget, new_left = budget;
        unsigned traded = 0;
        std::vector<double> before, after;
        for (int asset = 0; asset < 8; ++asset) {
            const unsigned old = rng() % (old_left + 1);
            const unsigned next = rng() % (new_left + 1);
            old_left -= old; new_left -= next;
            traded += old > next ? old - next : next - old;
            before.push_back(static_cast<double>(old) / budget);
            after.push_back(static_cast<double>(next) / budget);
        }
        const double expected = static_cast<double>(traded) / budget;
        assert(std::abs(traded_weight(before, after) - expected) < 1e-12);
        assert(std::abs(cost_fraction(before, after, 25) - expected * .0025) < 1e-12);
        assert(std::abs(cost_fraction(before, after, 50) -
                        2 * cost_fraction(before, after, 25)) < 1e-12);
        std::reverse(before.begin(), before.end());
        std::reverse(after.begin(), after.end());
        assert(std::abs(traded_weight(before, after) - expected) < 1e-12);
    }
}
