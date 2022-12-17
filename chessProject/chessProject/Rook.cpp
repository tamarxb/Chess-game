#include "Rook.h"

Rook::Rook(char type, int srcCol, int srcRow, char color) : Piece(type, srcCol, srcRow, color)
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

char Rook::getColor() const
{
	return _color;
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

void Rook::setColor(const char color)
{
	_color = color;
}

int Rook::isValidMove(int destRow, int destCol) const
{
	if (destRow == _srcRow || destCol == _srcCol)
	{
		return VALID_MOVE;
	}
	return INVALID_MOVE_AND_INVALID_MOVEMENT;
}
