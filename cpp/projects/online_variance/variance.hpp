#pragma once
#include <cmath>
#include <cstddef>
#include <stdexcept>

class OnlineVariance {
    std::size_t count_ = 0;
    double mean_ = 0, m2_ = 0;
public:
    void add(double x) {
        if (!std::isfinite(x) || std::abs(x) > 1e100)
            throw std::invalid_argument("finite observation within +/-1e100 required");
        if (count_ == 1000000000)
            throw std::length_error("observation limit reached");
        ++count_;
        const double delta = x - mean_;
        mean_ += delta / static_cast<double>(count_);
        m2_ += delta * (x - mean_);
    }
    double sample_variance() const {
        if (count_ < 2) throw std::logic_error("at least two observations required");
        return m2_ / static_cast<double>(count_ - 1);
    }
};
