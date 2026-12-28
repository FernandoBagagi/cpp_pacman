#pragma once

#include <vector>
#include <string>

class Map
{
private:
    std::vector<std::string> grid;

public:
    Map();

    const std::vector<std::string> &getGrid() const;

    bool isWalkable(int x, int y) const;

    bool hasPellets() const;

    bool consumePellet(int x, int y);
};
