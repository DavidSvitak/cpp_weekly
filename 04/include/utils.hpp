#ifndef UTILS_HPP
#define UTILS_HPP

#include <vector>

namespace walk {

int* validate_argument(char* argv[]);

bool is_valid_state(const std::vector<double>& state, double tolerance = 1e-12);

bool is_valid_endpoints(const std::vector<double>& current, const std::vector<double>& next);


}

#endif // UTILS_HPP