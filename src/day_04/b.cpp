#include "src/helpers/map.h"
#include "src/helpers/utils.h"

std::string day04b(std::istream &in)
{
    ull result = 0;
    std::vector<char> barcode;

    for (std::string line; std::getline(in, line);)
    {
        barcode.insert(barcode.end(), line.begin(), line.end());
    }

    uint k = 1;
    while (k < barcode.size())
    {
        std::vector<char> guess(k, '?');
        bool success = true;
        for (uint i = 0; i < barcode.size(); i++)
        {
            if (guess[i % k] == barcode[i] || '?' == barcode[i])
            {
                continue;
            }
            else if (guess[i % k] == '?')
            {
                guess[i % k] = barcode[i];
                continue;
            }

            success = false;
            break;
        }
        if (success)
            break;

        k++;
    }

    return std::to_string(k);
}
