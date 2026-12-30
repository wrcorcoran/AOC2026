#include <iostream>
#include <fstream>
#include "src/helpers/map.h"
#include <map>
#include <string>

/*
 * MAP: (string, function pointer)
 */
std::map<std::string, std::string (*)(std::istream &)> function_map = {
    {"day_01/a", day01a},
    {"day_01/b", day01b},
    {"day_02/a", day02a},
    {"day_02/b", day02b},
    {"day_03/a", day03a},
    {"day_03/b", day03b},
    {"day_04/a", day04a},
    {"day_04/b", day04b},
    {"day_05/a", day05a},
    {"day_05/b", day05b},
    {"day_06/a", day06a},
    {"day_06/b", day06b},
    {"day_07/a", day07a},
    // {"day_07/b", day07b},
    {"day_08/a", day08a},
    {"day_08/b", day08b},
    {"day_09/a", day09a},
    // {"day_09/b", day09b},
    {"day_10/a", day10a},
    {"day_10/b", day10b},
    {"day_11/a", day11a},
    {"day_11/b", day11b},
    {"day_12/a", day12a},
    // {"day_12/b", day12b},
};

int main(int argc, char **argv)
{
    std::cout << "Welcome to AOC 2026!\n"
              << std::endl;

    std::string want = argc > 1 ? std::string(argv[1]) + "/" + (argc > 2 ? argv[2] : "") : "";

    for (auto &elem : function_map)
    {
        if (!elem.first.starts_with(want))
            continue;
        std::ifstream in("input/" + elem.first + ".in");
        std::cout << elem.first << std::endl;
        std::cout << "\t" << elem.second(in) << std::endl;
    }

    return 0;
}
