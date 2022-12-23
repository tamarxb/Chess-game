#include "Bishop.h"

Bishop::Bishop(char type, int srcCol, int srcRow, char color) : Piece(type, srcCol, srcRow, color)
{
}

Bishop::~Bishop()
{
}

//setters

void Bishop::setSrcCol(int srcCol)
{
    _srcCol = srcCol;
}

void Bishop::setSrcRow(int srcRow)
{
    _srcRow = srcRow;
}

void Bishop::setType(char type)
{
    _type = type;
}

void Bishop::setColor(char color)
{
    _color = color;
}

int Bishop::getSrcCol()
{
    return _srcCol;
}

int Bishop::getSrcRow()
{
    return _srcRow;
}

char Bishop::getType()
{
    return _type;
}

char Bishop::getColor()
{
    return _color;
}

std::string Bishop::isValidMove(Piece* board[BOARD_LENGTH][BOARD_LENGTH], int destRow, int destCol)
{
    if (abs(_srcRow - destRow) == abs(_srcCol - destCol))
    {
        // checking if there are pieces that blocking the way until the destination
        int row = (_srcRow < destRow) ? 1 : -1;
        int col = (_srcCol < destCol) ? 1 : -1;     // - (-1) equale +
        int i = _srcRow + row;
        int j = _srcCol + col;
        while (i != destRow && j != destCol)
        {
            if (board[i][j]->getType() != EMPTY2)
            {
                return INVALID_MOVE_AND_INVALID_MOVEMENT;
            }
            i += row;
            j += col;
        }
        if (board[destRow][destCol]->getType() == EMPTY2 ||
            board[destRow][destCol]->getColor() != board[_srcRow][_srcCol]->getColor()) // enemy player, can eat him
        {
            return VALID_MOVE;
        }
    }
    return INVALID_MOVE_AND_INVALID_MOVEMENT;

}
