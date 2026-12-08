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
    playerRow(boardHeight-1),
    playerCol(0)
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

    spawnMines();
    assignNumberOfMinesAroundToCells();

    //Podświetlenie startowej pozycji gracza
    cells[playerRow][playerCol]->setHighlighted(true);

    setFixedSize(
        boardWidth * tileSize + boardWidth -1,
        boardHeight * tileSize + boardHeight -1
    );

    //Obsługa strzałki w prawo
    QShortcut* rightShortcut = new QShortcut(
        QKeySequence(Qt::Key_Right), this
    );

    //Obsługa strzałki w lewo
    QShortcut* leftShortcut = new QShortcut(
        QKeySequence(Qt::Key_Left), this
    );

    //Obsługa strzałki w dół
    QShortcut* downShortcut = new QShortcut(
        QKeySequence(Qt::Key_Down), this
    );

    //Obsługa strzałki w górę
    QShortcut* upShortcut = new QShortcut(
        QKeySequence(Qt::Key_Up), this
    );

    rightShortcut->setContext(Qt::WindowShortcut);
    rightShortcut->setAutoRepeat(false);

    leftShortcut->setContext(Qt::WindowShortcut);
    leftShortcut->setAutoRepeat(false);

    downShortcut->setContext(Qt::WindowShortcut);
    downShortcut->setAutoRepeat(false);

    upShortcut->setContext(Qt::WindowShortcut);
    upShortcut->setAutoRepeat(false);

    connect(rightShortcut, &QShortcut::activated,
            this, &GameBoard::movePlayerRight);

    connect(leftShortcut, &QShortcut::activated,
            this, &GameBoard::movePlayerLeft);

    connect(downShortcut, &QShortcut::activated,
            this, &GameBoard::movePlayerDown);

    connect(upShortcut, &QShortcut::activated,
            this, &GameBoard::movePlayerUp);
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

void GameBoard::movePlayerRight()
{
    if(playerCol < boardWidth -1)
    {
        cells[playerRow][playerCol]->setHighlighted(false);
        playerCol++;
        cells[playerRow][playerCol]->setHighlighted(true);
    }
}

void GameBoard::movePlayerLeft()
{
    if(playerCol > 0)
    {
        cells[playerRow][playerCol]->setHighlighted(false);
        playerCol--;
        cells[playerRow][playerCol]->setHighlighted(true);
    }
}

void GameBoard::movePlayerDown()
{
    if(playerRow < boardHeight -1)
    {
        cells[playerRow][playerCol]->setHighlighted(false);
        playerRow++;
        cells[playerRow][playerCol]->setHighlighted(true);
    }
}

void GameBoard::movePlayerUp()
{
    if(playerRow > 0)
    {
        cells[playerRow][playerCol]->setHighlighted(false);
        playerRow--;
        cells[playerRow][playerCol]->setHighlighted(true);
    }
}

void GameBoard::spawnMines()
{
    int minesNumber = 20;
    QVector<bool> mines(minesNumber, true);
    QVector<bool> notMines(boardWidth * boardHeight - minesNumber, false);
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