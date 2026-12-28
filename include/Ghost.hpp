#pragma once
#include "Map.hpp"

class Ghost
{
private:
    int x;
    int y;

public:
    Ghost(int x, int y);

    int getX() const;
    int getY() const;

    void update(const Map &map);

    void reset(int x, int y);
};
