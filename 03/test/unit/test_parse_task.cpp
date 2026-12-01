#include "tasks.hpp"

#include <catch2/catch_test_macros.hpp>

#include <array>
#include <string_view>

using task_rank::parse_task;

TEST_CASE("parse_task parses and trims a valid task", "[parse_task]")
{
    const auto result = parse_task(" \t2 | Write unit tests\r");

    REQUIRE(result.has_value());
    CHECK(result->priority == 2);
    CHECK(result->description == "Write unit tests");
}

TEST_CASE("parse_task preserves internal description whitespace", "[parse_task]")
{
    const auto result = parse_task("3|Keep  internal   spaces");

    REQUIRE(result.has_value());
    CHECK(result->priority == 3);
    CHECK(result->description == "Keep  internal   spaces");
}

TEST_CASE("parse_task rejects malformed task lines", "[parse_task]")
{
    const std::array<std::string_view, 8> invalid_lines{
        "NO_SEPARATOR",
        "0|Too small",
        "6|Too large",
        "+2|Signed priority",
        "02|Two digits",
        "two|Not numeric",
        "3|",
        "4|Too|many separators",
    };

    for (const auto line : invalid_lines) {
        CAPTURE(line);
        CHECK_FALSE(parse_task(line).has_value());
    }
}

TEST_CASE("parse_task rejects non-digit single-character priorities",
          "[parse_task]")
{
    const std::array<std::string_view, 6> invalid_lines{
        "x|Letter",
        "a | Letter",
        "-|Dash",
        ".|Dot",
        "|No priority",
        " \t |Whitespace priority",
    };

    for (const auto line : invalid_lines) {
        CAPTURE(line);
        CHECK_FALSE(parse_task(line).has_value());
    }
}

TEST_CASE("parse_task rejects separators in unusual positions", "[parse_task]")
{
    const std::array<std::string_view, 4> invalid_lines{
        "||x",
        "|1|x",
        "1||x",
        "1|x|",
    };

    for (const auto line : invalid_lines) {
        CAPTURE(line);
        CHECK_FALSE(parse_task(line).has_value());
    }
}

TEST_CASE("parse_task accepts every priority from 1 to 5", "[parse_task]")
{
    const std::array<std::string_view, 5> lines{
        "1|a", "2|b", "3|c", "4|d", "5|e",
    };

    int expected = 1;
    for (const auto line : lines) {
        CAPTURE(line);
        const auto result = parse_task(line);
        REQUIRE(result.has_value());
        CHECK(result->priority == expected);
        ++expected;
    }
}

TEST_CASE("parse_task returns no value for empty lines and comments",
          "[parse_task]")
{
    // README: parse_task() returns an engaged optional only for a valid task line.
    const std::array<std::string_view, 4> non_task_lines{
        "",
        "   \t\r",
        "# comment",
        "   # indented comment",
    };

    for (const auto line : non_task_lines) {
        CAPTURE(line);
        CHECK_FALSE(parse_task(line).has_value());
    }
}
