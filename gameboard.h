#ifndef GAMEBOARD_H
#define GAMEBOARD_H

#include <QWidget>
#include <QVector>
#include <QShortcut>

#include "cell.h"

class GameBoard : public QWidget
{
    Q_OBJECT

public:
    explicit GameBoard(int width, int height, QWidget* parent = nullptr);

    // Gettery dotyczące ogólnych danych o planszy i położeniu gracza
    Cell *getCell(int row, int col) const;
    int getPlayerRow() const;
    int getPlayerCol() const;

    // Gettery pól związanych z liczbą min na planszy
    int getTotalNumberOfMines() const;
    int getRemainingMines() const;

private slots:

    // Sloty, które wykonają się w reakcji na zdarzenia klawiszy strzałki
    void movePlayerRight();
    void movePlayerLeft();
    void movePlayerDown();
    void movePlayerUp();
    void movePlayer(int dr, int dc);
    void uncoverTile();
    void uncoverExactTile(int r, int c);

private:

    QVector<Cell*>* getAdjacentCells(int row, int col);

    // Podstawowe parametry planszy
    int boardWidth;
    int boardHeight;
    const int tileSize = 20;

    QVector<QVector<Cell*>> cells;

    // Dane dotyczące statusu liczby aktywnych min na planszy
    static constexpr double fillingRatio = 0.18;
    int totalNumberOfMines;
    int remainingMines;

    // Aktualna pozycja gracza
    int playerRow;
    int playerCol;

    // Funkcje związane z przygotowaniem planszy gry
    void createCells();
    void initializeBoard();
    void setupShortcuts();
    void setContextAndAutoRepeat(QShortcut* shortcut);

    // Podfunkcje wywoływanie przy inicjalizacji planszy
    void spawnMines(int totalNumberOfMines);
    bool assignNumberOfMinesAroundToCells();
    bool areCornersSafe();
};

#endif // GAMEBOARD_H
