#include "player.h"

Player::Player(int row, int col, const QString &color)
    :
    row(row),
    col(col),
    color(color)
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