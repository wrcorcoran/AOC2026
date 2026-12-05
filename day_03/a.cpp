#include "helpers/map.h"
#include "helpers/utils.h"

std::string day03a(std::istream &in)
{
    ull result = 0;
    std::vector<std::vector<char>> grid;

    for (std::string line; std::getline(in, line);)
    {
        grid.emplace_back(line.begin(), line.end());
    }

    u_int n = grid.size();
    u_int m = grid[0].size();

    for (u_int stride = 1; stride < std::min(n, m); stride++)
    {
        for (u_int i = 0; i < n - stride; i++)
        {
            for (u_int j = 0; j < m - stride; j++)
            {
                // top left corner at (i, j)
                bool valid = true;
                for (auto [xi, xj] : {std::pair{i, j},
                                      std::pair{i + stride, j},
                                      std::pair{i, j + stride},
                                      std::pair{i + stride, j + stride}})
                {
                    if (grid[xi][xj] != '#')
                    {
                        valid = false;
                        break;
                    }
                }
                
                if (valid) result += 1;
            }
        }
    }

    return std::to_string(result);
}
