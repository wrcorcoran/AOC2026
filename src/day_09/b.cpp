#include "src/helpers/map.h"
#include "src/day_09/utils.h"

std::set<std::pair<uint, uint>> visited;
bool find_cycle(uint i, uint j, int prev_dx, int prev_dy, std::vector<std::vector<char>> &grid)
{
    return false;
}

std::string day09b(std::istream &in)
{
    std::vector<std::vector<char>> grid;

    for (std::string line; std::getline(in, line);)
    {
        grid.emplace_back(line.begin(), line.end());
    }

    // process the grid
    deduce_traces(grid);

    // find cycle
    find_cycle(0, 0, 0, -1, grid); // prev i, prev j don't matter cuz we know this will be set

    for (const auto &row : grid)
    {
        std::println("{}", row);
    }

    // score the grid
    ull result = score(grid);

    return std::to_string(result);
}