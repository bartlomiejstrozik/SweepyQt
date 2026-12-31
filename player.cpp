#include "player.h"

Player::Player(int row, int col, const QString &color, int lastMine)
    :
    row(row),
    col(col),
    color(color),
    lastMine(lastMine)
{

}

int Player::getRow() const
{
    return row;
}

int Player::getCol() const
{
    return col;
}

void Player::setPosition(int row, int col)
{
    this->row = row;
    this->col = col;
}

const QString &Player::getColor() const
{
    return color;
}

int Player::getScore() const
{
    return score;
}

void Player::addPoints(int points)
{
    score += points;
}

void Player::exploded()
{
    isAlive = false;
}

bool Player::getIsAlive() const
{
    return isAlive;
}

void Player::setLastMine(int minesToEnd)
{
    lastMine = minesToEnd;
}

int Player::getLastMine() const
{
    return lastMine;
}