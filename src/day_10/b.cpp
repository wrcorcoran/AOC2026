#include "src/helpers/map.h"
#include "src/day_10/utils.h"

typedef std::vector<coord> robot_locs;
using State = std::pair<int, robot_locs>;

robot_locs update(const std::pair<int, int> &dir, robot_locs robots, const std::vector<std::vector<char>> &grid)
{
    for (auto &robot : robots)
    {
        coord new_robot = {robot.first + dir.first, robot.second + dir.second};
        if (new_robot.first >= 0 && new_robot.second >= 0 && new_robot.first < grid.size() && new_robot.second < grid[0].size() && grid[new_robot.first][new_robot.second] != '#')
            robot = new_robot;
    }

    return robots;
}

int maximum_manhattan_distance(const robot_locs &robots, const robot_locs &goals)
{
    int mx = 0;

    for (uint i = 0; i < robots.size(); i++)
    {
        mx = std::max(mx, std::abs(static_cast<int>(robots[i].first) - static_cast<int>(goals[i].first)) + std::abs(static_cast<int>(robots[i].second) - static_cast<int>(goals[i].second)));
    }

    return mx;
}

bool end_state(const robot_locs &robots, const std::vector<std::vector<char>> &grid)
{
    for (const auto &robot : robots)
    {
        if (grid[robot.first][robot.second] != 'S')
            return false;
    }

    return true;
}

uint n_way_shortest_path(const std::vector<std::vector<char>> &grid, const robot_locs &start, const robot_locs &goals)
{
    std::priority_queue<State, std::vector<State>, std::greater<State>> queue;
    std::map<robot_locs, uint> distances;
    distances.insert({start, 0});
    queue.push({0, start});

    while (queue.size() > 0)
    {
        State top = queue.top();
        queue.pop();

        const uint best_dist = distances.at(top.second);

        if (top.first > best_dist + maximum_manhattan_distance(top.second, goals))
            continue;
        if (end_state(top.second, grid)) 
            return best_dist;

        for (auto dir : dirs)
        {
            robot_locs new_node = update(dir, top.second, grid);

            auto [prev_best, inserted] = distances.try_emplace(new_node, best_dist + 1);
            if (!inserted && prev_best->second <= best_dist + 1) {
                continue;
            }
            prev_best->second = best_dist + 1;

            queue.push({best_dist + 1 + maximum_manhattan_distance(new_node, goals), new_node});
        }
    }

    return std::numeric_limits<uint>::max();
}

/// making the assumption (from the inputs)
/// that each robot is separated from one another
/// this is just a bfs, no need to wrry about sharing
/// shelters
std::string day10b(std::istream &in)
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
    int g = 0;
    for (auto grid : test_cases)
    {
        // std::println("starting g {}", g);
        g += 1;
        std::vector<coord> robots = find_all(grid, '@');
        std::vector<coord> goals = find_all(grid, 'S'); // assumes all Ss in the same row
        // basically, you're just treating these as new nodes in the graph
        // an n-tuple where n is the number of robots
        uint total_instructions = n_way_shortest_path(grid, robots, goals);
        // std::println("total instructions: {}", total_instructions);

        result *= total_instructions;
    }

    return std::to_string(result);
}