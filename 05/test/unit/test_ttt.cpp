#include "ttt.hpp"
#include <catch2/catch_test_macros.hpp>
#include <algorithm>
#include <sstream>
#include <iostream>
#include <stdexcept>
#include <string_view>
namespace {
struct Expected { std::string_view board; int score; int move; };
const Expected cases[] = {
#include "positions.inc"
};
struct Capture {
    std::ostringstream out, err;
    std::streambuf* old_out = std::cout.rdbuf(out.rdbuf());
    std::streambuf* old_err = std::cerr.rdbuf(err.rdbuf());
    ~Capture() { std::cout.rdbuf(old_out); std::cerr.rdbuf(old_err); }
};
}
TEST_CASE("all reachable boards have optimal deterministic decisions", "[ttt]") {
    Capture capture;
    std::size_t count = 0;
    for (const auto& item : cases) {
        if (item.score == -2) continue;
        CAPTURE(item.board);
        ttt::Board board{};
        std::copy(item.board.begin(), item.board.end(), board.begin());
        const auto original = board;
        const auto result = ttt::analyze(board);
        REQUIRE(board == original);
        REQUIRE(result.score == item.score);
        if (item.move < 0) REQUIRE_FALSE(result.move.has_value());
        else {
            REQUIRE(result.move.has_value());
            REQUIRE(*result.move == static_cast<std::size_t>(item.move));
        }
        ++count;
    }
    REQUIRE(count == 5478);
    REQUIRE(capture.out.str().empty());
    REQUIRE(capture.err.str().empty());
}
TEST_CASE("all unreachable boards are rejected", "[ttt][validation]") {
    Capture capture;
    std::size_t count = 0;
    for (const auto& item : cases) {
        if (item.score != -2) continue;
        CAPTURE(item.board);
        ttt::Board board{};
        std::copy(item.board.begin(), item.board.end(), board.begin());
        const auto original = board;
        REQUIRE_THROWS_AS(ttt::analyze(board), std::invalid_argument);
        REQUIRE(board == original);
        ++count;
    }
    REQUIRE(count == 14205);
    REQUIRE(capture.out.str().empty());
    REQUIRE(capture.err.str().empty());
}
TEST_CASE("invalid cell bytes are rejected at every position", "[ttt][validation]") {
    Capture capture;
    for (std::size_t i = 0; i < 9; ++i) {
        for (char bad : {'x', 'o', ' ', '\t', '\n', '\0', '1', '#'}) {
            ttt::Board board; board.fill('.'); board[i] = bad;
            REQUIRE_THROWS_AS(ttt::analyze(board), std::invalid_argument);
        }
    }
    REQUIRE(capture.out.str().empty());
    REQUIRE(capture.err.str().empty());
}
