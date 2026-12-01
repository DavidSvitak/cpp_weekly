#include "tasks.hpp"

#include <catch2/catch_test_macros.hpp>

#include <sstream>
#include <string>
#include <vector>

using task_rank::load_tasks;

TEST_CASE("load_tasks keeps valid tasks in input order", "[load_tasks]")
{
    std::istringstream input{
        "3|Third\n"
        "1|First\n"
        "2|Second\n"
    };

    const auto result = load_tasks(input);

    REQUIRE(result.tasks.size() == 3);
    CHECK(result.tasks[0].priority == 3);
    CHECK(result.tasks[0].description == "Third");
    CHECK(result.tasks[1].priority == 1);
    CHECK(result.tasks[1].description == "First");
    CHECK(result.tasks[2].priority == 2);
    CHECK(result.tasks[2].description == "Second");
    CHECK(result.warnings.empty());
}

TEST_CASE("load_tasks ignores comments and reports malformed lines",
          "[load_tasks]")
{
    std::istringstream input{
        "\n"
        "# comment\n"
        "2 | First task\n"
        "broken line\n"
        "1 | Second task\n"
    };

    const auto result = load_tasks(input);

    REQUIRE(result.tasks.size() == 2);
    CHECK(result.tasks[0].description == "First task");
    CHECK(result.tasks[1].description == "Second task");

    const std::vector<std::string> expected_warnings{
        "Warning: skipping malformed line 4",
    };

    CHECK(result.warnings == expected_warnings);
}

TEST_CASE("load_tasks ignores whitespace-only lines without warnings",
          "[load_tasks]")
{
    std::istringstream input{
        "   \n"
        "\t\n"
        " \t \r\n"
        "1 | Only task\n"
    };

    const auto result = load_tasks(input);

    REQUIRE(result.tasks.size() == 1);
    CHECK(result.tasks[0].description == "Only task");
    CHECK(result.warnings.empty());
}

TEST_CASE("load_tasks ignores indented comments", "[load_tasks]")
{
    std::istringstream input{
        "   # indented comment\n"
        "\t# tab-indented comment\n"
        "2 | Task\n"
    };

    const auto result = load_tasks(input);

    REQUIRE(result.tasks.size() == 1);
    CHECK(result.warnings.empty());
}

TEST_CASE("load_tasks counts blank lines and comments in line numbers",
          "[load_tasks]")
{
    std::istringstream input{
        "   \n"          // 1
        "# comment\n"    // 2
        "x | bad\n"      // 3
        "\t\n"           // 4
        "1 | good\n"     // 5
        "9 | bad\n"      // 6
    };

    const auto result = load_tasks(input);

    REQUIRE(result.tasks.size() == 1);
    const std::vector<std::string> expected_warnings{
        "Warning: skipping malformed line 3",
        "Warning: skipping malformed line 6",
    };
    CHECK(result.warnings == expected_warnings);
}

TEST_CASE("load_tasks handles a last line without newline", "[load_tasks]")
{
    std::istringstream input{"1 | First\n2 | Last"};

    const auto result = load_tasks(input);

    REQUIRE(result.tasks.size() == 2);
    CHECK(result.tasks[1].description == "Last");
}
