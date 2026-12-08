#include "src/helpers/map.h"
#include "src/helpers/utils.h"

// For transparency: this was my original implementation to build the grid.
// 1. Find the corners of the graph.
// 2. Arbitrarily choose one as the top corner. Walk the edge to build the border.
// 	1. Doing this, you can assign direction. Starting with the top corner, call that (0, 0) and then for its first neighbor, go "down", and next "neighbor" go right. This assigns coordinates and we can build a grid.
// 	2. Repeat this process by picking the top left most (1, 1) node. This is just by looking at (0, 1) and (1, 0)'s neighbors. Continue walking in a grid like the aforementioned.
// 	3. Repeat until done.
//
// Asked my friend Claude if this was the simplest (this sounded like a nightmare to implement) and it hinted me that for a similar implementation, instead of tracing up down and all around, I could instead just do one row at a time.

std::string day06b(std::istream &in)
{
    std::unordered_map<int, std::vector<int>> graph;
    std::unordered_set<int> nodes;

    for (std::string line; std::getline(in, line);)
    {
        int dash = line.find('-');
        int node = std::stoi(line.substr(0, dash));
        nodes.insert(node);

        // just learned about the pipes operator!!!
        for (auto part : std::string_view(line).substr(dash + 1) | std::views::split(','))
        {
            int neighbor = 0;
            std::from_chars(part.data(), part.data() + part.size(), neighbor);
            graph[node].push_back(neighbor);
            graph[neighbor].push_back(node);
            nodes.insert(neighbor);
        }
    }

    std::vector<int> nodes_vec = std::vector(nodes.begin(), nodes.end());

    int middle_depth = static_cast<int>(std::sqrt(nodes_vec.size())) - 1;
    std::vector<int> corners;

    // find corners
    for (auto node : nodes_vec)
    {
        if (graph.at(node).size() == 2)
            corners.push_back(node);
    }

    std::vector<std::vector<int>> grid(middle_depth + 1, std::vector<int>(middle_depth + 1, 0));

    int i = 0;
    int j = 0;

    int node = corners[0];
    grid[i][j] = node;
    std::unordered_set<int> visited;
    visited.insert(node);
    // compute first row
    while (true)
    {
        for (auto neighbor : graph.at(node))
        {
            if (!visited.contains(neighbor) && graph.at(neighbor).size() < 4)
            {
                node = neighbor;
            }
        }

        // reached the end of the row
        j += 1;
        grid[i][j] = node;
        visited.insert(node);

        if (graph.at(node).size() == 2)
            break;
    }

    while (i < grid.size() - 1)
    {
        i += 1;
        int node = grid[i - 1][0];

        for (int j = 0; j < grid.at(0).size(); j++)
        {
            for (auto neighbor : graph.at(node))
            {
                if (visited.contains(neighbor))
                    continue;
                // how many of its neighbors are visited? if 2, then this is our guy!
                int visited_count = 0;
                for (auto neighbor2 : graph.at(neighbor))
                {
                    if (visited.contains(neighbor2))
                    {
                        visited_count += 1;
                    }
                }

                if ((j == 0 && visited_count == 1) || visited_count == 2)
                {
                    node = neighbor;
                    break;
                }
            }

            grid[i][j] = node;
            visited.insert(node);
        }
    }

    // we now have a grid, need to reverse map node to coordinates
    std::unordered_map<int, std::pair<int, int>> map_to_coordinates;
    for (int i = 0; i < grid[0].size(); i++)
    {
        for (int j = 0; j < grid[i].size(); j++)
        {
            map_to_coordinates[grid[i][j]] = {i, j};
        }
    }

    //// hard coded by problem
    std::unordered_map<int, std::pair<int, int>> given_map_to_coordinates = {{1, {47, 30}}, {2, {29, 59}}, {3, {56, 35}}};
    // std::unordered_map<int, std::pair<int, int>> given_map_to_coordinates = {{1, {11, 20}}, {2, {10, 22}}, {3, {12, 20}}};

    // need to compute the change in x and y between these
    auto [a, b, c] = std::tuple{map_to_coordinates.at(1), map_to_coordinates.at(2), map_to_coordinates.at(3)};

    // can assume they wouldn't have given us vertically colinear or horizontally points, otherwise,
    // we've have no idea how to scale

    // find pair we can calculate with
    int idx1 = 0, idx2 = 0;
    for (auto [i, j] : {std::pair{1, 2}, std::pair{1, 3}, std::pair{2, 3}})
    {
        const auto &i_val = map_to_coordinates.at(i);
        const auto &j_val = map_to_coordinates.at(j);

        if (i_val.first != j_val.first && i_val.second != j_val.second)
        {
            idx1 = i;
            idx2 = j;
        }
    }

    float delta_x = static_cast<float>(given_map_to_coordinates[idx1].first - given_map_to_coordinates[idx2].first) / (map_to_coordinates[idx1].first - map_to_coordinates[idx2].first);
    float delta_y = static_cast<float>(given_map_to_coordinates[idx1].second - given_map_to_coordinates[idx2].second) / (map_to_coordinates[idx1].second - map_to_coordinates[idx2].second);

    // hardcoding = 🤢
    float x = delta_x * (map_to_coordinates[2026].first - map_to_coordinates[1].first) + given_map_to_coordinates[1].first;
    float y = delta_y * (map_to_coordinates[2026].second - map_to_coordinates[1].second) + given_map_to_coordinates[1].second;

    std::string result = std::format("({}, {})", x, y);

    return result;
}
