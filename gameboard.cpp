#include "gameboard.h"

#include <algorithm>
#include <random>

#include <QGridLayout>
#include <QShortcut>
#include <QKeySequence>
#include <QDebug>


GameBoard::GameBoard(int width, int height, QWidget *parent)
    : QWidget(parent),
    boardWidth(width),
    boardHeight(height),
    totalNumberOfMines(static_cast<int>(
        width * height * fillingRatio))
{

    // Przygotuj obiekty komórek planszy, aby były gotowe na ustawienie na nich ewentualnej miny
    // lub podświetlenia dla gracza
    createCells();

    // Przygotuj liczbę min według współczynnika, w odpowiedni sposób zapełnij nimi planszę
    // i potwarzaj do skutku aż plansza będzie poprawnie zainicjalizowana
    initializeBoard();
    initializePlayers();

    // Ustawienie obsługi przycisków gracza
    setupShortcuts();
}

int GameBoard::getScore() const
{
    return score;
}

// Funkcja pobrania gracza o danym kolorze
Player *GameBoard::getPlayer(const QString &color)
{
    for (Player &player : players)
    {
        if (player.getColor() == color)
            return &player;
    }

    return nullptr;
}

void GameBoard::addPoints(int points)
{
    score += points;
    emit scoreChanged(score);
}

Cell *GameBoard::getCell(int row, int col) const
{
    if(row < 0 || row >= boardHeight ||
        col < 0 || col >= boardWidth)
    {
        return nullptr;
    }

    return cells[row][col];
}

int GameBoard::getTotalNumberOfMines() const
{
    return totalNumberOfMines;
}

int GameBoard::getRemainingMines() const
{
    return remainingMines;
}

int GameBoard::getPlayerScore(const QString &color) const
{
    for (const Player &player : players)
    {
        if (player.getColor() == color)
            return player.getScore();
    }

    return 0;
}

// Funkcje służące do przemieszczania niebieskiego gracza po planszy
void GameBoard::movePlayerRightBlue()
{
    movePlayer(0, 1, "blue");
}

void GameBoard::movePlayerLeftBlue()
{
    movePlayer(0, -1, "blue");
}

void GameBoard::movePlayerDownBlue()
{
    movePlayer(1, 0, "blue");
}

void GameBoard::movePlayerUpBlue()
{
    movePlayer(-1, 0, "blue");
}

// Funkcje służące do przemieszczania czerwonego gracza po planszy
void GameBoard::movePlayerRightRed()
{
    movePlayer(0, 1, "red");
}

void GameBoard::movePlayerLeftRed()
{
    movePlayer(0, -1, "red");
}

void GameBoard::movePlayerDownRed()
{
    movePlayer(1, 0, "red");
}

void GameBoard::movePlayerUpRed()
{
    movePlayer(-1, 0, "red");
}

// Funkcje służące do przemieszczania zielonego gracza po planszy
void GameBoard::movePlayerRightGreen()
{
    movePlayer(0, 1, "green");
}

void GameBoard::movePlayerLeftGreen()
{
    movePlayer(0, -1, "green");
}

void GameBoard::movePlayerDownGreen()
{
    movePlayer(1, 0, "green");
}

void GameBoard::movePlayerUpGreen()
{
    movePlayer(-1, 0, "green");
}

// Funkcje służące do przemieszczania żółtego gracza po planszy
void GameBoard::movePlayerRightYellow()
{
    movePlayer(0, 1, "yellow");
}

void GameBoard::movePlayerLeftYellow()
{
    movePlayer(0, -1, "yellow");
}

void GameBoard::movePlayerDownYellow()
{
    movePlayer(1, 0, "yellow");
}

void GameBoard::movePlayerUpYellow()
{
    movePlayer(-1, 0, "yellow");
}

// Przemieszczenie gracza o danym kolorze
void GameBoard::movePlayer(int dr, int dc, QString color)
{
    Player *player = getPlayer(color);

    if (player == nullptr || !player->getIsAlive())
        return;

    int newRow = player->getRow() + dr;
    int newCol = player->getCol() + dc;

    Cell *destination = getCell(newRow, newCol);

    if (destination == nullptr ||
        destination->isHighlighted())
    {
        return;
    }

    cells[player->getRow()][player->getCol()]
        ->highlight(false);

    player->setPosition(newRow, newCol);

    destination->highlight(true, player->getColor());
}

