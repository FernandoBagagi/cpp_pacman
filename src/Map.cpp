#include "Map.hpp"

Map::Map()
{
    grid = {
        "#####################",
        "#.........#.........#",
        "#.###.###.#.###.###.#",
        "#...................#",
        "#.###.#.#####.#.###.#",
        "#...................#",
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
    for (const auto& row : grid)
    {
        if (row.find('.') != std::string::npos) {
            return true;
        }
    }

    return false;
}

bool Map::consumePellet(int x, int y)
{
    if (!isWalkable(x, y))
    {
        return false;
    }

    if (grid[y][x] == '.')
    {
        grid[y][x] = ' ';
        return true;
    }

    return false;
}
