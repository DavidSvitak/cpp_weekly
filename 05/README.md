# 05 — Perfect-play tic-tac-toe adviser

**Time:** 120–240 minutes. **Language:** C++20.

## Objective and concepts

Build a small game-AI engine that recommends an optimal move for any legal tic-tac-toe position. Input plumbing is only one nine-character command-line argument; the core task is searching possible futures.

Practise two ideas:

1. Fixed-size value types with `std::array`: copying a board gives an independent value, unlike assigning a Python list to another variable.
2. Recursive minimax search: evaluate a move assuming the opponent also chooses optimally.

The supplied result uses `std::optional<std::size_t>`: it either holds a move index or has no value (`std::nullopt`). Think of Python's `int | None`. You can test `has_value()` before reading the contained value. No previous exercise is required. No extra production dependency is needed; Catch2 v3.7.1 is already pinned by the repository.

## Rules and mathematical background

The board has nine cells in row-major order:

| | Column 0 | Column 1 | Column 2 |
|---|---:|---:|---:|
| Row 0 | 0 | 1 | 2 |
| Row 1 | 3 | 4 | 5 |
| Row 2 | 6 | 7 | 8 |

X moves first. Players alternate, putting their mark in an empty cell. Three identical marks in a row, column, or either diagonal win. Play **stops immediately on a win**, or on a full board with no winner (a draw).

An optimal player prefers a guaranteed win over a draw, and a draw over a forced loss. Both players are optimal. The score is from the perspective of the player whose turn comes next: `1` for a forced win, `0` for a draw, `-1` for a forced loss. Determine this player from counts: equal counts means X; one more X means O.

For an already finished winning board, that hypothetical next player has lost: score `-1`, with no move. A finished drawn board has score `0`, with no move. This convention applies even though no further turn is actually played.

All moves with the same eventual outcome are tied. Choose the **smallest cell index** among optimal moves. Do not prefer a quicker win, a slower loss, the centre, or a corner when scores tie. In particular, the empty board has score `0` and recommended move `0`.

A game tree is finite: every child has one fewer empty cell. Minimax means choosing the best eventual outcome while allowing the opponent to choose their best reply. Be careful about whose perspective a score represents. Recursion is sufficient for nine cells; caching is optional.

## Public interface and files to implement

The supplied public header is `05/include/ttt.hpp`:

```cpp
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
```

Implement only `05/src/ttt.cpp` and `05/src/main.cpp`. Additional private helpers are allowed. The archive intentionally does not contain these production sources, and configuration will fail until you create them.

## CLI and input format

Executable: `ttt_best_move`.

```bash
./build/ttt_best_move 'XX.OO....'
```

Exactly one argument represents the nine cells. Each byte must be uppercase ASCII `X`, uppercase ASCII `O`, or `.` for an empty cell. No trimming, separators, or case conversion. `.........` means an empty board; an empty argument `''` is invalid. No files or standard input are read. Input data for CLI cases is entirely in the arguments listed below.

## Numbered requirements — authoritative contract

1. **Argument count:** require exactly one argument. Otherwise return `1`, write nothing to stdout, and write exactly `Usage: ttt_best_move <board>\n` to stderr. This check takes precedence over all board checks.
2. **CLI validation:** require exactly nine allowed ASCII bytes and a reachable board. On any failure return `1`, leave stdout empty, and write exactly `Error: invalid board\n` to stderr. Emit one line even if several rules fail.
3. **Reachability:** a board is legal if at least one sequence of legal moves from the empty board produces it, without playing after the first win. This is existential: do not reject a legal final board merely because some other ordering of its marks would be illegal. Reject impossible counts, simultaneous X/O wins, and winners inconsistent with the counts. A final move may complete two winning lines for the same player; that is legal if a legal history exists.
4. **Library validation:** `ttt::analyze()` independently validates every cell and reachability, including terminal positions. For invalid input throw `std::invalid_argument`; the exception message is unrestricted. Print nothing. The CLI may catch this exception and translate it into requirement 2's diagnostic. The fixed-size library input has no short/long-board case; those are CLI errors.
5. **Terminal results:** return `{score, no move}` for a finished board, using the score convention above. Never recommend a move after a win, even if empty cells remain.
6. **Optimal decision:** on a valid unfinished board return the optimal outcome and an empty cell achieving it, taking all legal opponent replies into account. Use the same rule for X and O. Do not change the supplied board or retain a reference to it. Repeated calls on different boards must be independent.
7. **Tie-breaking:** select the lowest numeric index among all moves with the optimal outcome, including positions where every move loses. Depth is not part of the score.
8. **Implementation scope:** calculate decisions with game-tree search; do not copy, read, or embed the supplied expected-position table in production code. No random play, hard-coded opening book, external chess/game engine, or input files. O(9) recursion depth and ordinary board copies are sufficient; optional caching is allowed. No wall-clock performance threshold is graded.
9. **Success output:** return `0`, leave stderr empty, and print exactly two lines: `score S\nmove M\n`. S is `-1`, `0`, or `1` (no leading plus); M is the decimal cell index `0`–`8`, or lowercase `none`. Exactly one ASCII space follows each keyword, with no trailing spaces, headers, or extra blank lines.
10. **Bytes and numerics:** every output line, including the last and all diagnostics, ends with a newline. Empty streams contain zero bytes. ZIP fixtures use UTF-8/ASCII and LF; the repository helper normalizes CRLF to LF for platform portability, but performs no other whitespace normalization. Scores and indices are integers: comparisons are exact, with no tolerance. Allocation/system-resource failures are outside the contract.

