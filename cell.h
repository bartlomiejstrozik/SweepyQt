#ifndef CELL_H
#define CELL_H

#include <QLabel>
#include <QPixmap>
#include <QRegularExpression>
#include <QString>

class Cell : public QLabel
{
public:
    explicit Cell(int tileSize, QWidget *parent = nullptr);

    // Obecność miny
    void setMine(bool value);
    bool getHasMine() const;

    // Liczba sąsiadujących min
    void setMinesAround(int value);
    int getMinesAround() const;

    // Podświetlenie pola
    void highlight(bool value);
    bool isHighlighted() const;

    // Odkrycie pola
    void uncover();
    bool isUncovered() const;

    // void uncover();

private:
    bool hasMine = false;
    int minesAround = 0;
    bool highlighted = false;
    bool uncovered = false;

    // Aktualizacja grafiki pola w zależności od zdarzeń
    void updateApperance();

    QString pixmap = "tile.png";
};

#endif // CELL_H
