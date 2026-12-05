#include "helpers/map.h"
#include "helpers/utils.h"

std::vector<std::pair<uint, uint>> rotations(uint i, uint j, uint x, uint y)
{
    std::vector<std::pair<uint, uint>> res;

    std::vector<std::pair<int, int>> rotation_matrix = {{x, y}, {y, -x}, {-x, -y}};

    for (auto [x_mod, y_mod] : rotation_matrix)
    {
        i += x_mod;
        j += y_mod;

        res.push_back({i, j});
    }

    return res;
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

    for (uint stride = 1; stride < n + m; stride++)
    {
        for (uint i = 0; i < n; i++)
        {
            for (uint j = 0; j < m; j++)
            {
                // std::println("{} {} {} {}", i, j, i_shift, j_shift);
                // top left corner at (i, j)
                if (grid[i][j] != '#')
                    continue;

                for (uint i_shift = 0; i_shift < stride; i_shift++)
                {
                    uint j_shift = stride - i_shift;
                    bool valid = true;
                    for (auto [xi, xj] : rotations(i, j, i_shift, j_shift))
                    {
                        // std::println("({}, {})", n, m);
                        // std::println("for ({}, {}) and shifts ({}, {}): ({}, {})", i, j, i_shift, j_shift, xi, xj);
                        // invalid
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
