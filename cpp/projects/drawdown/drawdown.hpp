#pragma once
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

// Positive marked portfolio wealth; result is a fraction in [0, 1].
inline double maximum_drawdown(const std::vector<double>& wealth) {
    if (wealth.empty()) throw std::invalid_argument("wealth must not be empty");
    double peak = 0.0;
    double worst = 0.0;
    for (double value : wealth) {
        if (!std::isfinite(value) || value <= 0.0)
            throw std::invalid_argument("wealth must be finite and positive");
        peak = std::max(peak, value);
        worst = std::max(worst, (peak - value) / peak);
    }
    return worst;
}
