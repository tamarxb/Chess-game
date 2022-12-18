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
	if (destRow != _srcRow && destCol != _srcCol)
	{
		return INVALID_MOVE_AND_INVALID_MOVEMENT;
	}

	// checking if there are pieces the blocking the Rook
	//;
	//for (int col = std::min(_srcCol, destCol) + 1; col < std::max(_srcCol, destCol); col++)
	//{
	//	if()
	//}
	return VALID_MOVE;
}
