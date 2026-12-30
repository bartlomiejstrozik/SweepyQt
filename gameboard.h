#ifndef GAMEBOARD_H
#define GAMEBOARD_H

#include <QWidget>
#include <QVector>
#include <QShortcut>

#include "cell.h"
#include "player.h"

class GameBoard : public QWidget
{
    Q_OBJECT

public:
    explicit GameBoard(int width, int height, QWidget* parent = nullptr);

    int getScore() const;

    // Gettery dotyczące ogólnych danych o planszy i położeniu gracza
    Cell *getCell(int row, int col) const;
    int getPlayerRow() const;
    int getPlayerCol() const;

    // Gettery pól związanych z liczbą min na planszy
    int getTotalNumberOfMines() const;
    int getRemainingMines() const;

    int getPlayerScore(const QString &color) const;

signals:
    void scoreChanged(int newScore);
    void remainingMinesChanged(int newMinesAmount);
    void gameFinished(bool successfully);
    void playerScoreChanged(const QString &color, int newScore);

private slots:

    // Sloty, które wykonają się w reakcji na zdarzenia klawiszy strzałki
    void movePlayerRight();
    void movePlayerLeft();
    void movePlayerDown();
    void movePlayerUp();

    void movePlayerRight2();
    void movePlayerLeft2();
    void movePlayerDown2();
    void movePlayerUp2();

    void movePlayerRightGreen();
    void movePlayerLeftGreen();
    void movePlayerDownGreen();
    void movePlayerUpGreen();

    void movePlayerRightYellow();
    void movePlayerLeftYellow();
    void movePlayerDownYellow();
    void movePlayerUpYellow();

    void movePlayer(int dr, int dc, QString color);
    void uncoverTile();
    void uncoverExactTile(int r, int c);

    void flagTileBlue();
    void flagTileRed();
    void flagExactTile(Player* player);

private:

    QVector<Player> players;
    Player* getPlayer(const QString &color);

    int score = 0;

    static constexpr int correctFlagPoints = 1;
    static constexpr int incorrectFlagPoints = -2;

    void addPoints(int points);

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
    void initializePlayers();
    void setupShortcuts();
    void setContextAndAutoRepeat(QShortcut* shortcut);

    // Podfunkcje wywoływanie przy inicjalizacji planszy
    void spawnMines(int totalNumberOfMines);
    bool assignNumberOfMinesAroundToCells();
    bool areCornersSafe();

    // Funckja służąca do manipulacji statusem gry
    void decrementRemainingMines();
};

#endif // GAMEBOARD_H
