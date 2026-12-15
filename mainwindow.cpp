#include "mainwindow.h"

#include "gameboard.h"
#include <QScrollArea>

#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QDialog>
#include <QDialogButtonBox>
#include <QSpinBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Saper");
    setFixedSize(400, 300);

    setupMenu();
}

void MainWindow::newGame()
{
    QDialog dialog(this);
    dialog.setWindowTitle("Rozmiar planszy");

    QFormLayout *layout = new QFormLayout(&dialog);

    QSpinBox *widthBox = new QSpinBox(&dialog);
    widthBox->setRange(10, 50);
    widthBox->setValue(boardWidth);

    QSpinBox *heightBox = new QSpinBox(&dialog);
    heightBox->setRange(10, 50);
    heightBox->setValue(boardHeight);

    layout->addRow("Szerokość:", widthBox);
    layout->addRow("Wysokość:", heightBox);

    QDialogButtonBox *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel
        );

    layout->addRow(buttons);

    connect(buttons, &QDialogButtonBox::accepted,
            &dialog, &QDialog::accept);

    connect(buttons, &QDialogButtonBox::rejected,
            &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted)
    {
        boardWidth = widthBox->value();
        boardHeight = heightBox->value();

        startGame();
    }
}

void MainWindow::setupMenu()
{
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *layout = new QVBoxLayout(centralWidget);

    QLabel *title = new QLabel("SAPER");
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("font-size: 32px; font-weight: bold;");

    QPushButton *newGameButton = new QPushButton("Nowa gra");

    layout->addStretch();
    layout->addWidget(title);
    layout->addWidget(newGameButton);
    layout->addStretch();

    connect(newGameButton, &QPushButton::clicked,
            this, &MainWindow::newGame);
}

void MainWindow::startGame()
{
    GameBoard *board = new GameBoard(
        boardWidth, boardHeight
        );

    QScrollArea *scrollArea = new QScrollArea(this);
    scrollArea->setWidget(board);
    scrollArea->setAlignment(Qt::AlignCenter);

    setCentralWidget(scrollArea);

    setWindowTitle(
        QString("Saper - %1 x %2")
            .arg(boardWidth)
            .arg(boardHeight)
        );

    setMinimumSize(0, 0);
    setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);

    resize(board->width() + 30,
           board->height() + 30);
}