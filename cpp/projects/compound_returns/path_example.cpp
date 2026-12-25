#include "returns.hpp"
#include "../drawdown/drawdown.hpp"
#include <iostream>

// Include starting wealth: losses in the first period must count.
double path_drawdown(const std::vector<double>& returns) {
    DrawdownAccumulator drawdown;
    double wealth = 1.0;
    drawdown.add(wealth);
    for (double r : returns) {
        wealth *= 1.0 + r;
        drawdown.add(wealth);
    }
    return drawdown.value();
}

int main() {
    const std::vector<double> alternating{0.25, -0.20, 0.25, -0.20};
    const std::vector<double> clustered{0.25, 0.25, -0.20, -0.20};
    const double first = compound_return(alternating);
    const double second = compound_return(clustered);
    const double first_drawdown = path_drawdown(alternating);
    const double second_drawdown = path_drawdown(clustered);
    // Runtime checks remain active even in builds defining NDEBUG.
    if (std::abs(first) > 1e-12 || std::abs(second) > 1e-12 ||
        std::abs(first_drawdown - 0.20) > 1e-12 ||
        std::abs(second_drawdown - 0.36) > 1e-12 ||
        std::abs(path_drawdown({-0.20, 0.25}) - 0.20) > 1e-12)
        throw std::runtime_error("return-path example failed");
    std::cout << "alternating: total=" << first << " drawdown=" << first_drawdown
              << "\nclustered: total=" << second << " drawdown=" << second_drawdown << '\n';
}
