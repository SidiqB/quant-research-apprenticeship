#ifdef NDEBUG
#error "Tests require assertions"
#endif
#include "variance.hpp"
#include <cassert>
#include <initializer_list>
#include <limits>
int main() {
    OnlineVariance empty;
    bool rejected = false;
    try { (void) empty.sample_variance(); }
    catch (const std::logic_error&) { rejected = true; }
    assert(rejected);
    rejected = false;
    try { (void) empty.population_variance(); }
    catch (const std::logic_error&) { rejected = true; }
    assert(rejected);
    OnlineVariance singleton;
    singleton.add(9);
    assert(singleton.population_variance() == 0);
    OnlineVariance ordinary, shifted, constant;
    for (double x : {1.0, 2.0, 3.0, 4.0, 5.0}) {
        ordinary.add(x); shifted.add(1e12 + x); constant.add(7);
    }
    assert(std::abs(ordinary.sample_variance() - 2.5) < 1e-12);
    assert(std::abs(shifted.sample_variance() - 2.5) < 1e-12);
    assert(constant.sample_variance() == 0);
    assert(std::abs(ordinary.population_variance() - 2.0) < 1e-12);
    for (double bad : {std::numeric_limits<double>::quiet_NaN(),
                       std::numeric_limits<double>::infinity(), 1e101}) {
        rejected = false;
        try { ordinary.add(bad); }
        catch (const std::invalid_argument&) { rejected = true; }
        assert(rejected);
    }
    assert(ordinary.sample_variance() == 2.5);
}
