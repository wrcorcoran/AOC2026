#include "src/helpers/map.h"
#include "src/helpers/utils.h"

std::set<std::pair<int, long long>> cache;

struct Line
{
    bool plus, cond, gt;
    long long x, value;
};

std::pair<long long, long long> bound_updates(long long lb, long long ub, const Line &line)
{
    if (line.plus)
        return std::pair{std::sub_sat(lb, line.x), std::sub_sat(ub, line.x)};
    return std::pair{std::sub_sat(line.x, ub), std::sub_sat(line.x, lb)};
}

std::vector<std::pair<long long, long long>> previous(long long acc, const std::vector<Line> &lines)
{
    std::vector<std::pair<long long, long long>> intervals = {std::pair{acc, acc}};

    for (int i = lines.size() - 1; i >= 0; i--)
    {
        Line line = lines[i];
        std::vector<std::pair<long long, long long>> new_intervals;

        for (const auto [lb, ub] : intervals)
        {
            auto [old_lb, old_ub] = bound_updates(lb, ub, line);
            if (line.cond && line.gt)
            {

                // keep the port that could've been skipped
                if (lb <= line.value)
                    new_intervals.push_back({lb, std::min(ub, line.value)});

                if (old_lb <= line.value && old_ub <= line.value)
                    // are both old bounds outside of the range
                    continue;
                else if (old_ub > line.value && old_lb > line.value)
                    // are both in the range?
                    new_intervals.push_back({old_lb, old_ub});
                else
                    new_intervals.push_back({line.value + 1, old_ub});
            }
            else if (line.cond)
            {
                if (ub >= line.value)
                    new_intervals.push_back({std::max(lb, line.value), ub});

                if (old_lb >= line.value && old_ub >= line.value)
                    continue;
                else if (old_ub < line.value && old_lb < line.value)
                    new_intervals.push_back({old_lb, old_ub});
                else
                    new_intervals.push_back({old_lb, line.value - 1});
            }
            else
            {
                new_intervals.push_back({old_lb, old_ub});
            }
        }

        if (new_intervals.empty())
        {
            intervals = new_intervals;
            continue;
        }

        std::sort(new_intervals.begin(), new_intervals.end());

        std::vector<std::pair<long long, long long>> intervals_merged = {};
        intervals_merged.push_back(new_intervals[0]);
        long long prev_ub = intervals_merged[0].second;
        for (auto &[new_lb, new_ub] : new_intervals | std::views::drop(1))
        {
            if (prev_ub + 1 >= new_lb)
            {
                prev_ub = std::max(new_ub, prev_ub);
                intervals_merged.back().second = prev_ub;
            }
            else
            {
                intervals_merged.push_back({new_lb, new_ub});
                prev_ub = new_ub;
            }
        }

        intervals = intervals_merged;
    }

    return intervals;
}

std::string day11b(std::istream &in)
{
    std::vector<Line> lines;

    for (std::string line; std::getline(in, line);)
    {
        std::istringstream ss{line};

        // asked claude for some c++ parsing tips
        // acc = <lhs> <op> <rhs> [if acc <cmp> <value>]
        std::string skip, lhs, op, rhs, cmp;
        Line ll;
        ss >> skip >> skip >> lhs >> op >> rhs;
        ss >> skip >> skip >> cmp >> ll.value;
        ll.plus = op.at(0) == '+';
        ll.x = (ll.plus) ? std::stoll(rhs) : std::stoll(lhs);
        ll.cond = !cmp.empty();
        ll.gt = (ll.cond && cmp.at(0) == '>') ? true : false;
        lines.push_back(ll);
    }

    std::vector<std::pair<long long, long long>> intervals = previous(2026, lines);

    ull res = 0;
    for (auto &[start, end] : intervals)
    {
        res += (end - start) + 1;
    }

    std::string result = std::format("{}", res);

    return result;
}
