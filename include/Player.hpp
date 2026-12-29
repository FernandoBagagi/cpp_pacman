#pragma once
#include "Position.hpp"

class Player
{
  private:
    Position position;

  public:
    explicit Player(Position = Position{1, 1});

    int getX() const;
    int getY() const;

    void move(int, int);

    void reset(Position = Position{1, 1});
};
