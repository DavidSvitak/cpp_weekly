#ifndef BOARD_HPP
#define BOARD_HPP

#include "ttt.hpp"

#include <array>
#include <optional>

namespace ttt {
using Board = std::array<char, 9>;

std::optional<Board> parse_board(char* input); 

int check_win(const Board& board);

int check_win(const Board& board, char player);



}
#endif // BOARD_HPP