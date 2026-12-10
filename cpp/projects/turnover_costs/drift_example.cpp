#include "costs.hpp"
#include <iomanip>
#include <iostream>
#include <stdexcept>

int main() {
    // Initial holdings: 50 currency units in each of two assets.
    // First asset gains 50%, second stays flat: holdings become 75 and 50.
    const double wealth = 125.0;
    const std::vector<double> current{75.0 / wealth, 50.0 / wealth};
    const std::vector<double> target{0.5, 0.5};
    const double notional = wealth * traded_weight(current, target);
    const double fee = wealth * cost_fraction(current, target, 10);
    // Independent holdings calculation: sell 12.5 and buy 12.5.
    const double holdings_notional = std::abs(62.5 - 75.0) + std::abs(62.5 - 50.0);
    if (std::abs(notional - holdings_notional) > 1e-12 ||
        std::abs(fee - 0.025) > 1e-12)
        throw std::runtime_error("holdings and weights disagree");
    const double stale_fee = wealth * cost_fraction(target, target, 10);
    std::cout << std::fixed << std::setprecision(3)
              << "pre-trade wealth: " << wealth << '\n'
              << "traded notional: " << notional << '\n'
              << "estimated fee: " << fee << '\n'
              << "incorrect stale-weight fee: " << stale_fee << '\n';
}
