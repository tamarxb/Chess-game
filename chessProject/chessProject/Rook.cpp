#include "Rook.h"
#include <algorithm>

Rook::Rook(char type, int srcCol, int srcRow, char color) : Piece(type, srcCol, srcRow, color)
{
}

Rook::~Rook()
{
}

std::string Rook::isValidMove(int destRow, int destCol) const
{
	if (_srcRow != destRow && _srcCol != destCol)
	{
		return INVALID_MOVE_AND_INVALID_MOVEMENT;
	}
	return VALID_MOVE;
}

bool Rook::isAttacking(int destRow, int destCol) const
{
	return false;
}

void Rook::setSrcCol(int srcCol)
{
	_srcCol = srcCol;
}

void Rook::setSrcRow(int srcRow)
{
	_srcRow = srcRow;
}
