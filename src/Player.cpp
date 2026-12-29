#include "Player.hpp"

Player::Player(Position position) : position(position)
{
}

int Player::getX() const
{
    return this->position.x;
}

int Player::getY() const
{
    return this->position.y;
}

void Player::move(int dx, int dy)
{
    this->position.x += dx;
    this->position.y += dy;
}

void Player::reset(Position newPosition)
{
    this->position = newPosition;
}
