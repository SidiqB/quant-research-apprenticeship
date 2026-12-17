#include "variance.hpp"
#include <iomanip>
#include <iostream>
#include <stdexcept>

int main() {
    OnlineVariance low, high;
    low.add(1); low.add(3);
    high.add(9); high.add(11);
    const double incorrect = (low.sample_variance() + high.sample_variance()) / 2;
    low.merge(high);
    // Independent squared deviations about the full-data mean of 6:
    // (25 + 9 + 9 + 25) / (4 - 1).
    const double expected = 68.0 / 3.0;
    if (std::abs(low.sample_variance() - expected) > 1e-12 || incorrect != 2)
        throw std::runtime_error("batch merge disagrees with direct deviations");
    std::cout << std::fixed << std::setprecision(6)
              << "incorrect average of batch variances: " << incorrect << '\n'
              << "combined sample variance: " << low.sample_variance() << '\n';
}
