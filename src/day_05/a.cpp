#include "src/helpers/map.h"
#include "src/helpers/utils.h"
#include "src/day_05/utils.h"

std::string day05a(std::istream &in)
{
    std::vector<std::string> commands;

    for (std::string s; in >> s;)
    {
        commands.push_back(s.substr(1, s.size() - 2));
    }

    std::set<int> seen;
    for (auto [c1, c2, c3] : std::views::cartesian_product(commands, commands, commands))
    {
        int k = 0;

        execute_command(c1, k);
        seen.insert(k);

        execute_command(c2, k);
        seen.insert(k);

        execute_command(c3, k);
        seen.insert(k);
    }

    ull result = std::accumulate(seen.begin(), seen.end(), 0);

    return std::to_string(result);
}
