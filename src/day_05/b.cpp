#include "src/helpers/map.h"
#include "src/helpers/utils.h"
#include "src/day_05/utils.h"

const int FIVE_DIGITS = 10000;

std::set<std::pair<std::string, int>> explored; // prevent infinite exploration cycles (because it's capped this is a closed random walk)
std::vector<std::string> commands;
std::set<int> seen;

void run(std::string command, int k)
{
    // check cache
    if (explored.contains({command, k}))
        return;

    explored.insert({command, k});

    // execute the command
    int orig = k;

    execute_command(command, k);
    if (k >= FIVE_DIGITS)
        k = orig;

    seen.insert(k);

    // run each other options
    for (auto c : commands)
    {
        run(c, k);
    }
}

std::string day05b(std::istream &in)
{
    for (std::string s; in >> s;)
    {
        commands.push_back(s.substr(1, s.size() - 2));
    }

    for (std::string command : commands)
    {
        run(command, 0);
    }

    ull result = std::accumulate(seen.begin(), seen.end(), 0);

    return std::to_string(result);
}