// Funkcje służące do odkrycia pola przez gracza o zadanym kolorze
void GameBoard::uncoverTileBlue()
{
    uncoverPlayerTile(getPlayer("blue"));
}

void GameBoard::uncoverTileRed()
{
    uncoverPlayerTile(getPlayer("red"));
}

void GameBoard::uncoverTileGreen()
{
    uncoverPlayerTile(getPlayer("green"));
}

void GameBoard::uncoverTileYellow()
{
    uncoverPlayerTile(getPlayer("yellow"));
}

// QString GameBoard::findWinner()
// {
//     Player potentialWinner = players[0];
//     for(Player player : players)
//     {
//         if(player.getScore() > potentialWinner.getScore())
//         {
//             potentialWinner = player;
//         }
//     }
//     QString winnerColor = potentialWinner.getColor();
//     return winnerColor;
// }

QStringList GameBoard::getRanking() const
{
    QVector<Player> rankedPlayers = players;

    std::stable_sort(
        rankedPlayers.begin(),
        rankedPlayers.end(),
        [](const Player &a, const Player &b)
        {
            if(a.getScore() > b.getScore()) return true;
            if(a.getScore() < b.getScore()) return false;
            return a.getLastMine() < b.getLastMine();
        }
        );

    QStringList ranking;

    for (const Player &player : rankedPlayers)
    {
        ranking.append(player.getColor());
    }

    return ranking;
}

bool GameBoard::areAllPlayersDead() const
{
    for (const Player &player : players)
    {
        if (player.getIsAlive())
            return false;
    }

    return true;
}

void GameBoard::uncoverPlayerTile(Player *player)
{
    if (player == nullptr || !player->getIsAlive())
        return;

    if(uncoverExactTile(player->getRow(), player->getCol()))
    {
        player->exploded();
        emit playerEliminated(player->getColor());
        if(areAllPlayersDead())
        {
            // QString color = findWinner();
            // QList<QString> colors = setRanks();
            // QStringList ranking = getRanking();
            emit gameFinished(false, getRanking());
        }
    }
}

// Odkrywanie konkretnej komórki
bool GameBoard::uncoverExactTile(int r, int c)
{
    Cell *cell = getCell(r, c);

    if (cell == nullptr ||
        cell->isUncovered() ||
        cell->isFlagged())
    {
        return false;
    }

    cell->uncover();

    if (cell->getHasMine())
    {
        //emit gameFinished(false);
        decrementRemainingMines(nullptr);
        return true;
    }

    if (cell->getMinesAround() > 0)
        return false;

    for (int i = -1; i <= 1; i++)
    {
        for (int j = -1; j <= 1; j++)
        {
            if (i == 0 && j == 0)
                continue;

            Cell *adjacentCell = getCell(r + i, c + j);

            if (adjacentCell != nullptr &&
                !adjacentCell->getHasMine())
            {
                uncoverExactTile(r + i, c + j);
            }
        }
    }
    return false;
}

// Ustawienie flagi przez gracza o danym kolorze
void GameBoard::flagTileBlue()
{
    flagExactTile(getPlayer("blue"));
}

void GameBoard::flagTileRed()
{
    flagExactTile(getPlayer("red"));
}

void GameBoard::flagTileGreen()
{
    flagExactTile(getPlayer("green"));
}

void GameBoard::flagTileYellow()
{
    flagExactTile(getPlayer("yellow"));
}

void GameBoard::flagExactTile(Player *player)
{
    if (player == nullptr || !player->getIsAlive())
        return;

    Cell *cell = getCell(player->getRow(), player->getCol());

    if (cell == nullptr || cell->isUncovered() || cell->isFlagged())
        return;

    cell->flag(true);

    if (cell->getHasMine())
    {
        player->addPoints(1);

        emit playerScoreChanged(
            player->getColor(),
            player->getScore()
            );

        addPoints(correctFlagPoints);
        decrementRemainingMines(player);
    }
    else
    {
        player->addPoints(-2);

        emit playerScoreChanged(
            player->getColor(),
            player->getScore()
            );

        addPoints(incorrectFlagPoints);
    }
}

