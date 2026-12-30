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
        width * height * fillingRatio)),
    playerRow(boardHeight-1),
    playerCol(0)
{

    // Przygotuj obiekty komórek planszy, aby były gotowe na ustawienie na nich ewentualnej miny
    // lub podświetlenia dla gracza
    createCells();

    // Przygotuj liczbę min według współczynnika, w odpowiedni sposób zapełnij nimi planszę
    // i potwarzaj do skutku aż plansza będzie poprawnie zainicjalizowana
    initializeBoard();
    initializePlayers();

    // Podświetlenie startowej pozycji gracza
    cells[playerRow][playerCol]->highlight(true);

    // Ustawienie obsługi przycisków gracza
    setupShortcuts();
}

int GameBoard::getScore() const
{
    return score;
}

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

int GameBoard::getPlayerRow() const
{
    return playerRow;
}

int GameBoard::getPlayerCol() const
{
    return playerCol;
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

// Funkcje służące do przemieszczania gracza po planszy
void GameBoard::movePlayerRight()
{
    movePlayer(0, 1, "blue");
}

void GameBoard::movePlayerLeft()
{
    movePlayer(0, -1, "blue");
}

void GameBoard::movePlayerDown()
{
    movePlayer(1, 0, "blue");
}

void GameBoard::movePlayerUp()
{
    movePlayer(-1, 0, "blue");
}

// Funkcje służące do przemieszczania gracza po planszy
void GameBoard::movePlayerRight2()
{
    movePlayer(0, 1, "red");
}

void GameBoard::movePlayerLeft2()
{
    movePlayer(0, -1, "red");
}

void GameBoard::movePlayerDown2()
{
    movePlayer(1, 0, "red");
}

void GameBoard::movePlayerUp2()
{
    movePlayer(-1, 0, "red");
}

// Funkcje służące do przemieszczania gracza po planszy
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

// Funkcje służące do przemieszczania gracza po planszy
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

void GameBoard::movePlayer(int dr, int dc, QString color)
{
    Player *player = getPlayer(color);

    if (player == nullptr)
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

void GameBoard::uncoverTile()
{
    uncoverExactTile(playerRow, playerCol);
}

void GameBoard::uncoverExactTile(int r, int c)
{
    cells[r][c]->uncover();
    if(cells[r][c]->getHasMine())
    {
        emit gameFinished(false);
        return;
    }
    if(cells[r][c]->getMinesAround() > 0)
    {
        return;
    }

    for(int i = -1; i <= 1; i++)
    {
        for(int j = -1; j <= 1; j++)
        {
            if(i == 0 && j == 0) continue;

            if ((r + i >= 0) && (r + i < boardHeight)
                && (c + j >= 0) && (c + j < boardWidth))
            {
                if(!cells[r + i][c + j]->isFlagged() && !cells[r + i][c + j]->isUncovered() && !cells[r + i][c + j]->getHasMine())
                    uncoverExactTile(r+i, c+j);
            }
        }
    }
}

void GameBoard::flagTileBlue()
{
    Player* player = getPlayer("blue");
    flagExactTile(player);
}

void GameBoard::flagTileRed()
{
    Player* player = getPlayer("red");
    flagExactTile(player);
}

void GameBoard::flagExactTile(Player *player)
{
    if (player == nullptr)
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
        decrementRemainingMines();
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

QVector<Cell*>* GameBoard::getAdjacentCells(int row, int col)
{
    QVector<Cell*>* adjacentCells = new QVector<Cell*>();

    for(int i = -1; i<=1; i++)
    {
        for(int j = -1; j<=1; j++)
        {
            if ((row + i >= 0) && (row + i < boardHeight)
                && (col + j >= 0) && (col + j < boardWidth))
            {
                adjacentCells->append(cells[row + i][col + j]);
            }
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

void GameBoard::initializePlayers()
{
    players = {
        {boardHeight - 1, 0, "blue"},
        {0, 0, "green"},
        {0, boardWidth - 1, "red"},
        {boardHeight - 1, boardWidth - 1, "yellow"}
    };

    for (const Player &player : players)
    {
        cells[player.getRow()][player.getCol()]->highlight(
            true, player.getColor()
            );
    }
}

void GameBoard::setupShortcuts()
{
    //Obsługa strzałki w prawo
    QShortcut* rightShortcut = new QShortcut(
        QKeySequence(Qt::Key_Right), this
        );
    setContextAndAutoRepeat(rightShortcut);

    connect(rightShortcut, &QShortcut::activated,
            this, &GameBoard::movePlayerRight);

    QShortcut* rightShortcut2 = new QShortcut(
        QKeySequence(Qt::Key_D), this
        );
    setContextAndAutoRepeat(rightShortcut2);

    connect(rightShortcut2, &QShortcut::activated,
            this, &GameBoard::movePlayerRight2);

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
            this, &GameBoard::movePlayerLeft);

    QShortcut* leftShortcut2 = new QShortcut(
        QKeySequence(Qt::Key_A), this
        );
    setContextAndAutoRepeat(leftShortcut2);

    connect(leftShortcut2, &QShortcut::activated,
            this, &GameBoard::movePlayerLeft2);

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
            this, &GameBoard::movePlayerDown);

    QShortcut* downShortcut2 = new QShortcut(
        QKeySequence(Qt::Key_S), this
        );
    setContextAndAutoRepeat(downShortcut2);

    connect(downShortcut2, &QShortcut::activated,
            this, &GameBoard::movePlayerDown2);

    QShortcut* downShortcutGreen = new QShortcut(
        QKeySequence(Qt::Key_K), this
        );
    setContextAndAutoRepeat(downShortcutGreen);

    connect(downShortcutGreen, &QShortcut::activated,
            this, &GameBoard::movePlayerDownGreen);

    QShortcut* downShortcutYellow = new QShortcut(
        QKeySequence(Qt::Key_2), this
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
            this, &GameBoard::movePlayerUp);

    QShortcut* upShortcut2 = new QShortcut(
        QKeySequence(Qt::Key_W), this
        );
    setContextAndAutoRepeat(upShortcut2);

    connect(upShortcut2, &QShortcut::activated,
            this, &GameBoard::movePlayerUp2);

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
            this, &GameBoard::uncoverTile);

    QShortcut* uncoverShortcut2 = new QShortcut(
        QKeySequence(Qt::Key_Q), this
        );
    setContextAndAutoRepeat(uncoverShortcut2);

    connect(uncoverShortcut2, &QShortcut::activated,
            this, &GameBoard::uncoverTile);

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

void GameBoard::decrementRemainingMines()
{
    if (remainingMines <= 0)
        return;

    remainingMines--;

    emit remainingMinesChanged(remainingMines);

    if (remainingMines == 0)
    {
        emit gameFinished(true);
    }
}