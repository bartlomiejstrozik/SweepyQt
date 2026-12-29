#ifndef PLAYER_H
#define PLAYER_H

#include <QString>

class Player
{
public:
    Player(int row, int col, const QString &color);

    // Pozycja gracza
    int getRow() const;
    int getCol() const;
    void setPosition(int row, int col);

    // Kolor gracza
    const QString &getColor() const;

    // Punktacja gracza
    int getScore() const;
    void addPoints(int points);

private:
    int row;
    int col;
    QString color;
    int score = 0;
    bool isDead = false;

};

#endif // PLAYER_H