void GameBoard::checkGameFinished()
{
    if (gameOver)
        return;

    if (remainingMines == 0 || areAllPlayersDead())
    {
        gameOver = true;

        emit gameFinished(
            remainingMines == 0,
            getRanking()
            );
    }
}

// Pobranie sąsiadujących komórek
QVector<Cell*> GameBoard::getAdjacentCells(int row, int col)
{
    QVector<Cell*> adjacentCells;

    for (int i = -1; i <= 1; i++)
    {
        for (int j = -1; j <= 1; j++)
        {
            if (i == 0 && j == 0)
                continue;

            Cell *cell = getCell(row + i, col + j);

            if (cell != nullptr)
                adjacentCells.append(cell);
        }
    }

    return adjacentCells;
}

// Funkcje służące do inicjalizacji planszy
void GameBoard::createCells()
{
    QGridLayout *grid = new QGridLayout(this);

    grid->setSpacing(1);
    grid->setContentsMargins(0,0,0,0);

    cells.resize(boardHeight);

    for(int row = 0; row < boardHeight; row++)
    {
        cells[row].resize(boardWidth);

        for(int col=0; col < boardWidth; col++)
        {
            Cell *tile = new Cell(tileSize, this);
            cells[row][col] = tile;

            grid->addWidget(tile, row, col);
        }
    }

    setFixedSize(
        boardWidth * tileSize + boardWidth -1,
        boardHeight * tileSize + boardHeight -1
        );
}

// Funkcja wykonująca się do skutku - poprawne rozmieszczenie min i rogów
void GameBoard::initializeBoard()
{
    bool correctBoardInitialized = false;

    do
    {
        spawnMines(totalNumberOfMines);
        correctBoardInitialized = assignNumberOfMinesAroundToCells();

    } while(!correctBoardInitialized);

    remainingMines = totalNumberOfMines;
}

// Funkcja tworząca graczy i ustawiająca ich w narożnikach
void GameBoard::initializePlayers()
{
    players = {
        {boardHeight - 1, 0, "blue", 5001},
        {0, 0, "green", 5002},
        {0, boardWidth - 1, "red", 5003},
        {boardHeight - 1, boardWidth - 1, "yellow", 5004}
    };

    for (const Player &player : players)
    {
        cells[player.getRow()][player.getCol()]->highlight(
            true, player.getColor()
            );
    }
}

