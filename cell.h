#ifndef CELL_H
#define CELL_H

#include <QLabel>
#include <QPixmap>
#include <QString>

class Cell : public QLabel
{
public:
    explicit Cell(int tileSize, QWidget *parent = nullptr);

    //Obecność miny
    void setMine(bool value);
    bool getHasMine() const;

    //Liczba sąsiadujących min
    void setMinesAround(int value);
    int getMinesAround() const;

    //Podświetlenie pola
    void setHighlighted(bool value);
    bool isHighlighted() const;

private:
    bool hasMine = false;
    int minesAround = 0;
    bool highlighted = false;

    void updateApperance();
};

#endif // CELL_H
