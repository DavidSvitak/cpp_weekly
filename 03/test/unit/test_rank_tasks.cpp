#include "tasks.hpp"

#include <catch2/catch_test_macros.hpp>

#include <vector>

using task_rank::rank_tasks;
using task_rank::Task;

TEST_CASE("rank_tasks orders priorities from highest to lowest",
          "[rank_tasks]")
{
    std::vector<Task> tasks{
        {4, "Fourth"},
        {1, "First"},
        {3, "Third"},
        {2, "Second"},
    };

    rank_tasks(tasks);

    REQUIRE(tasks.size() == 4);
    CHECK(tasks[0].priority == 1);
    CHECK(tasks[1].priority == 2);
    CHECK(tasks[2].priority == 3);
    CHECK(tasks[3].priority == 4);
}

TEST_CASE("rank_tasks preserves input order for equal priorities",
          "[rank_tasks]")
{
    std::vector<Task> tasks{
        {2, "First priority-two task"},
        {1, "Highest task"},
        {2, "Second priority-two task"},
        {2, "Third priority-two task"},
    };

    rank_tasks(tasks);

    REQUIRE(tasks.size() == 4);
    CHECK(tasks[0].description == "Highest task");
    CHECK(tasks[1].description == "First priority-two task");
    CHECK(tasks[2].description == "Second priority-two task");
    CHECK(tasks[3].description == "Third priority-two task");
}