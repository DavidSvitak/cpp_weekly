#include "utils.hpp"

#include <cstddef>
#include <stdlib.h>
#include <stdexcept>
#include <cmath>

namespace walk {

int* validate_argument(char* argv[]) { // args are in the form of: <sites> <start> <steps>
    static int validated_args[3];
    for (std::size_t i = 1; i < 4; ++i) {
        if (argv[i] == nullptr || argv[i][0] == '\0') { // check for empty string
            return nullptr;
        }
        for (std::size_t j = 0; argv[i][j] != '\0'; j++) {
            const unsigned char u = static_cast<unsigned char>(argv[i][j]);
            if (u < '0' || u > '9') {
                return nullptr;
            }
        }
    }
    try{
        validated_args[0] = std::stoi(argv[1]);
        validated_args[1] = std::stoi(argv[2]);
        validated_args[2] = std::stoi(argv[3]);
    } catch (const std::out_of_range&) {
        return nullptr;
    } catch (const std::invalid_argument&) {
        return nullptr;
    }

    if (validated_args[0] < 2 || validated_args[0] > 101) { // sites in bounds [2,101]
        return nullptr;
    }

    if (validated_args[1] < 0 || validated_args[1] >= validated_args[0]) { // start in bounds [0,sites-1]
        return nullptr;
    }

    if (validated_args[2] < 0 || validated_args[2] > 10000) { // steps in bounds [0,10000]
        return nullptr;
    }

    return validated_args;
}

bool is_valid_state(const std::vector<double>& state, double tolerance) {
    double sum = 0.0;
    for (const auto& value : state) {
        if (value < 0.0) {
            return false; // Check if any value is negative
        }
        sum += value;
    }
    return std::abs(sum - 1.0) <= tolerance; // Check if the sum is approximately equal to 1
}

bool is_valid_endpoints(const std::vector<double>& current, const std::vector<double>& next) {
    if ((current[0] - next[0]) <= 0.0 && (current.back() - next.back()) <= 0.0) {
        return true; 
    } else {
        return false; 
    }
}

}