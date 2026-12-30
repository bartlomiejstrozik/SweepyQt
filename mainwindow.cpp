#include "mainwindow.h"

#include "gameboard.h"
#include <QScrollArea>

#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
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

    // Kontener całego ekranu rozgrywki
    QWidget *gameWidget = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(gameWidget);

    // Wyświetlacz punktów
    // QLabel *scoreLabel = new QLabel(
    //     QString("Punkty: %1").arg(board->getScore()),
    //     gameWidget
    //     );

    // scoreLabel->setAlignment(Qt::AlignCenter);

    // scoreLabel->setStyleSheet(
    //     "font-size: 24px;"
    //     "font-weight: bold;"
    //     );

    // Wyświetlacz punktów
    QLabel *minesLabel = new QLabel(
        QString("Pozostałe miny: %1").arg(board->getRemainingMines()),
        gameWidget
        );

    minesLabel->setAlignment(Qt::AlignCenter);

    minesLabel->setStyleSheet(
        "font-size: 24px;"
        "font-weight: bold;"
        );

    QLabel *blueScoreLabel = new QLabel(
        QString::number(board->getPlayerScore("blue")),
        gameWidget
        );

    QLabel *redScoreLabel = new QLabel(
        QString::number(board->getPlayerScore("red")),
        gameWidget
        );

    blueScoreLabel->setAlignment(Qt::AlignCenter);
    redScoreLabel->setAlignment(Qt::AlignCenter);

    blueScoreLabel->setStyleSheet(
        "font-size: 32px;"
        "font-weight: bold;"
        "color: #396cdb;"
        );

    redScoreLabel->setStyleSheet(
        "font-size: 32px;"
        "font-weight: bold;"
        "color: #db1919;"
        );

    QHBoxLayout *scoreLayout1 = new QHBoxLayout;

    scoreLayout1->addWidget(blueScoreLabel);
    scoreLayout1->addWidget(redScoreLabel);

    QLabel *greenScoreLabel = new QLabel(
        QString::number(board->getPlayerScore("green")),
        gameWidget
        );

    QLabel *yellowScoreLabel = new QLabel(
        QString::number(board->getPlayerScore("yellow")),
        gameWidget
        );

    greenScoreLabel->setAlignment(Qt::AlignCenter);
    yellowScoreLabel->setAlignment(Qt::AlignCenter);

    greenScoreLabel->setStyleSheet(
        "font-size: 32px;"
        "font-weight: bold;"
        "color: #9aa2db;"
        );

    yellowScoreLabel->setStyleSheet(
        "font-size: 32px;"
        "font-weight: bold;"
        "color: #1baa81;"
        );

    QHBoxLayout *scoreLayout2 = new QHBoxLayout;

    scoreLayout2->addWidget(greenScoreLabel);
    scoreLayout2->addWidget(yellowScoreLabel);

    // Przewijany obszar planszy
    QScrollArea *scrollArea = new QScrollArea(gameWidget);

    scrollArea->setWidget(board);
    scrollArea->setAlignment(Qt::AlignCenter);

    QLabel *finishLabel = new QLabel("Gra skończona", gameWidget);

    finishLabel->setAlignment(Qt::AlignCenter);

    finishLabel->setStyleSheet(
        "font-size: 24px;"
        "font-weight: bold;"
        "color: green;"
        );

    finishLabel->setVisible(false);

    // Rozmieszczenie elementów
    // QHBoxLayout *statisticsLayout = new QHBoxLayout;
    // statisticsLayout->addWidget(scoreLabel);
    // statisticsLayout->addWidget(minesLabel);

    // layout->addLayout(statisticsLayout);
    // layout->addWidget(finishLabel);
    // layout->addWidget(scrollArea, 1);

    layout->addLayout(scoreLayout1);
    layout->addLayout(scoreLayout2);
    layout->addWidget(minesLabel);
    layout->addWidget(finishLabel);
    layout->addWidget(scrollArea, 1);

    // Połączenie sygnału zmiany punktacji i liczby pozostałych min z wyświetlaczem
    connect(board, &GameBoard::playerScoreChanged,
            gameWidget, [blueScoreLabel, redScoreLabel, greenScoreLabel, yellowScoreLabel]
            (const QString &color, int newScore)
            {
                if (color == "blue")
                {
                    blueScoreLabel->setText(QString::number(newScore));
                }
                else if (color == "red")
                {
                    redScoreLabel->setText(QString::number(newScore));
                }
                else if (color == "green")
                {
                    greenScoreLabel->setText(QString::number(newScore));
                }
                else if (color == "yellow")
                {
                    yellowScoreLabel->setText(QString::number(newScore));
                }
            });

    // connect(board, &GameBoard::scoreChanged,
    //         scoreLabel, [scoreLabel](int newScore)
    //         {
    //             scoreLabel->setText(
    //                 QString("Punkty: %1").arg(newScore)
    //                 );
    //         });

    connect(board, &GameBoard::remainingMinesChanged,
            minesLabel, [minesLabel](int newMinesAmount)
            {
                minesLabel->setText(
                    QString("Pozostałe miny: %1").arg(newMinesAmount)
                    );
            });

    connect(board, &GameBoard::gameFinished,
            finishLabel, [finishLabel](bool successfully)
            {
                if (successfully)
                {
                    finishLabel->setText("Gra skończona - wygrana!");
                    finishLabel->setStyleSheet(
                        "font-size: 24px;"
                        "font-weight: bold;"
                        "color: green;"
                    );
                }
                else
                {
                    finishLabel->setText("Gra skończona - przegrana!");
                    finishLabel->setStyleSheet(
                        "font-size: 24px;"
                        "font-weight: bold;"
                        "color: red;"
                    );
                }
                finishLabel->setVisible(true);
            });

    setCentralWidget(gameWidget);

    setWindowTitle(
        QString("Saper - %1 x %2")
            .arg(boardWidth)
            .arg(boardHeight)
        );

    setMinimumSize(0, 0);
    setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);

    resize(board->width() + 40,
           board->height() + 160);
}