Example stdout for `XX.OO....`:

```text
score 1
move 2
```

The final `2` is followed by LF. Stderr is empty.

| Exit code | Meaning |
|---:|---|
| 0 | Valid board analysed, including terminal boards |
| 1 | Invalid argument count or board |

## Setup and repository changes

Extract `exercise05-tests.zip` from the repository root:

```bash
unzip /path/to/exercise05-tests.zip -d .
mkdir -p 05/src
```

The archive contains `05/` plus `05-ROOT-ADDITIONS.md`. It does not replace existing root files. Apply the two edits in that document: append `add_subdirectory(05)` to the root CMake file and add the supplied README table row. The document also supplies a clarification for the root README's CSV-specific test description.

Implement the two production sources. Then, from the repository root:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DCPP_WEEKLY_WARNINGS_AS_ERRORS=ON
cmake --build build
./build/ttt_best_move 'XX.OO....'
ctest --test-dir build -R '^05[.]' --output-on-failure
ctest --test-dir build -R '^05[.]' -L unit --output-on-failure
ctest --test-dir build -R '^05[.]' -L e2e --output-on-failure
./build/05/test/ttt_unit_tests '[validation]'
```

These are single-configuration paths. For a multi-configuration generator, add `--config Debug` to the build, `-C Debug` to CTest, and use the relevant `Debug/` executable paths. With `BUILD_TESTING=OFF`, only the production library/program are built.

Commit all extracted exercise files with your implementation. A fresh clone uses the committed test files directly. **No fixture generation command is needed, and CMake never generates fixtures.**

## Test materials and coverage

There are **3 Catch2 tests and 20 CLI tests**. The first unit test checks all 5,478 reachable boards, exact score and exact recommended move, input preservation, and silence. The second rejects all 14,205 remaining nine-cell boards over the alphabet `.XO`. Together these enumerate the finite 3^9 board space. The third checks invalid cell bytes at every position.

`test/unit/positions.inc` contains literal test records only: board string, score, move. Score `-2` marks an invalid board (it is never a public result); move `-1` denotes no move. The production library must not depend on this file. The tests implement no game solver.

The table includes forced losses, forced blocks, forks, both players to move, all eight winning lines, full boards, one empty cell, multiple optimal moves, and legal double-line wins. All nonterminal states, including early positions with many possible continuations, are covered. This exhausts the specified nine-cell alphabet, not arbitrary CLI byte strings, platforms, resource conditions, or every conceivable implementation defect.

| Requirement | Verification |
|---|---|
| 1 | no_args, extra |
| 2 | short, long, lowercase, space, symbol, empty_token, bad_counts, both_win, after_win |
| 3–4 | exhaustive invalid-board test; invalid-byte test; valid-board table includes legal double wins |
| 5 | every reachable terminal board; x_terminal, o_terminal, draw |
| 6 | all reachable boards: exact optimal score/move, caller unchanged, no library output |
| 7 | exact move for every nonterminal board; empty_board and fork explicitly exercise ties |
| 8 | source review required; tests cannot prove the method used |
| 9–10 | every CLI fixture; empty stdout on errors; exact integer answers; library stream capture |

## End-to-end invocations and exact fixture contents

All commands below are run from the repository root. Every case has its own `test/data/NAME.expected`. A `.expected_err` is present exactly for cases with nonempty stderr; omit it for successful cases. There are no end-to-end input files because the input is argv, not a file.

In the table below, output strings use JSON escapes: `\n` is one LF byte, not two literal characters; `""` is a zero-byte file. The ZIP contains these exact bytes, so copying rendered text is unnecessary.

| Case | Exact invocation | Exit | `.expected` bytes | `.expected_err` bytes |
|---|---|---:|---|---|
| empty_board | `./build/ttt_best_move .........` | 0 | `"score 0\nmove 0\n"` | omitted; stderr empty |
| singleton | `./build/ttt_best_move X........` | 0 | `"score 0\nmove 4\n"` | omitted; stderr empty |
| win | `./build/ttt_best_move XX.OO....` | 0 | `"score 1\nmove 2\n"` | omitted; stderr empty |
| block | `./build/ttt_best_move XX..O....` | 0 | `"score 0\nmove 2\n"` | omitted; stderr empty |
| fork | `./build/ttt_best_move X...O...X` | 0 | `"score 0\nmove 1\n"` | omitted; stderr empty |
| x_terminal | `./build/ttt_best_move XXXOO....` | 0 | `"score -1\nmove none\n"` | omitted; stderr empty |
| o_terminal | `./build/ttt_best_move XX.OOOX..` | 0 | `"score -1\nmove none\n"` | omitted; stderr empty |
| draw | `./build/ttt_best_move XOXXOOOXX` | 0 | `"score 0\nmove none\n"` | omitted; stderr empty |
| one_free | `./build/ttt_best_move XOXXOOOX.` | 0 | `"score 0\nmove 8\n"` | omitted; stderr empty |
| both_win | `./build/ttt_best_move XXXOOO...` | 1 | `""` | `"Error: invalid board\n"` |
| bad_counts | `./build/ttt_best_move O........` | 1 | `""` | `"Error: invalid board\n"` |
| after_win | `./build/ttt_best_move XXXOO...O` | 1 | `""` | `"Error: invalid board\n"` |
| short | `./build/ttt_best_move ........` | 1 | `""` | `"Error: invalid board\n"` |
| long | `./build/ttt_best_move ..........` | 1 | `""` | `"Error: invalid board\n"` |
| lowercase | `./build/ttt_best_move x........` | 1 | `""` | `"Error: invalid board\n"` |
| space | `./build/ttt_best_move ' .........'` | 1 | `""` | `"Error: invalid board\n"` |
| symbol | `./build/ttt_best_move 'X.......?'` | 1 | `""` | `"Error: invalid board\n"` |
| no_args | `./build/ttt_best_move` | 1 | `""` | `"Usage: ttt_best_move <board>\n"` |
| extra | `./build/ttt_best_move ......... X` | 1 | `""` | `"Usage: ttt_best_move <board>\n"` |
| empty_token | `./build/ttt_best_move ''` | 1 | `""` | `"Error: invalid board\n"` |

## File tree

```text
05/
  CMakeLists.txt
  README.md
  include/ttt.hpp
  test/CMakeLists.txt
  test/data/after_win.expected
  test/data/after_win.expected_err
  test/data/bad_counts.expected
  test/data/bad_counts.expected_err
  test/data/block.expected
  test/data/both_win.expected
  test/data/both_win.expected_err
  test/data/draw.expected
  test/data/empty_board.expected
  test/data/empty_token.expected
  test/data/empty_token.expected_err
  test/data/extra.expected
  test/data/extra.expected_err
  test/data/fork.expected
  test/data/long.expected
  test/data/long.expected_err
  test/data/lowercase.expected
  test/data/lowercase.expected_err
  test/data/no_args.expected
  test/data/no_args.expected_err
  test/data/o_terminal.expected
  test/data/one_free.expected
  test/data/short.expected
  test/data/short.expected_err
  test/data/singleton.expected
  test/data/space.expected
  test/data/space.expected_err
  test/data/symbol.expected
  test/data/symbol.expected_err
  test/data/win.expected
  test/data/x_terminal.expected
  test/empty_token.cmake
  test/unit/positions.inc
  test/unit/test_ttt.cpp
  src/main.cpp       (you implement)
  src/ttt.cpp        (you implement)
