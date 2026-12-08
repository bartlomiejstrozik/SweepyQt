#include "cell.h"

Cell::Cell(int tileSize, QWidget *parent)
    : QLabel(parent)
{
    setFixedSize(tileSize, tileSize);

    setStyleSheet(
        "background-color: #b5b5b5;"
        "border-top: 2px solid #dddddd;"
        "border-left: 2px solid #dddddd;"
        "border-bottom: 2px solid #777777;"
        "border-right: 2px solid #777777;"
    );

    setAlignment(Qt::AlignCenter);
}

void Cell::setMine(bool value)
{
    hasMine = value;
    setText(hasMine ? "X" : "");

    updateApperance();
}

bool Cell::getHasMine() const
{
    return hasMine;
}

void Cell::setMinesAround(int value)
{
    if (value >= 0 && value <= 8)
    {
        minesAround = value;

        if (hasMine)
            setText("X");
        else if (minesAround > 0)
            setText(QString::number(minesAround));
        else
            setText("");
    }

    updateApperance();
}

int Cell::getMinesAround() const
{
    return minesAround;
}

void Cell::setHighlighted(bool value)
{
    highlighted = value;

    updateApperance();
}

bool Cell::isHighlighted() const
{
    return highlighted;
}

void Cell::updateApperance()
{
    QString filename;

    if (hasMine)
    {
        filename = ":/images/tile_mine.png";
    }
    else
    {
        filename = QString(":/images/tile_%1.png")
        .arg(minesAround);
    }

    QPixmap pixmap(filename);

    if (!pixmap.isNull())
    {
        setPixmap(pixmap);
        setScaledContents(true);
    }
    else
    {
        // Zastępczy tekst, gdy brakuje grafiki
        if (hasMine)
            setText("X");
        else
            setText(QString::number(minesAround));
    }

    if (highlighted)
    {
        setStyleSheet(
            "background-color: #dedede;"
            "border: 2px solid #396cdb;"
            );
    }
    else
    {
        setStyleSheet(
            "background-color: #dedede;"
            "border: none;"
            );
    }
}