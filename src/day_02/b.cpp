#include "src/helpers/map.h"
#include "src/helpers/utils.h"

std::string day02b(std::istream &in)
{
    std::unordered_map<char, int> color_to_value = {
        {'r', 0}, {'o', 5}, {'y', 4}, {'g', 3}, {'b', 2}, {'v', 1}};
    std::string roygbv = "rvbgyo";

    std::unordered_map<char, int> counts;

    for (char x : std::views::istream<char>(in))
    {
        counts[x] += 1;
    }

    ull result = 0;
    char prev = '\0';
    for (char x : roygbv)
    {
        if (counts[x] == 0)
            continue;
        result += counts[x] * 6;

        if (prev != '\0')
            result -= color_to_value[x] - color_to_value[prev];

        prev = x;
    }

    return std::to_string(result);
}