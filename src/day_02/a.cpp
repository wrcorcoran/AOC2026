#include "src/helpers/map.h"
#include "src/helpers/utils.h"

std::string day02a(std::istream &in)
{
    std::unordered_map<char, int> color_to_value = {
        {'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};

    ull result = 0;
    char prev = 'r'; // not in the string
    for (char next : std::views::istream<char>(in))
    {
        int diff = color_to_value[next] - color_to_value[prev];

        result += (diff > 0) ? diff : 6 + diff;
        prev = next;
    }

    return std::to_string(result);
}
