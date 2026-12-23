#ifdef NDEBUG
#error "Tests require assertions"
#endif
#include "returns.hpp"
#include <cassert>
#include <limits>
int main() {
    assert(compound_return({}) == 0);
    assert(std::abs(compound_return({0.1, -0.1}) + 0.01) < 1e-14);
    assert(std::abs(compound_return({1.0, -0.5})) < 1e-14);
    assert(std::abs(compound_return({1e-18}) / 1e-18 - 1) < 1e-14);
    assert(compound_return({-1, 10}) == -1);
    for (auto bad : std::vector<std::vector<double>>{{-1.1}, {11},
            {-1, std::numeric_limits<double>::quiet_NaN()}}) {
        bool rejected = false;
        try { (void) compound_return(bad); }
        catch (const std::invalid_argument&) { rejected = true; }
        assert(rejected);
    }
    bool overflow = false;
    try { (void) compound_return(std::vector<double>(1000, 10)); }
    catch (const std::overflow_error&) { overflow = true; }
    assert(overflow);
}
