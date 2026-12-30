#include "returns.hpp"
#include <iomanip>
#include <iostream>
#include <string>

int main(int argc, char**) {
    try {
        if (argc != 1) throw std::invalid_argument("read returns from stdin; arguments are not accepted");
        std::vector<double> returns;
        std::string token;
        while (std::cin >> token) {
            std::size_t consumed = 0;
            const double value = std::stod(token, &consumed);
            if (consumed != token.size()) throw std::invalid_argument("invalid token");
            returns.push_back(value);
        }
        if (std::cin.bad()) throw std::runtime_error("input read failed");
        const double result = compound_return(returns);
        std::cout << std::setprecision(17) << result << '\n';
        std::cout.flush();
        if (!std::cout) throw std::runtime_error("output write failed");
    } catch (const std::exception& error) {
        std::cerr << "compound-return: " << error.what() << '\n';
        return 2;
    }
}
