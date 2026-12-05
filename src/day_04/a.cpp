#include "src/helpers/map.h"
#include "src/helpers/utils.h"

std::string day04a(std::istream &in)
{
    ull result = 0;
    std::vector<std::vector<char>> barcodes;

    for (std::string line; std::getline(in, line);)
    {
        barcodes.emplace_back(line.begin(), line.end());
    }

    uint number_of_barcodes = barcodes.size();

    for (uint t = 0; t < number_of_barcodes; t++)
    {
        uint k = 1;
        while (k < barcodes[t].size())
        {
            std::vector<char> guess(k, '?');
            // std::println("{}", guess);
            bool success = true;
            for (uint i = 0; i < barcodes[t].size(); i++)
            {
                // std::println("guess {}, barc {}", guess, barcodes[t][i]);
                if (guess[i % k] == barcodes[t][i] || '?' == barcodes[t][i])
                {
                    // std::println("continuing here {}", barcodes[t][i]);
                    continue;
                }
                else if (guess[i % k] == '?')
                {
                    guess[i % k] = barcodes[t][i];
                    continue;
                }

                success = false;
                break;
            }
            if (success)
                break;

            k++;
        }

        result += k;
    }

    return std::to_string(result);
}
