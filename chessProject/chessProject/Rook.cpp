#include "Rook.h"

Rook::Rook(char type, int srcCol, int srcRow) : Piece(type, srcCol, srcRow)
{
}

Rook::~Rook()
{
}

char Rook::getType() const
{
	return _type;
}

int Rook::getSrcCol() const
{
	return _srcCol;
}

int Rook::getSrcRow() const
{
	return _srcCol;
}

void Rook::setType(const char type)
{
	_type = type;
}

void Rook::setSrcCol(const int srcCol)
{
	_srcCol = srcCol;
}

void Rook::setSrcRow(const int srcRow)
{
	_srcRow = srcRow;
}

int Rook::isValidMove(int destRow, int destCol) const
{
	if (destRow == _srcRow || destCol == _srcCol)
	{
		return VALID_MOVE;
	}
	return INVALID_MOVE_AND_INVALID_MOVEMENT;
}
