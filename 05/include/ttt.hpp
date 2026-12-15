#ifndef TTT_HPP
#define TTT_HPP

#include <array>
#include <cstddef>
#include <optional>

namespace ttt {

using Board = std::array<char, 9>;

struct Analysis {
    int score;
    std::optional<std::size_t> move;
};

Analysis analyze(const Board& board);

}

#endif