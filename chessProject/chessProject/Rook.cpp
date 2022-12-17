#include "Rook.h"

Bishop::Bishop(char type, int srcCol, int srcRow) : Piece(type, srcCol, srcRow)
{
}

Bishop::~Bishop()
{
}

char Bishop::getType() const
{
	return _type;
}

int Bishop::getSrcCol() const
{
	return _srcCol;
}

int Bishop::getSrcRow() const
{
	return _srcCol;
}

void Bishop::setType(const char type)
{
	_type = type;
}

void Bishop::setSrcCol(const int srcCol)
{
	_srcCol = srcCol;
}

void Bishop::setSrcRow(const int srcRow)
{
	_srcRow = srcRow;
}

int Bishop::isValidMove(int destRow, int destCol) const
{
	if (destRow == _srcRow || destCol == _srcCol)
	{
		return VALID_MOVE;
	}
	return INVALID_MOVE_AND_INVALID_MOVEMENT;
}
