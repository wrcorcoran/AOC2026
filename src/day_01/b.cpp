#include "src/helpers/map.h"
#include "src/helpers/utils.h"

std::string day01b(std::istream &in)
{
    std::map<int, int> counts;

    for (int x : std::views::istream<int>(in))
    {
        counts[x] += 1;
    }

    std::vector<std::tuple<int, int>> counts_to_item;

    for (auto &[id, count] : counts)
    {
        counts_to_item.push_back({-count, id});
    }

    std::priority_queue<std::tuple<int, int>> max_heap(counts_to_item.begin(), counts_to_item.end());

    ull result = 1;
    for (int i = 0; i < 3; i++)
    {
        auto [count, id] = max_heap.top();
        result *= id;
        max_heap.pop();
    }

    return std::to_string(result);
}
