#pragma once

#include "Posicao.hpp"
#include <string>
#include <vector>

class Map
{
  private:
    std::vector<std::string> grid;

  public:
    Map();

    const std::vector<std::string> &getGrid() const;

    bool isWalkable(int, int) const;

    bool hasPellets() const;

    bool consumePellet(Posicao);
};
