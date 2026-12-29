#include "Ghost.hpp"
#include <array>
#include <random>

Ghost::Ghost(Position position) : position(position)
{
}

int Ghost::getX() const
{
    return this->position.x;
}

int Ghost::getY() const
{
    return this->position.y;
}

void Ghost::update(const Map &map)
{
    static std::mt19937 rng(std::random_device{}()); // NOSONAR
    std::uniform_int_distribution dist(0, 3);

    constexpr std::array directions{std::array{0, -1}, std::array{0, 1}, std::array{-1, 0},
                                    std::array{1, 0}};

    const int direction = dist(rng);

    const int nx = this->position.x + directions[direction][0];
    const int ny = this->position.y + directions[direction][1];

    if (map.isWalkable(nx, ny))
    {
        this->position.x = nx;
        this->position.y = ny;
    }
}
