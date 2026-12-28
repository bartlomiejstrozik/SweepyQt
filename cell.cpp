#include "cell.h"

Cell::Cell(int tileSize, QWidget *parent)
    : QLabel(parent)
{
    setFixedSize(tileSize, tileSize);
    setAlignment(Qt::AlignCenter);
    setScaledContents(true);

    setStyleSheet("border: none;");
    updateApperance();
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

void Cell::flag(bool flag)
{
    this->flagged = flag;
    updateApperance();
}

bool Cell::isFlagged() const
{
    return flagged;
}

void Cell::highlight(bool value, const QString &color)
{
    if(highlighted == value) return;

    this->highlighted = value;
    playerColor = color;

    updateApperance();
}

bool Cell::isHighlighted() const
{
    return highlighted;
}

void Cell::uncover()
{
    if(uncovered) return;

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

    if (uncovered)
    {
        if (hasMine)
        {
            filename += "_mine";
        }
        else
        {
            filename += QString("_%1").arg(minesAround);
        }
    }

    if(flagged)
    {
        if(hasMine)
        {
            filename += "_flag_ok";
        }
        else
        {
            filename += "_flag_bad";
        }
    }

    QString playerFilename = filename;

    if (highlighted)
    {
        if(!uncovered && !flagged)
        {
            playerFilename = ":/images/tile_0";
        }

        playerFilename += "_player_" + playerColor;

        QPixmap playerPixmap(playerFilename + ".png");

        if (!playerPixmap.isNull())
        {
            setStyleSheet("border: none;");
            setPixmap(playerPixmap);
            return;
        }
    }

    filename += ".png";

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