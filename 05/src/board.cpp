#include "board.hpp"

#include <vector>

namespace ttt {

std::optional<Board> parse_board(char* input) {
    Board board;
    std::size_t X_count;
    std::size_t O_count;
    std::size_t j = 0;
    for (std::size_t i = 0; input[i] != '\0'; i++) {
        if (i >= 9) { return {}; }
        if (input[i] == 'X') {
            board[i] = 'X';
            X_count++;
        } else if (input[i] == 'O') {
            board[i] = 'O';
            O_count++;
        } else if (input[i] == '.') {
            board[i] = '.';
        } else {
            return {};
        }
        j++;
    }
    if (j != 9) {return {};}
    if (O_count > X_count) {
        return {};
    } else if (X_count > O_count + 1) {
        return {};
    }
    return board;
}

}