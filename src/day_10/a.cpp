#include "src/helpers/map.h"
#include "src/day_10/utils.h"

uint shortest_path(const std::vector<std::vector<char>> &grid, const coord &start)
{
    std::set<coord> visited;
    std::vector<coord> queue;
    queue.push_back(start);
    visited.insert(start);
    uint waves = 0;

    while (queue.size() > 0)
    {
        // do your bfs
        std::vector<coord> new_queue;
        waves += 1;

        for (auto node : queue)
        {
            for (auto dir : dirs)
            {
                std::pair<int, int> new_node = {node.first + dir.first, node.second + dir.second};

                if (visited.contains(new_node)) {
                    continue;
                }
 
                // validate
                if (new_node.first < 0 || new_node.second < 0 || new_node.first >= grid.size() || new_node.second >= grid[0].size())
                    continue;

                const char chr = grid[new_node.first][new_node.second];

                if (chr == 'S')
                {
                    return waves;
                }
                else if (chr == '.')
                {
                    visited.insert(new_node);
                    new_queue.push_back(new_node);
                }
            }
        }

        queue = std::move(new_queue);
    }

    return waves;
}

/// making the assumption (from the inputs)
/// that each robot is separated from one another
/// this is just a bfs, no need to wrry about sharing
/// shelters
std::string day10a(std::istream &in)
{
    std::vector<std::vector<std::vector<char>>> test_cases;
    std::vector<std::vector<char>> grid;

    for (std::string line; std::getline(in, line);)
    {
        if (line.size() == 0)
        {
            test_cases.push_back(grid);
            grid.clear();
            continue;
        }

        grid.emplace_back(line.begin(), line.end());
    }
    test_cases.push_back(grid);

    ull result = 1;
    for (auto grid : test_cases)
    {
        std::vector<coord> robots = find_all(grid, '@');
        uint total_instructions = 0;

        for (auto robot : robots)
        {
            total_instructions += shortest_path(grid, robot);
        }

        result *= total_instructions;
    }

    return std::to_string(result);
}
