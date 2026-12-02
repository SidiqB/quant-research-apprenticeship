#pragma once
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

// Stores only a running peak and worst loss, independent of history length.
class DrawdownAccumulator {
    double peak_ = 0.0;
    double worst_ = 0.0;
public:
    void add(double value) {
        if (!std::isfinite(value) || value <= 0.0)
            throw std::invalid_argument("wealth must be finite and positive");
        peak_ = std::max(peak_, value);
        worst_ = std::max(worst_, (peak_ - value) / peak_);
    }
    double value() const {
        if (peak_ == 0.0) throw std::invalid_argument("wealth must not be empty");
        return worst_;
    }
};

// Positive marked portfolio wealth; result is a fraction in [0, 1].
inline double maximum_drawdown(const std::vector<double>& wealth) {
    DrawdownAccumulator result;
    for (double value : wealth) result.add(value);
    return result.value();
}
