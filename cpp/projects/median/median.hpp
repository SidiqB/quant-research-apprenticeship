#pragma once
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

// Copy by value: sorting must not reorder the caller's observations.
inline double median(std::vector<double> values) {
    if (values.empty()) throw std::invalid_argument("median needs observations");
    for (double x : values)
        if (!std::isfinite(x) || std::abs(x) > 1e100)
            throw std::invalid_argument("observations must be finite with magnitude <= 1e100");
    std::sort(values.begin(), values.end());
    const auto middle = values.size() / 2;
    if (values.size() % 2) return values[middle];
    return (values[middle - 1] + values[middle]) / 2.0;
}
