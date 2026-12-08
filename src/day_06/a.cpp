#include "src/helpers/map.h"
#include "src/helpers/utils.h"

std::unordered_set<int> bfs(const std::unordered_map<int, std::vector<int>> &graph, const int start, const int depth)
{
    std::unordered_set<int> visited;

    std::vector<int> queue;
    queue.push_back(start);
    visited.insert(start);

    for (int i = 0; i < depth; i++)
    {
        std::vector<int> new_queue;

        for (int elem : queue)
        {
            for (auto neighbor : graph.at(elem))
            {
                if (visited.contains(neighbor))
                    continue;
                visited.insert(neighbor);
                new_queue.push_back(neighbor);
            }
        }

        queue = std::move(new_queue);
    }

    return std::unordered_set<int>(queue.begin(), queue.end());
}

std::string day06a(std::istream &in)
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

    // run bfs from the corners
    std::vector<std::unordered_set<int>> depth_sets;
    for (auto corner : corners)
    {
        depth_sets.push_back(bfs(graph, corner, middle_depth));
    }

    auto remaining_element = depth_sets[0] | std::views::filter([&](int x)
                                                                { return depth_sets[1].contains(x) && depth_sets[2].contains(x) && depth_sets[3].contains(x); }) |
                             std::ranges::to<std::vector>();

    ull result = remaining_element[0];

    return std::to_string(result);
}
