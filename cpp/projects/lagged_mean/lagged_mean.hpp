#pragma once
#include <cmath>
#include <cstddef>
#include <deque>
#include <optional>
#include <stdexcept>

// Return the previous window's mean before incorporating the new observation.
class LaggedMean {
    std::size_t window_;
    std::deque<double> history_;
public:
    explicit LaggedMean(std::size_t window) : window_(window) {
        if (!window) throw std::invalid_argument("window must be positive");
    }
    std::optional<double> observe(double value) {
        if (!std::isfinite(value) || value <= 0 || value > 1e12)
            throw std::invalid_argument("observation must be in (0, 1e12]");
        std::optional<double> result;
        if (history_.size() == window_) {
            double mean = 0.0;
            std::size_t n = 0;
            for (double x : history_) mean += (x - mean) / ++n;
            result = mean;
        }
        history_.push_back(value);
        if (history_.size() > window_) history_.pop_front();
        return result;
    }
};
