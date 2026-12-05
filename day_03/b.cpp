#include "helpers/map.h"
#include "helpers/utils.h"

std::vector<std::pair<u_int, u_int>> rotations(u_int i, u_int j, u_int x, u_int y)
{
    std::vector<std::pair<u_int, u_int>> res;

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

    u_int n = grid.size();
    u_int m = grid[0].size();

    for (u_int stride = 1; stride < n + m; stride++)
    {
        for (u_int i = 0; i < n; i++)
        {
            for (u_int j = 0; j < m; j++)
            {
                // std::println("{} {} {} {}", i, j, i_shift, j_shift);
                // top left corner at (i, j)
                if (grid[i][j] != '#')
                    continue;

                for (u_int i_shift = 0; i_shift < stride; i_shift++)
                {
                    u_int j_shift = stride - i_shift;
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
