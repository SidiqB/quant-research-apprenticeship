#ifdef NDEBUG
#error "Tests require assertions"
#endif
#include "variance.hpp"
#include <cassert>
#include <cstdint>
#include <random>

int main() {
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
            const double tolerance = 1e-10 * std::fmax(1.0, expected);
            assert(std::abs(stream.sample_variance() - expected) <= tolerance);
            assert(std::abs(scaled.sample_variance() / 64 - expected) <= tolerance);
        }
    }
}
