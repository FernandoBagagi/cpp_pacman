#include "Ghost.hpp"
#include <random>

Ghost::Ghost(int x, int y) : x(x), y(y) {}

int Ghost::getX() const { return x; }
int Ghost::getY() const { return y; }

void Ghost::update(const Map &map)
{
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(0, 3);

    const int directions[4][2] = {
        {0, -1},
        {0, 1},
        {-1, 0},
        {1, 0}};

    const int direction = dist(rng);

    const int nx = x + directions[direction][0];
    const int ny = y + directions[direction][1];

    if (map.isWalkable(nx, ny))
    {
        x = nx;
        y = ny;
    }
}

void Ghost::reset(int x, int y)
{
    this->x = x;
    this->y = y;
}
