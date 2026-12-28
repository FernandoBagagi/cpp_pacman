#include "Player.hpp"

Player::Player(int x, int y) : x(x), y(y) {}

int Player::getX() const
{
    return x;
}

int Player::getY() const
{
    return y;
}

void Player::move(int dx, int dy) {
    x += dx;
    y += dy;
}

void Player::reset(int x, int y)
{
    this->x = x;
    this->y = y;
}
