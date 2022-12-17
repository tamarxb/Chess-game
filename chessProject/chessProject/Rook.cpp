#include "Rook.h"

Rook::Rook(char type, int srcCol, int srcRow, char color) : Piece(type, srcCol, srcRow, color)
{
}

Rook::~Rook()
{
}

std::string Rook::isValidMove(int destRow, int destCol) const
{
	if (destRow == _srcRow || destCol == _srcCol)
	{
		return VALID_MOVE;
	}
	return INVALID_MOVE_AND_INVALID_MOVEMENT;
}