// Skróty klawiszowe, obsługa klawiatury
void GameBoard::setupShortcuts()
{
    //Obsługa strzałki w prawo
    QShortcut* rightShortcut = new QShortcut(
        QKeySequence(Qt::Key_Right), this
        );
    setContextAndAutoRepeat(rightShortcut);

    connect(rightShortcut, &QShortcut::activated,
            this, &GameBoard::movePlayerRightBlue);


    QShortcut* rightShortcut2 = new QShortcut(
        QKeySequence(Qt::Key_D), this
        );
    setContextAndAutoRepeat(rightShortcut2);

    connect(rightShortcut2, &QShortcut::activated,
            this, &GameBoard::movePlayerRightRed);


    QShortcut* rightShortcutGreen = new QShortcut(
        QKeySequence(Qt::Key_L), this
        );
    setContextAndAutoRepeat(rightShortcutGreen);

    connect(rightShortcutGreen, &QShortcut::activated,
            this, &GameBoard::movePlayerRightGreen);


    QShortcut* rightShortcutYellow = new QShortcut(
        QKeySequence(Qt::Key_6), this
        );
    setContextAndAutoRepeat(rightShortcutYellow);

    connect(rightShortcutYellow, &QShortcut::activated,
            this, &GameBoard::movePlayerRightYellow);


    //Obsługa strzałki w lewo
    QShortcut* leftShortcut = new QShortcut(
        QKeySequence(Qt::Key_Left), this
        );
    setContextAndAutoRepeat(leftShortcut);

    connect(leftShortcut, &QShortcut::activated,
            this, &GameBoard::movePlayerLeftBlue);


    QShortcut* leftShortcut2 = new QShortcut(
        QKeySequence(Qt::Key_A), this
        );
    setContextAndAutoRepeat(leftShortcut2);

    connect(leftShortcut2, &QShortcut::activated,
            this, &GameBoard::movePlayerLeftRed);


    QShortcut* leftShortcutGreen = new QShortcut(
        QKeySequence(Qt::Key_J), this
        );
    setContextAndAutoRepeat(leftShortcutGreen);

    connect(leftShortcutGreen, &QShortcut::activated,
            this, &GameBoard::movePlayerLeftGreen);


    QShortcut* leftShortcutYellow = new QShortcut(
        QKeySequence(Qt::Key_4), this
        );
    setContextAndAutoRepeat(leftShortcutYellow);

    connect(leftShortcutYellow, &QShortcut::activated,
            this, &GameBoard::movePlayerLeftYellow);


    //Obsługa strzałki w dół
    QShortcut* downShortcut = new QShortcut(
        QKeySequence(Qt::Key_Down), this
        );
    setContextAndAutoRepeat(downShortcut);

    connect(downShortcut, &QShortcut::activated,
            this, &GameBoard::movePlayerDownBlue);


    QShortcut* downShortcut2 = new QShortcut(
        QKeySequence(Qt::Key_S), this
        );
    setContextAndAutoRepeat(downShortcut2);

    connect(downShortcut2, &QShortcut::activated,
            this, &GameBoard::movePlayerDownRed);


    QShortcut* downShortcutGreen = new QShortcut(
        QKeySequence(Qt::Key_K), this
        );
    setContextAndAutoRepeat(downShortcutGreen);

    connect(downShortcutGreen, &QShortcut::activated,
            this, &GameBoard::movePlayerDownGreen);


    QShortcut* downShortcutYellow = new QShortcut(
        QKeySequence(Qt::Key_5), this
        );
    setContextAndAutoRepeat(downShortcutYellow);

    connect(downShortcutYellow, &QShortcut::activated,
            this, &GameBoard::movePlayerDownYellow);


    //Obsługa strzałki w górę
    QShortcut* upShortcut = new QShortcut(
        QKeySequence(Qt::Key_Up), this
        );
    setContextAndAutoRepeat(upShortcut);

    connect(upShortcut, &QShortcut::activated,
            this, &GameBoard::movePlayerUpBlue);


    QShortcut* upShortcut2 = new QShortcut(
        QKeySequence(Qt::Key_W), this
        );
    setContextAndAutoRepeat(upShortcut2);

    connect(upShortcut2, &QShortcut::activated,
            this, &GameBoard::movePlayerUpRed);


    QShortcut* upShortcutGreen = new QShortcut(
        QKeySequence(Qt::Key_I), this
        );
    setContextAndAutoRepeat(upShortcutGreen);

    connect(upShortcutGreen, &QShortcut::activated,
            this, &GameBoard::movePlayerUpGreen);


    QShortcut* upShortcutYellow = new QShortcut(
        QKeySequence(Qt::Key_8), this
        );
    setContextAndAutoRepeat(upShortcutYellow);

    connect(upShortcutYellow, &QShortcut::activated,
            this, &GameBoard::movePlayerUpYellow);



    //Obsługa odkrycia pola
    QShortcut* uncoverShortcut = new QShortcut(
        QKeySequence(Qt::Key_O), this
        );
    setContextAndAutoRepeat(uncoverShortcut);

    connect(uncoverShortcut, &QShortcut::activated,
            this, &GameBoard::uncoverTileBlue);


    QShortcut* uncoverShortcut2 = new QShortcut(
        QKeySequence(Qt::Key_Q), this
        );
    setContextAndAutoRepeat(uncoverShortcut2);

    connect(uncoverShortcut2, &QShortcut::activated,
            this, &GameBoard::uncoverTileRed);


    QShortcut* uncoverShortcutGreen = new QShortcut(
        QKeySequence(Qt::Key_G), this
        );
    setContextAndAutoRepeat(uncoverShortcutGreen);

    connect(uncoverShortcutGreen, &QShortcut::activated,
            this, &GameBoard::uncoverTileGreen);


    QShortcut* uncoverShortcutYellow = new QShortcut(
        QKeySequence(Qt::Key_1), this
        );
    setContextAndAutoRepeat(uncoverShortcutYellow);

    connect(uncoverShortcutYellow, &QShortcut::activated,
            this, &GameBoard::uncoverTileYellow);



    //Obsługa flagowanie pola
    QShortcut* flagShortcut = new QShortcut(
        QKeySequence(Qt::Key_F), this
        );
    setContextAndAutoRepeat(flagShortcut);

    connect(flagShortcut, &QShortcut::activated,
            this, &GameBoard::flagTileBlue);


    QShortcut* flagShortcut2 = new QShortcut(
        QKeySequence(Qt::Key_E), this
        );
    setContextAndAutoRepeat(flagShortcut2);

    connect(flagShortcut2, &QShortcut::activated,
            this, &GameBoard::flagTileRed);


    QShortcut* flagShortcutGreen = new QShortcut(
        QKeySequence(Qt::Key_H), this
        );
    setContextAndAutoRepeat(flagShortcutGreen);

    connect(flagShortcutGreen, &QShortcut::activated,
            this, &GameBoard::flagTileGreen);


    QShortcut* flagShortcutYellow = new QShortcut(
        QKeySequence(Qt::Key_2), this
        );
    setContextAndAutoRepeat(flagShortcutYellow);

    connect(flagShortcutYellow, &QShortcut::activated,
            this, &GameBoard::flagTileYellow);
}

