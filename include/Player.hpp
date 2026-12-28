#pragma once

class Player
{
private:
    int x;
    int y;

public:
    Player(int x, int y);

    int getX() const;
    int getY() const;
};
