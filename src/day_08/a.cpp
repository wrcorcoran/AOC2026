#include "src/helpers/map.h"
#include "src/helpers/utils.h"

std::string day08a(std::istream &in)
{
    std::string seed;
    uint start;
    uint length;

    int i = 0; // this is the line
    for (std::string line; std::getline(in, line);)
    {
        std::string_view sv(line);
        std::string_view second = sv.substr(sv.find(':') + 2);
        if (i == 0)
            seed = std::string(second);
        else if (i == 1)
            start = std::stoi(std::string(second));
        else
            length = std::stoi(std::string(second));

        i += 1;
    }

    assert(start >= 0 && length >= 1);

    // I realize you can (probably?) do this by just keeping
    // a limited amount of characters, but ~1500 is small enough
    int n = 1;
    while ((start + length - 1) > seed.size()) {
        int round_start = n - 1;
        int round_end = 2 * (n - 1); // inclusive end

        for (int i = round_end; i >= round_start; i--) {
            seed.push_back(seed[i]);
        }

        n += 1;
    }

    std::cout << seed << std::endl;

    std::string result = seed.substr(start - 1, length);

    return result;
}