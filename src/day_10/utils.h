#include "src/helpers/utils.h"

constexpr std::array<std::pair<int, int>, 4> dirs = {{{-1, 0},
                                                      {1, 0},
                                                      {0, -1},
                                                      {0, 1}}};

constexpr std::vector<coord>
find_all(const std::vector<std::vector<char>> &grid, char robot)
{
    std::vector<coord> coords;

    for (uint i = 0; i < grid.size(); i++)
    {
        for (uint j = 0; j < grid[0].size(); j++)
        {
            if (grid[i][j] == robot)
                coords.push_back(std::pair{i, j});
        }
    }

    return coords;
}
