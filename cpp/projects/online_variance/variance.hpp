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
    // Combine disjoint batches; empty batches are identities.
    void merge(const OnlineVariance& other) {
        if (other.count_ == 0) return;
        if (other.count_ > 1000000000 - count_)
            throw std::length_error("observation limit reached");
        if (count_ == 0) { *this = other; return; }
        const std::size_t combined = count_ + other.count_;
        const double delta = other.mean_ - mean_;
        const double ratio = static_cast<double>(other.count_) / combined;
        const double combined_m2 = m2_ + other.m2_ +
            delta * delta * (static_cast<double>(count_) * ratio);
        mean_ += delta * ratio;
        m2_ = combined_m2;
        count_ = combined;
    }
    double population_variance() const {
        if (count_ == 0) throw std::logic_error("at least one observation required");
        return m2_ / static_cast<double>(count_);
    }
    double sample_variance() const {
        if (count_ < 2) throw std::logic_error("at least two observations required");
        return m2_ / static_cast<double>(count_ - 1);
    }
};
