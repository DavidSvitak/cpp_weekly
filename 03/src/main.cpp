#include <fstream>
#include <iostream>

#include "tasks.hpp"

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: task_rank <input.tasks>\n";
        return 1;
    }
    std::string input = argv[1];
    std::ifstream input_stream(input);
    if (!input_stream) {
        std::cerr << "Error: cannot open '" << input << "'\n";
        return 1;
    }

    task_rank::LoadResult result = task_rank::load_tasks(input_stream);
    task_rank::rank_tasks(result.tasks);
    for (const auto& warn : result.warnings) {
        std::cerr << warn << '\n';
    }
    for (const auto& task : result.tasks) {
        std::cout << task.priority << " | " << task.description << '\n';
    }
    return 0;
}