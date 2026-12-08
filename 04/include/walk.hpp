#ifndef WALK_HPP
#define WALK_HPP

#include <cstddef>
#include <span>
#include <vector>

namespace walk {

std::vector<double> evolve(
    std::span<const double> initial,
    std::size_t steps);

}

#endif