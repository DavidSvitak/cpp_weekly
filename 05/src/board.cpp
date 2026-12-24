#include "board.hpp"

#include <vector>
#include <math.h>

namespace ttt {

std::optional<Board> parse_board(char* input) {
    Board board;
    std::size_t X_count = 0;
    std::size_t O_count = 0;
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
    if (O_count > X_count) { // check for valid number of characters
        return {};
    } else if (X_count > O_count + 1) {
        return {};
    }

    if (X_count == O_count // check if O moved after X have won
        && check_win(board, 'X') == 1) { return {}; }
    if (X_count == O_count + 1 // check if X moved after O have won
        && check_win(board, 'O') == 1) { return {};}

    return board;
}

int check_win(const Board& board) {
    /*
    Possible reuslts:
    - 0 the game continues and no one won
    - -1 the guy who just moved won
    - -2 the game is a draw -> no more space on the board
    */
    char just_moved;
    std::size_t X_count = 0;
    std::size_t O_count = 0;

    for (std::size_t i = 0; i < 9; i++) {
        if (board[i] == 'X') { X_count++; }
        else if (board[i] == 'O') { O_count++; }
        else {} // this should never happen
    }

    if (X_count == O_count) { just_moved = 'O'; }
    else { just_moved = 'X'; }

    if (X_count < 3) { return 0; }

    // check rows
    for (std::size_t i = 0; i < 9; i+=3) {
        if (board[i] == just_moved
            && board[i+1] == just_moved
            && board[i+2] == just_moved) { return -1; }
    }

    // check columns
    for (std::size_t i = 0; i < 3; i++) {
        if (board[i] == just_moved
            && board[i+3] == just_moved
            && board[i+6] == just_moved) { return -1; }
    }

    // check diagonals
    if (board[0] == just_moved
            && board[4] == just_moved
            && board[8] == just_moved) { return -1; }

    if (board[2] == just_moved
            && board[4] == just_moved
            && board[6] == just_moved) { return -1; }
    
    if (X_count + O_count == 9) { return -2; }

    return 0;
}

int check_win(const Board& board, char player) {
    /*
    This functions only checks for the win of a specific player
    
    Possible results:
    - 0 if the player has not won
    - 1 if the player has won
    - -1 if the board is full and it is still draw
    */
    std::size_t X_count = 0;
    std::size_t O_count = 0;

    for (std::size_t i = 0; i < 9; i++) {
        if (board[i] == 'X') { X_count++; }
        else if (board[i] == 'O') { O_count++; }
        else {} // this should never happen
    }

    for (std::size_t i = 0; i < 9; i+=3) {
        if (board[i] == player
            && board[i+1] == player
            && board[i+2] == player) { return 1; }
    }

    // check columns
    for (std::size_t i = 0; i < 3; i++) {
        if (board[i] == player
            && board[i+3] == player
            && board[i+6] == player) { return 1; }
    }

    // check diagonals
    if (board[0] == player
            && board[4] == player
            && board[8] == player) { return 1; }

    if (board[2] == player
            && board[4] == player
            && board[6] == player) { return 1; }

    if (X_count + O_count == 9) { return -1; }
    
    return 0;
}


RecursionStep minmax(const RecursionStep& recursion_step) {
    /*
    Recursive step for searching the minmax tree. Before making 
    a step check the win for one side. Assume that the position is 
    legal and allways check for the of the player that just moved
    */
    RecursionStep result;
    
    
    
}




}