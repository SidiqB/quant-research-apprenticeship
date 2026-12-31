#include "variance.hpp"
#include <iomanip>
#include <iostream>
#include <string>
int main(int argc, char**) {
    try {
        if (argc != 1) throw std::invalid_argument("read values from stdin; arguments are not accepted");
        OnlineVariance state;
        std::string token;
        while (std::cin >> token) {
            std::size_t consumed = 0;
            const double x = std::stod(token, &consumed);
            if (consumed != token.size()) throw std::invalid_argument("invalid token");
            state.add(x);
        }
        if (std::cin.bad()) throw std::runtime_error("input read failed");
        // Compute both before output, so insufficient data emits no partial result.
        const double sample = state.sample_variance();
        const double population = state.population_variance();
        std::cout << std::setprecision(17) << "sample " << sample
                  << "\npopulation " << population << '\n';
        std::cout.flush();
        if (!std::cout) throw std::runtime_error("output write failed");
    } catch (const std::exception& error) {
        std::cerr << "variance: " << error.what() << '\n';
        return 2;
    }
}
