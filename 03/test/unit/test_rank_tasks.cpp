#include "tasks.hpp"

#include <catch2/catch_test_macros.hpp>

#include <string>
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

TEST_CASE("rank_tasks keeps input order even when it is not alphabetical",
          "[rank_tasks]")
{
    // Descriptions are in reverse alphabetical order, so a tie-break on
    // description (or an unstable sort) would reorder them.
    std::vector<Task> tasks{
        {3, "Zebra"},
        {3, "Mango"},
        {1, "Top"},
        {3, "Apple"},
    };

    rank_tasks(tasks);

    REQUIRE(tasks.size() == 4);
    CHECK(tasks[0].description == "Top");
    CHECK(tasks[1].description == "Zebra");
    CHECK(tasks[2].description == "Mango");
    CHECK(tasks[3].description == "Apple");
}

TEST_CASE("rank_tasks is stable for many equal priorities", "[rank_tasks]")
{
    // std::sort switches algorithms above ~16 elements; this catches
    // instability that small inputs can hide.
    std::vector<Task> tasks;
    for (int i = 0; i < 100; ++i) {
        tasks.push_back({(i % 2) + 1, std::to_string(99 - i)});
    }

    rank_tasks(tasks);

    REQUIRE(tasks.size() == 100);
    for (std::size_t i = 0; i < 50; ++i) {
        CAPTURE(i);
        CHECK(tasks[i].priority == 1);
        CHECK(tasks[i].description == std::to_string(99 - 2 * static_cast<int>(i)));
        CHECK(tasks[50 + i].priority == 2);
        CHECK(tasks[50 + i].description == std::to_string(98 - 2 * static_cast<int>(i)));
    }
}
