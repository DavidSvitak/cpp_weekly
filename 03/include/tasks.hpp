#ifndef TASKS_HPP
#define TASKS_HPP

#include <istream>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace task_rank {

std::string_view trim(std::string_view s);

struct Task {
    int priority;
    std::string description;
};

std::optional<Task> parse_task(std::string_view line);

struct LoadResult {
    std::vector<Task> tasks;
    std::vector<std::string> warnings;
};

LoadResult load_tasks(std::istream& input);

void rank_tasks(std::vector<Task>& tasks);

}  // namespace task_rank

#endif  // TASKS_HPP