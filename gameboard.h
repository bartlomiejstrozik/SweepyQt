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
    // Konstruktor tworzy planszę o zadanej szerokości i wysokości
    explicit GameBoard(int width, int height, QWidget* parent = nullptr);

    // Informacja o zdobytych punktach podczas gry
    int getScore() const;

    // Gettery dotyczące ogólnych danych o planszy i położeniu gracza
    Cell *getCell(int row, int col) const;
    int getPlayerRow() const;
    int getPlayerCol() const;

    // Gettery pól związanych z liczbą min na planszy
    int getTotalNumberOfMines() const;
    int getRemainingMines() const;

    // Getter zdobytych punktów przez konkretnego gracza
    int getPlayerScore(const QString &color) const;

signals:
    // Sygnały dotyczące zdarzeń mających miejsce podczas rozgrywki
    void scoreChanged(int newScore);
    void playerScoreChanged(const QString &color, int newScore);
    void remainingMinesChanged(int newMinesAmount);
    void gameFinished(bool boardClear, QString color, QList<QString> colors, QStringList ranking);
    void playerEliminated(const QString &color);

private slots:
    // Sloty, które wykonają się w reakcji na zdarzenia klawiszy poruszania się
    void movePlayerRightBlue();
    void movePlayerLeftBlue();
    void movePlayerDownBlue();
    void movePlayerUpBlue();

    void movePlayerRightRed();
    void movePlayerLeftRed();
    void movePlayerDownRed();
    void movePlayerUpRed();

    void movePlayerRightGreen();
    void movePlayerLeftGreen();
    void movePlayerDownGreen();
    void movePlayerUpGreen();

    void movePlayerRightYellow();
    void movePlayerLeftYellow();
    void movePlayerDownYellow();
    void movePlayerUpYellow();

    void movePlayer(int dr, int dc, QString color);

    // Sloty, które wykonują się w reakcji na odkrywanie pól planszy
    void uncoverTileBlue();
    void uncoverTileRed();
    void uncoverTileGreen();
    void uncoverTileYellow();

    void uncoverPlayerTile(Player* player);
    bool uncoverExactTile(int r, int c);

    QString findWinner();
    QList<QString> setRanks();
    QStringList getRanking() const;
    bool areAllPlayersDead() const;

    // Sloty, które wykonują się w reakcji na oznaczanie pól planszy flagą
    void flagTileBlue();
    void flagTileRed();
    void flagTileGreen();
    void flagTileYellow();

    void flagExactTile(Player* player);

private:
    // Lista graczy wraz z możliwością dostania gracza o danym kolorze
    QVector<Player> players;
    Player* getPlayer(const QString &color);

    int score = 0;

    // Stałe wyrażenia dotyczące punktacji za poprawne lub niepoprawne flagi
    static constexpr int correctFlagPoints = 1;
    static constexpr int incorrectFlagPoints = -2;

    // Funkcja służąca do przyznania punktów (bądź odebrania ich ujemną wartością)
    void addPoints(int points);

    // Funkcja służąca do pobrania sąsiadujących komórek w zadanym adresie
    QVector<Cell*> getAdjacentCells(int row, int col);

    // Podstawowe parametry planszy
    int boardWidth;
    int boardHeight;
    const int tileSize = 20;
    QVector<QVector<Cell*>> cells;

    // Dane dotyczące statusu liczby aktywnych min na planszy
    static constexpr double fillingRatio = 0.18;
    int totalNumberOfMines;
    int remainingMines;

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
    void decrementRemainingMines(Player *player);
};

#endif // GAMEBOARD_H
