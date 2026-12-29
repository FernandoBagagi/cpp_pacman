#pragma once

class Player
{
  private:
    int x;
    int y;

  public:
    Player(int, int);

    int getX() const;
    int getY() const;

    void move(int, int);

    void reset(int, int);
};
