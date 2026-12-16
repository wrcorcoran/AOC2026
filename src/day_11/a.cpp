#include "src/helpers/map.h"
#include "src/helpers/utils.h"

std::string day11a(std::istream &in)
{
    std::unordered_map<std::string, std::pair<int, int>> graph;
    std::queue<std::string> lines;

    long long acc = 412;

    for (std::string line; std::getline(in, line);)
    {
        lines.push(line);
    }

    while (!lines.empty())
    {
        std::string line = lines.front();
        lines.pop();


        // check if conditional
        if (line.contains(" if "))
        {
            std::string compare, skip;
            long long adj, value;

            if (line.contains(" - "))
            {
                //                          acc     =       2109    -       acc    if      acc     >          1055
                std::istringstream{line} >> skip >> skip >> adj >> skip >> skip >> skip >> skip >> compare >> value;
                // acc = (compare.at(0) == '>') ? adj - acc : acc;
                if (compare.at(0) == '>')
                {
                    if (acc > value)
                    {
                        acc = adj - acc;
                    }
                }
                else
                {
                    if (acc < value)
                    {
                        acc = adj - acc;
                    }
                }
            }
            else
            {
                //                          acc     =       acc     +       513    if      acc     >          1055
                std::istringstream{line} >> skip >> skip >> skip >> skip >> adj >> skip >> skip >> compare >> value;
                if (compare.at(0) == '>')
                {
                    if (acc > value)
                    {
                        acc += adj;
                    }
                }
                else
                {
                    if (acc < value)
                    {
                        acc += adj;
                    }
                }
            }
        }
        else
        {
            std::string compare, skip;
            long long adj;

            if (line.contains(" - "))
            {
                //                          acc     =       2109    -       acc
                std::istringstream{line} >> skip >> skip >> adj >> skip >> skip;
                acc = adj - acc;
            }
            else
            {
                //                          acc     =       acc     +       513
                std::istringstream{line} >> skip >> skip >> skip >> skip >> adj;
                acc += adj;
            }
        }
    }

    std::string result = std::to_string(acc);

    return result;
}