```

## Hints and pitfalls

- Separate board legality, terminal detection, and move evaluation in your design.
- Read the score perspective carefully: the opponent wants the opposite outcome.
- Consider copying a nine-element board for a candidate move. If you instead modify a working copy, ensure you undo the move before exploring another branch.
- Search must stop on a win, not only when the board is full.
- Check the anti-diagonal as well as rows, columns, and the main diagonal.
- An early return on the first winning continuation is safe only if it preserves the specified tie rule.
- A draw is better than a loss. A legal empty cell is not necessarily an optimal move.
- Do not use the test table as an implementation shortcut.

## Validation of these materials

Prepared against repository main commit `10499725cd6d31f997738da8e7ee11172cc98818`, after inspecting the root README, exercise list, CMake files, CLI helper/runner, and exercise 04's test conventions.

The expected board table was computed by forward enumeration of legal histories followed by backward outcome evaluation, and cross-checked against a separate recursive evaluator using a fixed X-player score perspective. Every valid table record and CLI fixture was checked; ZIP extraction preserves the supplied bytes. The table is test data, not a worked solution.

The supplied Catch2 sources compiled with GCC 14.2 and warnings treated as errors, linked against temporary non-solution stubs. CMake configuration succeeded and CTest registered 3 unit and 20 e2e tests with the correct labels and arguments, including the leading-space case. No production solver was compiled or tested; a complete behavioral CTest pass awaits your implementation. Temporary stubs and preparation scripts are excluded from the archive.
