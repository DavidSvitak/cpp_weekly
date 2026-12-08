#include "walk.hpp"
#include "utils.hpp"

#include <stdexcept>
#include <algorithm>

namespace walk {

std::vector<double> evolve(
    std::span<const double> initial,
    std::size_t steps) 
{
    if (initial.size() > 102 || initial.size() < 2) {
        throw std::invalid_argument("");
    }
    if (steps > 10000) {
        throw std::invalid_argument("");
    }
    std::vector<double> current(initial.begin(), initial.end());
    if (!is_valid_state(current)) {
        throw std::invalid_argument("");
    }
    if (steps == 0) {
        return current;
    }
    if (initial.size() == 2) {
        return current;
    }
    
    std::vector<double> next(current.size(), 0.0);
    
    if (initial.size() == 3) {
        next[0] += current[0] + 0.5 * current[1];
        next[1] += 0;
        next[2] += current[2] + 0.5 * current[1];
        return next;
    }

    for (std::size_t step = 0; step < steps; ++step) {
        next[0] += current[0] + 0.5 * current[1];
        next[1] += 0.5 * current[2];
        next[next.size() - 1] += current[current.size() - 1] + 0.5 * current[current.size() - 2];
        next[next.size() - 2] += 0.5 * current[current.size() - 3];
        for (std::size_t i = 2; i < current.size() - 2; ++i) {
            next[i] += 0.5 * current[i - 1] + 0.5 * current[i + 1];
        }
        if (!is_valid_state(next)) {
            throw std::runtime_error("");
        }
        if (!is_valid_endpoints(current, next)) {
            throw std::runtime_error("");
        }
        current = next;
        std::fill(next.begin(), next.end(), 0.0);
    }

    return current;
}

}