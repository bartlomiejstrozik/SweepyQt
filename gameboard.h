#ifndef GAMEBOARD_H
#define GAMEBOARD_H

#include <QWidget>
#include <QVector>

#include "cell.h"

class GameBoard : public QWidget
{
    Q_OBJECT

public:
    explicit GameBoard(int width, int height, QWidget* parent = nullptr);

    Cell *getCell(int row, int col) const;

    int getPlayerRow() const;
    int getPlayerCol() const;

private slots:
    void movePlayerRight();
    void movePlayerLeft();
    void movePlayerDown();
    void movePlayerUp();
    void movePlayer(int dr, int dc);

private:
    int boardWidth;
    int boardHeight;

    const int tileSize = 20;

    QVector<QVector<Cell*>> cells;

    //Aktualna pozycja gracza
    int playerRow;
    int playerCol;

    void spawnMines();
    bool assignNumberOfMinesAroundToCells();
};

#endif // GAMEBOARD_H
