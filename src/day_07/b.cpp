#include "src/helpers/map.h"
#include "src/helpers/utils.h"

// A is at 10606,13707
// B is +17,-161 from A
// C is -91,+60 from D
// E is at 10379,13888
// G is +0,-0 from H
// SHOVEL is between F and C
// F is at 9960,13817
// D is between E and B

// dawg why make me parse this???

std::string day07b(std::istream &in)
{
    std::unordered_map<std::string, std::pair<int, int>> graph;
    std::queue<std::string> lines;

    for (std::string line; std::getline(in, line);)
    {
        lines.push(line);
    }

    while (!lines.empty())
    {
        std::println("{}", lines.size());
        std::string line = lines.front();
        lines.pop();

        // check if its a place, do immediately
        if (line.contains(" is at "))
        {
            std::string name, skip;
            char comma;
            int x, y;

            std::istringstream{line} >> name >> skip >> skip >> x >> comma >> y;

            graph[name] = {x, y};
        }
        // if its a change, if dep there, do, o/w add to back
        else if (line.contains(" from "))
        {
            std::string name, other, skip;
            char comma;
            int x, y;

            std::istringstream{line} >> name >> skip >> x >> comma >> y >> skip >> other;

            if (graph.contains(other))
            {
                std::pair<int, int> other_coord = graph.at(other);
                graph[name] = {other_coord.first + x, other_coord.second + y};
            }
            else
            {
                lines.push(line);
            }
        }
        // if its between, same as above; if shovel, special case
        else
        {
            std::string name, a, b, skip;
            std::istringstream{line} >> name >> skip >> skip >> a >> skip >> b;

            if (graph.contains(a) && graph.contains(b))
            {
                int new_x = (graph.at(a).first + graph.at(b).first) / 2;
                int new_y = (graph.at(a).second + graph.at(b).second) / 2;

                graph[name] = {new_x, new_y};

                if (name == "X")
                {
                    break;
                }
            }
            else
            {
                lines.push(line);
            }
        }
    }

    std::println("{}", graph);

    std::string result = std::format("{},{}", graph.at("X").first, graph.at("X").second);

    return result;
}
