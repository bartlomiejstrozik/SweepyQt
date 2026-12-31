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
    blueScoreLabel->setFixedWidth(50);
    redScoreLabel->setAlignment(Qt::AlignCenter);
    redScoreLabel->setFixedWidth(50);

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

    QLabel *iconLabelBlue = new QLabel(gameWidget);
    iconLabelBlue->setFixedSize(32, 32);
    iconLabelBlue->setScaledContents(true);

    QString filenameBlue = QString(
                           ":/images/tile_player_blue.png"
                           );

    iconLabelBlue->setPixmap(QPixmap(filenameBlue));

    QLabel *iconLabelRed = new QLabel(gameWidget);
    iconLabelRed->setFixedSize(32, 32);
    iconLabelRed->setScaledContents(true);

    QString filenameRed = QString(
        ":/images/tile_player_red.png"
        );

    iconLabelRed->setPixmap(QPixmap(filenameRed));

    //playerIcons.insert(color, iconLabel);

    QHBoxLayout *scoreLayout1 = new QHBoxLayout;
    scoreLayout1->setSpacing(8);
    scoreLayout1->addStretch();
    scoreLayout1->addWidget(blueScoreLabel);
    scoreLayout1->addStretch();
    scoreLayout1->addWidget(iconLabelBlue);
    scoreLayout1->addStretch();
    scoreLayout1->addWidget(iconLabelRed);
    scoreLayout1->addStretch();
    scoreLayout1->addWidget(redScoreLabel);
    scoreLayout1->addStretch();

    QLabel *greenScoreLabel = new QLabel(
        QString::number(board->getPlayerScore("green")),
        gameWidget
        );

    QLabel *yellowScoreLabel = new QLabel(
        QString::number(board->getPlayerScore("yellow")),
        gameWidget
        );

    greenScoreLabel->setAlignment(Qt::AlignCenter);
    greenScoreLabel->setFixedWidth(50);
    yellowScoreLabel->setAlignment(Qt::AlignCenter);
    yellowScoreLabel->setFixedWidth(50);

    greenScoreLabel->setStyleSheet(
        "font-size: 32px;"
        "font-weight: bold;"
        "color: #35db23;"
        );

    yellowScoreLabel->setStyleSheet(
        "font-size: 32px;"
        "font-weight: bold;"
        "color: #ffba00;"
        );

    QLabel *iconLabelGreen = new QLabel(gameWidget);
    iconLabelGreen->setFixedSize(32, 32);
    iconLabelGreen->setScaledContents(true);

    QString filenameGreen = QString(
        ":/images/tile_player_green.png"
        );

    iconLabelGreen->setPixmap(QPixmap(filenameGreen));

    QLabel *iconLabelYellow = new QLabel(gameWidget);
    iconLabelYellow->setFixedSize(32, 32);
    iconLabelYellow->setScaledContents(true);

    QString filenameYellow = QString(
        ":/images/tile_player_yellow.png"
        );

    iconLabelYellow->setPixmap(QPixmap(filenameYellow));

    QHBoxLayout *scoreLayout2 = new QHBoxLayout;
    scoreLayout2->setSpacing(8);
    scoreLayout2->addStretch();
    scoreLayout2->addWidget(greenScoreLabel);
    scoreLayout2->addStretch();
    scoreLayout2->addWidget(iconLabelGreen);
    scoreLayout2->addStretch();
    scoreLayout2->addWidget(iconLabelYellow);
    scoreLayout2->addStretch();
    scoreLayout2->addWidget(yellowScoreLabel);
    scoreLayout2->addStretch();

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

    QLabel *placesLabel = new QLabel[4];
    placesLabel[0].setAlignment(Qt::AlignLeft);
    placesLabel[0].setStyleSheet(
        "font-size: 24px;"
        "font-weight: bold;"
        "color: gold;"
        );
    placesLabel[0].setVisible(false);
    placesLabel[1].setAlignment(Qt::AlignLeft);
    placesLabel[1].setStyleSheet(
        "font-size: 24px;"
        "font-weight: bold;"
        "color: silver;"
        );
    placesLabel[1].setVisible(false);
    placesLabel[2].setAlignment(Qt::AlignLeft);
    placesLabel[2].setStyleSheet(
        "font-size: 24px;"
        "font-weight: bold;"
        "color: brown;"
        );
    placesLabel[2].setVisible(false);
    placesLabel[3].setAlignment(Qt::AlignLeft);
    placesLabel[3].setStyleSheet(
        "font-size: 24px;"
        "font-weight: bold;"
        "color: black;"
        );
    placesLabel[3].setVisible(false);

    QLabel *finishIcon = new QLabel(gameWidget);

    finishIcon->setAlignment(Qt::AlignCenter);
    finishIcon->setStyleSheet("font-size: 48px;");
    finishIcon->setVisible(false);

    layout->addLayout(scoreLayout1);
    layout->addLayout(scoreLayout2);
    layout->addWidget(minesLabel);
    layout->addWidget(finishLabel);
    layout->addWidget(finishIcon);
    layout->addWidget(&placesLabel[0]);
    layout->addWidget(&placesLabel[1]);
    layout->addWidget(&placesLabel[2]);
    layout->addWidget(&placesLabel[3]);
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

    connect(board, &GameBoard::playerEliminated,
            gameWidget, [iconLabelBlue, iconLabelRed, iconLabelGreen, iconLabelYellow](const QString &color)
            {
                QLabel *iconLabel = nullptr;

                if(color == "blue")
                {
                    iconLabel = iconLabelBlue;
                }
                else if(color == "red")
                {
                    iconLabel = iconLabelRed;
                }
                else if(color == "green")
                {
                    iconLabel = iconLabelGreen;
                }
                else if(color == "yellow")
                {
                    iconLabel = iconLabelYellow;
                }

                if (iconLabel == nullptr)
                    return;

                QString filename = QString(
                                       ":/images/tile_player_%1_dead2.png"
                                       ).arg(color);

                QPixmap pixmap(filename);

                if (!pixmap.isNull())
                {
                    iconLabel->setPixmap(pixmap);
                }
                else
                {
                    qDebug() << "Nie można załadować grafiki:"
                             << filename;
                }
            });

    connect(board, &GameBoard::remainingMinesChanged,
            minesLabel, [minesLabel](int newMinesAmount)
            {
                minesLabel->setText(
                    QString("Pozostałe miny: %1").arg(newMinesAmount)
                    );
            });

    connect(board, &GameBoard::gameFinished,
            finishLabel, [finishLabel, finishIcon, scrollArea, board, placesLabel](bool boardClear, QString color, QList<QString> colors, QStringList ranking)
            {
                if (boardClear)
                {
                    finishIcon->setText(QStringLiteral("🏆"));
                    finishLabel->setText("Wszystkie miny znalezione!");
                    finishLabel->setStyleSheet(
                        "font-size: 24px;"
                        "font-weight: bold;"
                        "color: green;"
                    );
                }
                else
                {
                    finishIcon->setText(QStringLiteral("💀"));
                    finishLabel->setText("Wszyscy gracze wyeliminowani!");
                    finishLabel->setStyleSheet(
                        "font-size: 24px;"
                        "font-weight: bold;"
                        "color: red;"
                    );
                }
                finishIcon->setVisible(true);
                finishLabel->setVisible(true);
                board->setVisible(false);
                scrollArea->setVisible(false);

                for(int i=0; i<4; i++)
                {
                    if (QString(ranking.at(i)) == "blue")
                    {
                        QString placeTextBlue = QString("%1. miejsce: Niebieski").arg(i+1);
                        placesLabel[i].setText(placeTextBlue);
                    }
                    else if (QString(ranking.at(i)) == "red")
                    {
                        QString placeTextBlue = QString("%1. miejsce: Czerowny").arg(i+1);
                        placesLabel[i].setText(placeTextBlue);
                    }
                    else if (QString(ranking.at(i)) == "green")
                    {
                        QString placeTextBlue = QString("%1. miejsce: Zielony").arg(i+1);
                        placesLabel[i].setText(placeTextBlue);
                    }
                    else if (QString(ranking.at(i)) == "yellow")
                    {
                        QString placeTextBlue = QString("%1. miejsce: Żółty").arg(i+1);
                        placesLabel[i].setText(placeTextBlue);
                    }
                    placesLabel[i].setVisible(true);
                }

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
           board->height() + 200);
}