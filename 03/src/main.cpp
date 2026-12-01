#include <fstream>
#include <iostream>

#include "tasks.hpp"

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: task_rank <input.tasks>";
        return 1;
    }
    std::string input = argv[1];
    std::ifstream input_stream(input);
    if (!input_stream) {
        std::cerr << "Error: cannot open '" << input << "'";
        return 1;
    }

    task_rank::LoadResult result = task_rank::load_tasks(input_stream);
    task_rank::rank_tasks(result.tasks);
    bool first = true;
    for (const auto& warn : result.warnings) {
        if (!first) {
            std::cerr << '\n';
        }
        std::cerr << warn;
        first = false;
    }
    std::cerr << std::flush;
    first = true;
    for (std::size_t i = 0; i < result.tasks.size(); ++i) {
        if (!first) {
            std::cout << '\n';
        }
        std::cout << result.tasks[i].priority << " | " << result.tasks[i].description;
        first = false;
    }
    std::cout << std::flush;
    return 0;
}