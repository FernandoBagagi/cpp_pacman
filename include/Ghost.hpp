#pragma once
#include "Map.hpp"

class Ghost
{
  private:
    int x;
    int y;

  public:
    Ghost(int, int);

    int getX() const;
    int getY() const;

    void update(const Map &);

    void reset(int, int);
};
