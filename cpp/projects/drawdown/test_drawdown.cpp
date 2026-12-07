#ifdef NDEBUG
#error "These tests require assertions; remove -DNDEBUG from test compiler flags."
#endif

#include "drawdown.hpp"
#include <cassert>
#include <limits>

int main() {
    DrawdownAccumulator stream;
    bool empty_rejected = false;
    try { (void) stream.value(); }
    catch (const std::invalid_argument&) { empty_rejected = true; }
    assert(empty_rejected);
    stream.add(100.0);
    stream.add(80.0);
    const double before = stream.value();
    try { stream.add(-1.0); assert(false); }
    catch (const std::invalid_argument&) {}
    assert(stream.value() == before);
    stream.add(120.0);
    stream.add(60.0);
    assert(stream.value() == 0.5);

    // Adjacent large values expose cancellation in 1 - value / peak.
    const double peak = 3.0;
    const double below = std::nextafter(peak, 0.0);
    const double expected = (peak - below) / peak;
    assert(std::abs(maximum_drawdown({peak, below}) / expected - 1.0) < 1e-12);

    assert(maximum_drawdown({100.0}) == 0.0);
    assert(maximum_drawdown({100.0, 120.0, 150.0}) == 0.0);
    assert(std::abs(maximum_drawdown({100.0, 80.0, 120.0, 60.0, 130.0}) - 0.5) < 1e-12);
    assert(std::abs(maximum_drawdown({100.0, 90.0, 80.0}) - 0.2) < 1e-12);
    // Subtracting ordered positive wealth cannot overflow.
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
