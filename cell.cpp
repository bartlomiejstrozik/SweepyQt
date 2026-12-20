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

    QPixmap pixmap_tmp(":/images/tile.png");
    pixmap = ":/images/tile.png";

    if (!pixmap_tmp.isNull())
    {
        setPixmap(pixmap_tmp);
        setScaledContents(true);
    }
}

void Cell::setMine(bool value)
{
    hasMine = value;
    // updateApperance();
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
    }

    // updateApperance();
}

int Cell::getMinesAround() const
{
    return minesAround;
}

void Cell::highlight(bool value)
{
    this->highlighted = value;
    updateApperance();
}

bool Cell::isHighlighted() const
{
    return highlighted;
}

void Cell::uncover()
{
    this->uncovered = true;
    updateApperance();
}

bool Cell::isUncovered() const
{
    return uncovered;
}

void Cell::updateApperance()
{
    QString filename = ":/images/tile";

    if (!uncovered)
    {
        if (highlighted)
            filename += "_player_blue";
        else
            filename = filename.left(filename.indexOf('p') - 1);

        // Komórka zakryta
        filename += ".png";
    }
    else
    {
        // Komórka odkryta
        setStyleSheet("border: none;");

        if (hasMine)
        {
            filename += "_mine";
        }
        else
        {
            filename += QString("_%1").arg(minesAround);

            if (highlighted)
                filename += "_player_blue";
        }

        filename += ".png";
    }

    QPixmap pixMap(filename);

    if (!pixMap.isNull())
    {
        setPixmap(pixMap);
    }
    else
    {
        qDebug() << "Nie można załadować grafiki:" << filename;
    }
}