#include "src/helpers/utils.h"
#pragma once

const std::unordered_map<char, int> BASE = {{'|', 2}, {'-', 3}, {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13}};
constexpr std::array<std::pair<int, int>, 4> dirs{{{0, 1}, {1, 0}, {0, -1}, {-1, 0}}};
const std::map<std::set<std::pair<int, int>>, char> neighbors_to_char{
    {{{1, 0}, {-1, 0}}, '|'},
    {{{0, 1}, {0, -1}}, '-'},
    {{{0, 1}, {1, 0}}, 'F'},
    {{{1, 0}, {0, -1}}, '7'},
    {{{0, 1}, {-1, 0}}, 'L'},
    {{{0, -1}, {-1, 0}}, 'J'},
};

const std::map<char, std::array<std::pair<int, int>, 2>> char_to_entry_dirs{
    {'|', {{{1, 0}, {-1, 0}}}},  // down, up
    {'-', {{{0, 1}, {0, -1}}}},  // right, left
    {'F', {{{0, -1}, {-1, 0}}}}, // left, up
    {'7', {{{0, 1}, {-1, 0}}}},  // right, up
    {'L', {{{1, 0}, {0, -1}}}},  // down, left
    {'J', {{{0, 1}, {1, 0}}}},   // right, down
};

const std::map<char, std::array<std::pair<int, int>, 2>> char_to_exit_dirs{
    {'|', {{{1, 0}, {-1, 0}}}},  // down, up
    {'-', {{{0, 1}, {0, -1}}}},  // right, left
    {'F', {{{1, 0}, {0, 1}}}},   // down, right
    {'7', {{{1, 0}, {0, -1}}}},  // down, left
    {'L', {{{0, 1}, {-1, 0}}}},  // right, up
    {'J', {{{-1, 0}, {0, -1}}}}, // up, left
};

inline void deduce_traces(std::vector<std::vector<char>> &grid)
{
    int changes = 1;
    while (changes > 0)
    { // not steady state
        changes = 0;
        for (uint i = 0; i < grid.size(); i++)
        {
            for (uint j = 0; j < grid[0].size(); j++)
            {
                if (grid[i][j] != '.')
                    continue;

                std::set<std::pair<int, int>> forced_edges;
                std::set<std::pair<int, int>> optional_edges;
                for (auto [dx, dy] : dirs)
                {
                    int ix = i + dx;
                    int jy = j + dy;

                    if (ix < 0 || jy < 0 || ix >= grid.size() || jy >= grid[0].size())
                        continue;

                    char new_cell = grid[ix][jy];

                    if (new_cell == '#')
                        continue;

                    if (new_cell == '.')
                    {
                        optional_edges.insert({dx, dy});
                        continue;
                    }

                    if (std::ranges::contains(char_to_entry_dirs.at(new_cell), std::pair{dx, dy}))
                    {
                        forced_edges.insert({dx, dy});
                    }
                }

                if (forced_edges.size() == 2)
                {
                    grid[i][j] = neighbors_to_char.at(forced_edges);
                    changes += 1;
                }
                else
                {
                    forced_edges.insert_range(optional_edges);
                    if (forced_edges.size() == 2)
                    {
                        grid[i][j] = neighbors_to_char.at(forced_edges);
                        changes += 1;
                    }
                }
            }
        }
    }
}

inline ull score(const std::vector<std::vector<char>> &grid)
{
    ull result = 0;

    for (uint i = 0; i < grid.size(); i++)
    {
        for (uint j = 0; j < grid[0].size(); j++)
        {
            if (!BASE.contains(grid[i][j]))
                continue;
            result += BASE.at(grid[i][j]) * (1 + i + (j * 1000));
        }
    }

    return result;
}