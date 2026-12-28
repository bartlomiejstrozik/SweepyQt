#ifndef CELL_H
#define CELL_H

#include <QLabel>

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

    // Flagowanie pola z potencjalną miną
    void flag(bool flag);
    bool isFlagged() const;

    // Podświetlenie pola
    void highlight(bool value, const QString &color = "blue");
    bool isHighlighted() const;

    // Odkrycie pola
    void uncover();
    bool isUncovered() const;

private:
    QString playerColor = "blue";

    bool hasMine = false;
    bool flagged = false;

    int minesAround = 0;
    bool highlighted = false;
    bool uncovered = false;

    // Aktualizacja grafiki pola w zależności od zdarzeń
    void updateApperance();
};

#endif // CELL_H
