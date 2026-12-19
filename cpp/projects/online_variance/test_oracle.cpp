#ifdef NDEBUG
#error "Tests require assertions"
#endif
#include "variance.hpp"
#include <cassert>
#include <cstdint>
#include <random>

int main() {
    // Exercise every partition of a fixed batch against the sequential result.
    for (int split = 0; split <= 20; ++split) {
        OnlineVariance left, right, whole;
        for (int i = 0; i < 20; ++i) {
            const double x = i * i - 50.0;
            whole.add(x);
            (i < split ? left : right).add(x);
        }
        left.merge(right);
        assert(std::abs(left.sample_variance() - whole.sample_variance()) < 1e-9);
    }
    OnlineVariance doubled;
    doubled.add(1); doubled.add(3);
    doubled.merge(doubled); // Equivalent to the multiset 1,3,1,3.
    assert(std::abs(doubled.sample_variance() - 4.0 / 3.0) < 1e-12);
    OnlineVariance at_limit;
    at_limit.add(1);
    for (int i = 0; i < 29; ++i) at_limit.merge(at_limit);
    bool rejected = false;
    try { at_limit.merge(at_limit); }
    catch (const std::length_error&) { rejected = true; }
    assert(rejected && at_limit.sample_variance() == 0);
    std::mt19937 rng(20261215);
    for (int trial = 0; trial < 100; ++trial) {
        OnlineVariance stream, scaled;
        std::int64_t sum = 0, squares = 0;
        for (std::int64_t n = 1; n <= 200; ++n) {
            const std::int64_t x = static_cast<int>(rng() % 2001) - 1000;
            sum += x; squares += x * x;
            stream.add(static_cast<double>(x));
            scaled.add(static_cast<double>(x) * 8);
            if (n == 1) {
                bool rejected = false;
                try { (void) stream.sample_variance(); }
                catch (const std::logic_error&) { rejected = true; }
                assert(rejected);
                continue;
            }
            // Exact bounded integer numerator; unlike the online recurrence.
            const std::int64_t numerator = n * squares - sum * sum;
            const double expected = static_cast<double>(numerator) / (n * (n - 1));
            const double expected_population = static_cast<double>(numerator) / (n * n);
            assert(std::abs(stream.population_variance() - expected_population) <=
                   1e-10 * std::fmax(1.0, expected_population));
            const double tolerance = 1e-10 * std::fmax(1.0, expected);
            assert(std::abs(stream.sample_variance() - expected) <= tolerance);
            assert(std::abs(scaled.sample_variance() / 64 - expected) <= tolerance);
        }
    }
}
