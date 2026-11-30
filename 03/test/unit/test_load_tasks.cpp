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