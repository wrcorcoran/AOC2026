#include "src/helpers/map.h"
#include "src/helpers/utils.h"

const int DEPTH = 9;

typedef long long ll;
typedef std::unordered_map<char, std::vector<std::vector<char>>> char_map;
constexpr std::array<std::pair<int, int>, 4> dirs{{{0, -1}, {1, 0}, {-1, 0}, {0, 1}}};
enum class Dir
{
    L,
    B,
    T,
    R
};

constexpr std::array<Dir, 4> directions = {Dir::L, Dir::B, Dir::T, Dir::R};
using DirsDist = std::map<Dir, ull>;

std::pair<int, int> start_to_loc(int n, int m, Dir start_dir)
{
    switch (start_dir)
    {
    case Dir::L:
        return {n / 2, 0};
    case Dir::B:
        return {n - 1, m / 2};
    case Dir::T:
        return {0, m / 2};
    case Dir::R:
        return {n / 2, m - 1};
    }
    throw std::invalid_argument("bad direction");
}

DirsDist bfs(const std::vector<std::vector<char>> &mundane, Dir start_dir)
{
    constexpr ull INF = std::numeric_limits<ull>::max();
    DirsDist distances{{Dir::L, INF}, {Dir::B, INF}, {Dir::T, INF}, {Dir::R, INF}};
    int n = mundane.size();
    int m = mundane[0].size();

    std::pair<int, int> starting_spot = start_to_loc(n, m, start_dir);

    std::queue<std::pair<int, int>> queue;
    std::set<std::pair<int, int>> visited;
    std::map<std::pair<int, int>, ull> dists;

    queue.push(starting_spot);
    visited.insert(starting_spot);
    dists[starting_spot] = 0;

    while (queue.size() > 0)
    {
        std::pair<int, int> top = queue.front();
        queue.pop();

        for (auto &dir : dirs)
        {
            std::pair<int, int> new_loc = {top.first + dir.first, top.second + dir.second};
            if (!visited.contains(new_loc) && new_loc.first >= 0 && new_loc.second >= 0 && new_loc.first < n && new_loc.second < m && mundane[new_loc.first][new_loc.second] == '.')
            {
                dists[new_loc] = dists.at(top) + 1;
                queue.push(new_loc);
                visited.insert(new_loc);
            }
        }
    }

    for (auto &dir : directions)
    {
        auto it = dists.find(start_to_loc(n, m, dir));
        distances[dir] = it != dists.end() ? it->second
                                           : INF;
    }

    return distances;
}

DirsDist dijkstras(const std::vector<std::vector<char>> &grid, const std::map<std::pair<char, Dir>, DirsDist> &shortest_paths, Dir start_dir)
{

    constexpr ull INF = std::numeric_limits<ull>::max();
    DirsDist distances{{Dir::L, INF}, {Dir::B, INF}, {Dir::T, INF}, {Dir::R, INF}};
    int n = grid.size();
    int m = grid[0].size();

    std::pair<int, int> starting_spot = start_to_loc(n, m, start_dir);
    using State = std::tuple<ull, std::pair<int, int>, Dir>; // dist, loc, in
    std::priority_queue<State, std::vector<State>, std::greater<State>> queue;
    std::set<std::pair<std::pair<int, int>, Dir>> visited;

    queue.push({0, start_to_loc(n, m, start_dir), start_dir});

    while (queue.size() > 0)
    {
        auto [d, loc, in] = queue.top();
        queue.pop();
        if (!visited.insert({loc, in}).second)
            continue;

        for (int i = 0; i < 4; i++)
        {
            Dir out = directions[i];
            ull cost = shortest_paths.at({grid[loc.first][loc.second], in}).at(out);
            if (cost == INF)
                continue;

            if (loc == start_to_loc(n, m, out))
                distances[out] = std::min(distances[out], d + cost);

            std::pair<int, int> new_loc = {loc.first + dirs[i].first, loc.second + dirs[i].second};
            if (new_loc.first >= 0 && new_loc.second >= 0 && new_loc.first < n && new_loc.second < m)
                queue.push({d + cost + 1, new_loc, static_cast<Dir>(3 - i)});
        }
    }

    return distances;
}

ull find_shortest_path(char_map recursive, char_map mundane, std::vector<char> letters, char start)
{
    // pre-compute shortest in "mundane"
    std::map<std::pair<char, Dir>, DirsDist> shortest_paths;

    for (const char &letter : letters)
    {
        for (const auto &start_dir : directions)
            shortest_paths[{letter, start_dir}] = bfs(mundane[letter], start_dir);
    }

    // DP -- unordered map that maps letters to distance across them
    // repeat for DEPTH times
    for (auto _ : std::views::iota(0, DEPTH))
    {
        std::map<std::pair<char, Dir>, DirsDist> new_shortest_paths;

        for (const char &letter : letters)
            for (const auto &start_dir : directions)
                new_shortest_paths[{letter, start_dir}] = dijkstras(recursive[letter], shortest_paths, start_dir);

        shortest_paths = new_shortest_paths;
    }

    // return dp[T]
    return shortest_paths[{start, Dir::L}].at(Dir::R);
}

std::string day12a(std::istream &in)
{
    char_map recursive;
    char_map mundane;
    std::vector<char> letters;

    std::string header;
    std::string skip;
    std::string line;
    while (std::getline(in, header))
    {
        char workingChar = header[6];
        letters.push_back(workingChar);

        // skip line
        std::getline(in, skip);

        while (std::getline(in, line) && !line.empty())
        {
            recursive[workingChar].emplace_back(line.begin(), line.end());
        }

        while (std::getline(in, line) && !line.empty())
        {
            mundane[workingChar].emplace_back(line.begin(), line.end());
        }

        std::getline(in, skip);
    }

    ull shortest_path_to_rhs = find_shortest_path(recursive, mundane, letters, 'T');

    std::string result = std::to_string(shortest_path_to_rhs);

    return result;
}