void GameBoard::setContextAndAutoRepeat(QShortcut* shortcut)
{
    shortcut->setContext(Qt::WindowShortcut);
    shortcut->setAutoRepeat(false);
}

void GameBoard::spawnMines(int totalNumberOfMines)
{
    // Przygotuj dwa wektory: pól z minami i pól bez min. Przygotuj konkatenację tych dwóch
    QVector<bool> mines(totalNumberOfMines, true);
    QVector<bool> notMines(boardWidth * boardHeight - totalNumberOfMines, false);
    QVector<bool> allCells = mines + notMines;

    // Generator liczb pseudolosowych
    std::random_device rd;
    std::mt19937 generator(rd());

    // Przetasowanie listy dostępnych pól
    std::shuffle(allCells.begin(),
                 allCells.end(),
                 generator);

    for(int i=0; i<boardWidth * boardHeight; i++)
    {
        cells[i / boardWidth][i % boardWidth]->setMine(allCells[i]);
    }
}

bool GameBoard::assignNumberOfMinesAroundToCells()
{
    // Wyzerowanie liczników sąsiadujących min
    for (int row = 0; row < boardHeight; row++)
    {
        for (int col = 0; col < boardWidth; col++)
        {
            cells[row][col]->setMinesAround(0);
        }
    }

    if(!areCornersSafe()) return false;

    // Przejście przez wszystkie komórki planszy
    for (int row = 0; row < boardHeight; row++)
    {
        for (int col = 0; col < boardWidth; col++)
        {
            if (cells[row][col]->getHasMine())
            {
                // Przejście przez sąsiadujące komórki
                for (int dr = -1; dr <= 1; dr++)
                {
                    for (int dc = -1; dc <= 1; dc++)
                    {
                        // Pominięcie aktualnej komórki
                        if (dr == 0 && dc == 0)
                            continue;

                        Cell *adjacentCell = getCell(
                            row + dr, col + dc
                            );

                        // Pominięcie pól poza planszą
                        if (adjacentCell == nullptr)
                            continue;

                        adjacentCell->setMinesAround(
                            adjacentCell->getMinesAround() + 1
                            );

                        if (adjacentCell->getMinesAround() == 8 &&
                            adjacentCell->getHasMine())
                        {
                            return false;
                        }
                    }
                }
            }
        }
    }

    return true;
}

// Funkcja sprawdzająca wolne narożniki
bool GameBoard::areCornersSafe()
{
    for(int i = 0; i < 2; i++)
    {
        for(int j = 0; j < 2; j++)
        {
            if(cells[i*(boardHeight-1)][j*(boardWidth-1)]->getHasMine()) return false;
        }
    }

    return true;
}

// Zmniejszenie liczby min pozostałych na planszy
void GameBoard::decrementRemainingMines(Player *player)
{
    if (remainingMines <= 0)
        return;

    remainingMines--;

    if(player != nullptr)
    {
        player->setLastMine(remainingMines);
    }

    emit remainingMinesChanged(remainingMines);

    if (remainingMines == 0)
    {
        //QString color = findWinner();
        //QList<QString> colors = setRanks();
        //QStringList ranking = getRanking();
        emit gameFinished(true, getRanking());
    }
}