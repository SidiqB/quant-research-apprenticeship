#include "drawdown.hpp"
#include <iomanip>
#include <iostream>
#include <string>

int main() {
    try {
        std::vector<double> wealth;
        std::string token;
        while (std::cin >> token) {
            std::size_t consumed = 0;
            const double value = std::stod(token, &consumed);
            if (consumed != token.size()) throw std::invalid_argument("invalid token");
            wealth.push_back(value);
        }
        if (std::cin.bad()) throw std::runtime_error("input read failed");
        const double result = maximum_drawdown(wealth);
        std::cout << std::setprecision(17) << result << '\n';
    } catch (const std::exception& error) {
        std::cerr << "drawdown: " << error.what() << '\n';
        return 2;
    }
}
