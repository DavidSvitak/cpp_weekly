#include "walk.hpp"
#include "utils.hpp"

#include <iostream>
#include <iomanip>

using namespace walk;



int main(int argc, char* argv[]) {
    
    if (argc != 4) { // validate the nuber of arguments (req 1)
        std::cerr << "Usage: walk_distribution <sites> <start> <steps>" << std::endl;
        return 1;
    }

    int* validated_args = validate_argument(argv); // <sites> <start> <steps>
    if (validated_args == nullptr) { // validate arguments (req 2)
        std::cerr << "Error: invalid arguments" << std::endl;
        return 1;
    }
    std::vector<double> sites(validated_args[0], 0.0); // create a vector of size <sites> initialized to 0.0
    sites[validated_args[1]] = 1.0; // set the starting site to 1.0
    std::span<const double> initial(sites.data(), sites.size()); 

    std::vector<double> result = evolve(initial, validated_args[2]); // evolve the distribution

    std::size_t i = 0;
    for (const double& value : result) {
        std::cout << i << " " << std::fixed << std::setprecision(6) << value << std::endl;
        i++;
    }

    return 0;
}