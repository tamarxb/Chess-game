#include "King.h"

King::King(char type, int srcCol, int srcRow, char color) : Piece(type, srcCol, srcRow, color)
{
}

King::~King()
{
}

char King::getType() const
{
	return _type;
}

int King::getSrcCol() const
{
	return _srcCol;
}

int King::getSrcRow() const
{
	return _srcRow;
}

char King::getColor() const
{
	return _color;
}

void King::setType(const char type)
{
	_type = type;
}

void King::setSrcCol(const int srcCol)
{
	_srcCol = srcCol;
}

void King::setSrcRow(const int srcRow)
{
	_srcRow = srcRow;
}

void King::setColor(const char color)
{
	_color = color;
}

int King::isValidMove(int destRow, int destCol) const
{
	if ((abs(this->_srcRow - this->_srcCol) <= 1) && (abs(destRow - destCol) <= 1))
	{
		return VALID_MOVE;
	}
	return INVALID_MOVE_AND_INVALID_MOVEMENT;

}
