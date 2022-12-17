#include "Empty.h"

Empty::Empty(char type, int srcCol, int srcRow) : Piece(type, srcCol, srcRow)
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

int Empty::isValidMove(int destRow, int destCol) const
{
	// its empty so no need to check
	return -1;
}
