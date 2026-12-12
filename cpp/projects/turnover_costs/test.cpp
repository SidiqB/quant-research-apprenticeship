#ifdef NDEBUG
#error "Tests require assertions"
#endif
#include "costs.hpp"
#include <cassert>
#include <limits>
int main() {
    // Naive summation can falsely reject a fully invested diversified portfolio.
    const std::vector<double> diversified(1000000, 1e-6);
    assert(traded_weight(diversified, diversified) == 0.0);

    assert(cost_fraction({0}, {1}, 10) == 0.001);
    assert(cost_fraction({1, 0}, {0, 1}, 10) == 0.002);
    assert(cost_fraction({0.5, 0.5}, {0.5, 0.5}, 10) == 0);
    assert(cost_fraction({1}, {0}, 0) == 0);
    assert(traded_weight({0.2, 0.3}, {0.4, 0.1}) ==
           traded_weight({0.4, 0.1}, {0.2, 0.3}));
    for (auto bad : std::vector<std::vector<double>>{{}, {-0.1}, {1.1},
            {std::numeric_limits<double>::quiet_NaN()}, {0.8, 0.8}}) {
        bool rejected = false;
        try { (void) cost_fraction(bad, bad, 10); }
        catch (const std::invalid_argument&) { rejected = true; }
        assert(rejected);
    }
    bool rejected = false;
    try { (void) cost_fraction({1}, {0, 1}, 10); }
    catch (const std::invalid_argument&) { rejected = true; }
    assert(rejected);
    rejected = false;
    try { (void) cost_fraction({1}, {0}, -1); }
    catch (const std::invalid_argument&) { rejected = true; }
    assert(rejected);
}
