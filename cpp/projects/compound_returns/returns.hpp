#pragma once
#include <cmath>
#include <stdexcept>
#include <vector>

// Fractional simple returns; empty history has zero total return.
inline double compound_return(const std::vector<double>& returns) {
    double log_growth = 0.0;
    bool ruined = false;
    for (double r : returns) {
        if (!std::isfinite(r) || r < -1.0 || r > 10.0)
            throw std::invalid_argument("return must be finite and in [-1,10]");
        if (r == -1.0) ruined = true;
        else log_growth += std::log1p(r);
    }
    if (ruined) return -1.0;
    const double result = std::expm1(log_growth);
    if (!std::isfinite(result)) throw std::overflow_error("compounded return overflow");
    return result;
}
