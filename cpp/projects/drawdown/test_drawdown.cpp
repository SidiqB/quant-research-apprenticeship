#include "drawdown.hpp"
#include <cassert>
#include <limits>

int main() {
    assert(maximum_drawdown({100.0}) == 0.0);
    assert(maximum_drawdown({100.0, 120.0, 150.0}) == 0.0);
    assert(std::abs(maximum_drawdown({100.0, 80.0, 120.0, 60.0, 130.0}) - 0.5) < 1e-12);
    assert(std::abs(maximum_drawdown({100.0, 90.0, 80.0}) - 0.2) < 1e-12);
    // Division before subtraction avoids overflow for extreme finite wealth.
    assert(maximum_drawdown({1e308, 5e307}) == 0.5);
    for (const auto& invalid : std::vector<std::vector<double>>{
             {}, {0.0}, {-1.0}, {100.0, 0.0},
             {std::numeric_limits<double>::infinity()},
             {std::numeric_limits<double>::quiet_NaN()}}) {
        bool rejected = false;
        try { (void) maximum_drawdown(invalid); }
        catch (const std::invalid_argument&) { rejected = true; }
        assert(rejected);
    }
}
