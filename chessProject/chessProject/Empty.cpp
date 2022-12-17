#include "Empty.h"

Empty::Empty(char type, int srcCol, int srcRow, char color) : Piece(type, srcCol, srcRow, color)
{
}

Empty::~Empty()
{
}

char Empty::getType() const
{
	return _type;
}

int Empty::getSrcCol() const
{
	return _srcCol;
}

int Empty::getSrcRow() const
{
	return _srcRow;
}

char Empty::getColor() const
{
	return _color;
}

void Empty::setType(const char type)
{
	_type = type;
}

void Empty::setSrcCol(const int srcCol)
{
	_srcCol = srcCol;
}

void Empty::setSrcRow(const int srcRow)
{
	_srcRow = srcRow;
}

void Empty::setColor(const char color)
{
	_color = color;
}

int Empty::isValidMove(int destRow, int destCol) const
{
	// its empty so no need to check
	return -1;
}
