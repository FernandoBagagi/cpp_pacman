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

    void move(int dx, int dy);

    void reset(int x, int y);
};
