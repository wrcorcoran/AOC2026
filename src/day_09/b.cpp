#include "src/helpers/map.h"
#include "src/day_09/utils.h"

///// union finds

class UnionFind
{
private:
    UnionFind *parent = nullptr;
    std::pair<uint, uint> cell;

public:
    UnionFind(std::pair<uint, uint> c);
    ~UnionFind();
    UnionFind *find();
    void unite(UnionFind *b);
};

UnionFind::UnionFind(std::pair<uint, uint> c)
{
    cell = c;
}

UnionFind::~UnionFind()
{
}

UnionFind *UnionFind::find()
{
    if (!parent)
        return this;

    UnionFind *new_parent = parent->find();
    parent = new_parent;
    return parent;
}

void UnionFind::unite(UnionFind *b)
{
    UnionFind *currParent = this->find();
    if (currParent == b->find())
    {
        return;
    }

    if (!b->parent)
    {
        b->parent = currParent;
    }
    else
    {
        b->parent->parent = currParent;
    }
}

///// typedefs

typedef std::vector<std::vector<std::set<std::pair<uint, uint>>>> graphType;
typedef std::map<std::pair<uint, uint>, UnionFind *> unionFindMapType;
typedef std::set<std::pair<uint, uint>> blockSetType;
///// functions

graphType generate_graph(const std::vector<std::vector<char>> &grid)
{
    graphType graph(
        grid.size(),
        std::vector<std::set<std::pair<uint, uint>>>(grid[0].size()));

    for (uint i = 0; i < grid.size(); i++)
    {
        for (uint j = 0; j < grid[0].size(); j++)
        {
            if (grid[i][j] == '.' || grid[i][j] == '#')
                continue;

            for (auto &[dx, dy] : char_to_exit_dirs.at(grid[i][j]))
            {
                std::pair<uint, uint> new_cell = {i + dx, j + dy};
                graph[i][j].insert(new_cell);
                graph[new_cell.first][new_cell.second].insert(std::pair{i, j});
            }
        }
    }

    return graph;
}

blockSetType find_blocks(const std::vector<std::vector<char>> &grid)
{
    blockSetType blocks;

    for (uint i = 0; i < grid.size(); i++)
    {
        for (uint j = 0; j < grid[0].size(); j++)
        {
            if (grid[i][j] == '#')
                blocks.insert(std::pair{i, j});
        }
    }

    return blocks;
}

unionFindMapType generate_union_finds(const graphType &graph, const blockSetType &blocks)
{
    unionFindMapType unionFinds;

    for (uint i = 0; i < graph.size(); i++)
    {
        for (uint j = 0; j < graph[0].size(); j++)
        {
            if (blocks.contains(std::pair{i, j}))
                continue;
            unionFinds[std::pair{i, j}] = new UnionFind(std::pair{i, j});
        }
    }

    for (uint i = 0; i < graph.size(); i++)
    {
        for (uint j = 0; j < graph[0].size(); j++)
        {
            for (auto neighbor : graph[i][j])
            {
                unionFinds.at(std::pair{i, j})->unite(unionFinds.at(neighbor));
            }
        }
    }

    return unionFinds;
}

void update_grid(const graphType &graph, std::vector<std::vector<char>> &grid)
{
    for (uint i = 0; i < graph.size(); i++)
    {
        for (uint j = 0; j < graph[0].size(); j++)
        {
            std::set<std::pair<int, int>> neighbor_diffs;

            for (auto neighbor : graph[i][j])
            {
                // compute diff
                uint dx = neighbor.first - i;
                uint dy = neighbor.second - j;
                neighbor_diffs.insert({dx, dy});
            }

            if (neighbor_diffs.size() == 2)
            {
                grid[i][j] = neighbors_to_char.at(neighbor_diffs);
            }
        }
    }
}

void merge_cells(graphType &graph, unionFindMapType &unionFinds, const blockSetType &blocks)
{
    // find all cells that have degree < 2
    std::vector<coord> openCells;

    for (uint i = 0; i < graph.size(); i++)
    {
        for (uint j = 0; j < graph[0].size(); j++)
        {
            coord cell = std::pair{i, j};
            if (graph[i][j].size() < 2 && !blocks.contains(cell))
                openCells.push_back(cell);
        }
    }

    // while number of open cells greater than 2, merge!
    int prev_size = std::numeric_limits<int>::max();
    while (openCells.size() > 2)
    {
        if (openCells.size() == prev_size)
            return;
        std::vector<coord> newOpenCells;

        for (auto cell : openCells)
        {
            if (graph[cell.first][cell.second].size() == 2)
                continue;
            // if only one possible neighbor, add the connection
            // otherwise, keep in open cells
            std::vector<coord> possibleNeighbors;
            for (auto dir : dirs)
            {
                std::pair<uint, uint> newCell = std::pair{cell.first + dir.first, cell.second + dir.second};
                if (graph[cell.first][cell.second].contains(newCell) || blocks.contains(newCell))
                    continue;

                if (newCell.first < 0 || newCell.first >= graph.size() || newCell.second < 0 || newCell.second >= graph[0].size())
                    continue;

                if (graph[newCell.first][newCell.second].size() >= 2)
                {
                    continue;
                }

                if (unionFinds.at(cell)->find() == unionFinds.at(newCell)->find())
                {
                    continue;
                }

                possibleNeighbors.push_back(newCell);
            }

            if (possibleNeighbors.size() == 2 - graph[cell.first][cell.second].size())
            {
                for (auto newCell : possibleNeighbors)
                {
                    unionFinds.at(cell)->unite(unionFinds.at(newCell));
                    graph[cell.first][cell.second].insert(newCell);
                    graph[newCell.first][newCell.second].insert(cell);
                }
            }
            else
            {
                newOpenCells.push_back(cell);
            }
        }

        prev_size = openCells.size();
        openCells = std::move(newOpenCells);
    }

    assert(openCells.size() == 2);
    coord one = openCells[0];
    coord two = openCells[1];
    graph[one.first][one.second].insert(two);
    graph[two.first][two.second].insert(one);
}

std::string day09b(std::istream &in)
{
    std::vector<std::vector<char>> grid;

    for (std::string line; std::getline(in, line);)
    {
        grid.emplace_back(line.begin(), line.end());
    }

    // process the grid
    // find the obvious ones
    deduce_traces(grid);

    // create graph
    graphType graph = generate_graph(grid);
    std::set<std::pair<uint, uint>> blocks = find_blocks(grid);

    // create union find
    unionFindMapType unionFinds = generate_union_finds(graph, blocks);

    // finish graph (core algorithm)
    merge_cells(graph, unionFinds, blocks);

    // update grid
    update_grid(graph, grid);

    // score the grid
    ull result = score(grid);

    return std::to_string(result);
}