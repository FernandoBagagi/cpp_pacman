#include "Ghost.hpp"
#include <array>
#include <random>

Ghost::Ghost(int x, int y) : x(x), y(y)
{
}

int Ghost::getX() const
{
    return x;
}

int Ghost::getY() const
{
    return y;
}

void Ghost::update(const Map &map)
{
    static std::mt19937 rng(std::random_device{}()); // NOSONAR
    std::uniform_int_distribution dist(0, 3);

    constexpr std::array directions{std::array{0, -1}, std::array{0, 1}, std::array{-1, 0},
                                    std::array{1, 0}};

    const int direction = dist(rng);

    const int nx = x + directions[direction][0];
    const int ny = y + directions[direction][1];

    if (map.isWalkable(nx, ny))
    {
        x = nx;
        y = ny;
    }
}

void Ghost::reset(int newX, int newY)
{
    this->x = newX;
    this->y = newY;
}
