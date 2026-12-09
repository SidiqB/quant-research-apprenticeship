#pragma once
#include <cmath>
#include <stdexcept>
#include <vector>

// Cash is the residual weight, not a separately charged instrument.
inline double traded_weight(const std::vector<double>& before,
                            const std::vector<double>& after) {
    if (before.empty() || before.size() != after.size())
        throw std::invalid_argument("matching nonempty portfolios required");
    double old_total = 0, new_total = 0, traded = 0;
    for (std::size_t i = 0; i < before.size(); ++i) {
        const double old = before[i], next = after[i];
        if (!std::isfinite(old) || !std::isfinite(next) || old < 0 || next < 0 ||
            old > 1 || next > 1) throw std::invalid_argument("invalid weight");
        old_total += old;
        new_total += next;
        traded += std::abs(next - old);
    }
    if (old_total > 1.0 + 1e-12 || new_total > 1.0 + 1e-12)
        throw std::invalid_argument("long-only unlevered portfolios required");
    return traded;
}
inline double cost_fraction(const std::vector<double>& before,
                            const std::vector<double>& after, double basis_points) {
    if (!std::isfinite(basis_points) || basis_points < 0 || basis_points > 10000)
        throw std::invalid_argument("cost must be between 0 and 10000 bps");
    return traded_weight(before, after) * (basis_points / 10000.0);
}
