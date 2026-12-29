#include "Map.hpp"
#include <algorithm>

Map::Map()
{
    grid = {"#####################", "#.........#.........#", "#.###.###.#.###.###.#",
            "#...................#", "#.###.#.#####.#.###.#", "#...................#",
            "#####################"};
}

const std::vector<std::string> &Map::getGrid() const
{
    return grid;
}

bool Map::isWalkable(int x, int y) const
{
    if (y < 0 || y >= static_cast<int>(grid.size()))
    {
        return false;
    }

    if (x < 0 || x >= static_cast<int>(grid[y].size()))
    {
        return false;
    }

    return grid[y][x] != '#';
}

bool Map::hasPellets() const
{
    return std::any_of(grid.begin(),                                                      //
                       grid.end(),                                                        //
                       [](const auto &row) { return row.find('.') != std::string::npos; } //
    );
}

bool Map::consumePellet(Posicao posicao)
{
    if (!isWalkable(posicao.getX(), posicao.getY()))
    {
        return false;
    }

    if (grid[posicao.getY()][posicao.getX()] == '.')
    {
        grid[posicao.getY()][posicao.getX()] = ' ';
        return true;
    }

    return false;
}
