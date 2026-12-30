#include "src/helpers/map.h"
#include "src/helpers/utils.h"

std::map<std::vector<uint>, std::array<std::pair<uint, uint>, 3>> grid_cache;

std::array<std::pair<uint, uint>, 3> rotations(uint i, uint j, uint x, uint y)
{
    return {{{i + x, j + y}, {i + x + y, j + y - x}, {i + y, j - x}}};
}

std::string day03b(std::istream &in)
{
    ull result = 0;
    std::vector<std::vector<char>> grid;

    for (std::string line; std::getline(in, line);)
    {
        grid.emplace_back(line.begin(), line.end());
    }

    uint n = grid.size();
    uint m = grid[0].size();

    for (uint i = 0; i < n; i++)
    {
        for (uint j = 0; j < m; j++)
        {
            if (grid[i][j] != '#')
                continue;

            for (uint stride = 1; stride < std::max({n - i, m - j}); stride++)
            {
                for (uint i_shift = 0; i_shift < stride; i_shift++)
                {
                    uint j_shift = stride - i_shift;
                    bool valid = true;
                    for (auto [xi, xj] : rotations(i, j, i_shift, j_shift))
                    {
                        if ((xi < 0 || xi >= n || xj < 0 || xj >= m) || (grid[xi][xj] != '#'))
                        {
                            valid = false;
                            break;
                        }
                    }

                    if (valid)
                    {
                        // std::println("match {} {} {} {}", i, j, i_shift, j_shift);
                        result += 1;
                    }
                }
            }
        }
    }

    return std::to_string(result);
}
