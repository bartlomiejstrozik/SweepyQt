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

// Funkcje służące do przemieszczania gracza po planszy
void GameBoard::movePlayerRight()
{
    movePlayer(0, 1);
}

void GameBoard::movePlayerLeft()
{
    movePlayer(0, -1);
}

void GameBoard::movePlayerDown()
{
    movePlayer(1, 0);
}

void GameBoard::movePlayerUp()
{
    movePlayer(-1, 0);
}

void GameBoard::movePlayer(int dr, int dc)
{
    if ((playerRow + dr >= 0) && (playerRow + dr < boardHeight)
        && (playerCol + dc >= 0) && (playerCol + dc < boardWidth))
    {
        cells[playerRow][playerCol]->highlight(false);
        playerRow += dr;
        playerCol += dc;
        cells[playerRow][playerCol]->highlight(true);
    }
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

void GameBoard::flagTile()
{
    flagExactTile(playerRow, playerCol);
}

void GameBoard::flagExactTile(int r, int c)
{
    Cell *cell = getCell(r, c);

    if (cell == nullptr || cell->isUncovered() || cell->isFlagged())
        return;

    cell->flag(true);

    if (cell->getHasMine())
    {
        decrementRemainingMines();
        addPoints(correctFlagPoints);
    }
    else
    {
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
        cells[player.row][player.col]->highlight(
            true, player.color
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

    //Obsługa strzałki w lewo
    QShortcut* leftShortcut = new QShortcut(
        QKeySequence(Qt::Key_Left), this
        );
    setContextAndAutoRepeat(leftShortcut);

    connect(leftShortcut, &QShortcut::activated,
            this, &GameBoard::movePlayerLeft);

    //Obsługa strzałki w dół
    QShortcut* downShortcut = new QShortcut(
        QKeySequence(Qt::Key_Down), this
        );
    setContextAndAutoRepeat(downShortcut);

    connect(downShortcut, &QShortcut::activated,
            this, &GameBoard::movePlayerDown);

    //Obsługa strzałki w górę
    QShortcut* upShortcut = new QShortcut(
        QKeySequence(Qt::Key_Up), this
        );
    setContextAndAutoRepeat(upShortcut);

    connect(upShortcut, &QShortcut::activated,
            this, &GameBoard::movePlayerUp);

    //Obsługa odkrycia pola
    QShortcut* uncoverShortcut = new QShortcut(
        QKeySequence(Qt::Key_O), this
        );
    setContextAndAutoRepeat(uncoverShortcut);

    connect(uncoverShortcut, &QShortcut::activated,
            this, &GameBoard::uncoverTile);

    //Obsługa flagowanie pola
    QShortcut* flagShortcut = new QShortcut(
        QKeySequence(Qt::Key_F), this
        );
    setContextAndAutoRepeat(flagShortcut);

    connect(flagShortcut, &QShortcut::activated,
            this, &GameBoard::flagTile);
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