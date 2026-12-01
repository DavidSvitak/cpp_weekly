#include "task.hpp"

#include <istream>
#include <map>
#include <cctype>
#include <string>
#include <string_view>
#include <vector>
#include <algorithm>
#include <stdlib.h> 

namespace task_rank {

std::string_view trim(std::string_view s) {
    const auto first = s.find_first_not_of(" \t\r");
    if (first == std::string_view::npos) return {};   // empty or all whitespace
    const auto last = s.find_last_not_of(" \t\r");
    return s.substr(first, last - first + 1);         // second arg is a LENGTH
}

std::optional<Task> parse_task(std::string_view line) {
    Task result;
    std::string priority_sugested;
    line = trim(line);

    if (line.empty() || line.starts_with("#")) {
        return Task{}; // ignore comments and empty lines
    } 
    std::vector<std::size_t> separator_position;
    std::size_t res = 0;
    while ((res = line.find('|', res + 1)) != std::string_view::npos) {
        separator_position.push_back(res);
    }
    if (separator_position.size() == 1) {
        std::size_t sep_pos = separator_position[0];
        priority_sugested = trim(line.substr(0, sep_pos));
        result.description = trim(line.substr(sep_pos + 1));
        if (priority_sugested.empty() || result.description.empty()) {
            return std::nullopt; // malformed line
        }
    } else {
        return std::nullopt; // malformed line
    }

    if (priority_sugested.size() != 1) {
        return std::nullopt; // malformed line
    }
    char priority_char = priority_sugested[0];
    if (priority_char < '1' || priority_char > '5') {return std::nullopt; } // malformed line 
    result.priority = priority_char - '0'; // convert char to int

    return result;
}

LoadResult load_tasks(std::istream& input) {
    LoadResult result;
    std::string line;
    std::size_t i = 0;
    while(std::getline(input, line)) {
        i++;
        
        auto parsed = parse_task(line).value_or(Task{});
        if (!parsed.description.empty()) {
            result.tasks.push_back(parsed);
        } else if (!trim(line).empty() && !trim(line).starts_with("#")) {
            result.warnings.push_back("Warning: skipping malformed line " + std::to_string(i));
        }
    }
    return result;
}

void rank_tasks(std::vector<Task>& tasks) {
    std::sort(tasks.begin(), tasks.end(), [](const Task& a, const Task& b) {
        if (a.priority != b.priority) {
            return a.priority < b.priority;
        }
        return a.description < b.description;
    });
}

}