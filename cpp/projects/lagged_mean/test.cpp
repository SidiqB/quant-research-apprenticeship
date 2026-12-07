#ifdef NDEBUG
#error "These tests require assertions; remove -DNDEBUG from test compiler flags."
#endif

#include "lagged_mean.hpp"
#include <cassert>
#include <limits>
int main() {
    LaggedMean a(2), b(2);
    assert(!a.observe(10)); assert(!a.observe(20));
    assert(!b.observe(10)); assert(!b.observe(20));
    assert(*a.observe(30) == 15);
    assert(*b.observe(900) == 15); // current value cannot leak into its feature
    assert(*a.observe(40) == 25);
    bool rejected = false;
    try { a.observe(std::numeric_limits<double>::quiet_NaN()); }
    catch (const std::invalid_argument&) { rejected = true; }
    assert(rejected);
    assert(*a.observe(50) == 35); // rejection preserves history
    LaggedMean single(1);
    assert(!single.observe(7)); assert(*single.observe(99) == 7);
    rejected = false;
    try { LaggedMean invalid(0); }
    catch (const std::invalid_argument&) { rejected = true; }
    assert(rejected);
}
