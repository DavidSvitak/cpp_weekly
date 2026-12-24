#ifndef BOARD_HPP
#define BOARD_HPP

#include "ttt.hpp"

#include <array>
#include <vector>
#include <optional>

namespace ttt {
using Board = std::array<char, 9>;

struct RecursionStep {
    Board board;
    int score;
};

std::optional<Board> parse_board(char* input); 

int check_win(const Board& board);

int check_win(const Board& board, char player);

RecursionStep minmax(const RecursionStep& recursion_step);

}
#endif // BOARD_HPP