#ifdef NDEBUG
#error "Tests require assertions"
#endif
#include "returns.hpp"
#include <algorithm>
#include <cassert>
#include <random>

int main() {
    std::mt19937 rng(20261224);
    for (int trial = 0; trial < 1000; ++trial) {
        std::vector<double> returns;
        long double wealth = 1;
        for (int i = 0; i < 50; ++i) {
            // Moderate returns keep the direct-product reference well conditioned.
            const double r = (static_cast<int>(rng() % 2001) - 1000) / 100000.0;
            returns.push_back(r);
            wealth *= 1.0L + static_cast<long double>(r);
        }
        const double expected = static_cast<double>(wealth - 1);
        assert(std::abs(compound_return(returns) - expected) < 1e-12);
        std::reverse(returns.begin(), returns.end());
        assert(std::abs(compound_return(returns) - expected) < 1e-12);
        // A zero-return observation is a multiplicative identity.
        returns.insert(returns.begin() + 25, 0);
        assert(std::abs(compound_return(returns) - expected) < 1e-12);
    }
    // Ruin wins over prior intermediate growth, while all input is validated.
    std::vector<double> ruined(1000, 10);
    ruined.push_back(-1);
    assert(compound_return(ruined) == -1);
}
