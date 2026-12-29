#pragma once
#include "Map.hpp"
#include "Position.hpp"

class Ghost
{
  private:
    Position position;

  public:
    explicit Ghost(Position = Position{19, 5});

    int getX() const;
    int getY() const;

    void update(const Map &);
};
