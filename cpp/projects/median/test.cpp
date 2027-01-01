#ifdef NDEBUG
#error Tests require assertions
#endif
#include "median.hpp"
#include <cassert>
#include <limits>
int main() {
    const std::vector<double> input{9, 1, 3};
    assert(median(input) == 3);
    assert(input.front() == 9);
    assert(median({1, 2, 100, 200}) == 51);
    assert(median({-4, -2, 2, 4}) == 0);
    assert(median({7}) == 7);
    assert(median({2, 2, 2, 8}) == 2);
    assert(median({1e100, 1e100}) == 1e100);
    for (const auto& values : std::vector<std::vector<double>>{
             {}, {1, std::numeric_limits<double>::quiet_NaN()},
             {std::numeric_limits<double>::infinity()}, {1e101}}) {
        bool rejected = false;
        try { (void)median(values); }
        catch (const std::invalid_argument&) { rejected = true; }
        assert(rejected);
    }
}
