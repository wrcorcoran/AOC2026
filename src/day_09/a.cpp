#include "src/helpers/map.h"
#include "src/day_09/utils.h"

std::string day09a(std::istream &in)
{
    std::vector<std::vector<char>> grid;

    for (std::string line; std::getline(in, line);)
    {
        grid.emplace_back(line.begin(), line.end());
    }

    // process the grid
    deduce_traces(grid);

    // score the grid
    ull result = score(grid);

    return std::to_string(result);
}