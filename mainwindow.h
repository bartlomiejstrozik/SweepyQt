#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void newGame();

private:
    void setupMenu();
    void startGame();

    int boardWidth = 10;
    int boardHeight = 10;
};

#endif // MAINWINDOW_H