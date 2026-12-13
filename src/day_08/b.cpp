#include "src/helpers/map.h"
#include "src/helpers/utils.h"

const ull ADDITIVE = 100000000000000;
std::unordered_map<ull, char> char_cache;

ull triangle_number(ull i)
{
    return (i) * (i + 1) / 2;
}

// assumes ax^2 + bx - c
// and a == 1, b == 1
ull inverse_triangle_number(ull a, ull b, ull c)
{
    assert(a == 1 && b == 1);

    long double la = static_cast<long double>(a);
    long double lb = static_cast<long double>(b);
    long double lc = static_cast<long double>(c);

    long double b2_4ac = 4.0L * la * lc;
    long double discriminant = (lb * lb) + b2_4ac; // given assumption above
    long double root = std::sqrtl(discriminant);
    long double result = (root - lb) / (2.0L * la);

    return static_cast<ull>(std::ceill(result));
}

ull previous_index(ull i, ull n, ull seed_len)
{
    return n - 1 + triangle_number(n) - i - 1 + seed_len;
}

ull original_idx(ull i, ull seed_size)
{
    if (char_cache.contains(i))
        return char_cache.at(i);

    if (i < seed_size)
        return i;

    ull step = inverse_triangle_number(1, 1, 2 * (i - seed_size + 1));
    ull new_i = previous_index(i, step, seed_size);

    char_cache.insert_or_assign(i, original_idx(new_i, seed_size));

    return char_cache.at(i);
}

std::string day08b(std::istream &in)
{
    std::string seed;
    ull start;
    ull length;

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

    std::string result = "";

    for (ull i = 0; i < length; i++)
    {
        result.push_back(seed[original_idx(start + ADDITIVE + i - 1, seed.size())]);
    }

    return result;
}