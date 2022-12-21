#include "King.h"

King::King(char type, int srcCol, int srcRow, char color) : Piece(type, srcCol, srcRow, color)
{
}

King::~King()
{
}

std::string King::isValidMove(int destRow, int destCol) const
{
	
	if ((abs(destRow - _srcRow) <= 1) && (abs(destCol - _srcCol) <= 1))
	{
		return VALID_MOVE;
	}
	return INVALID_MOVE_AND_INVALID_MOVEMENT;

}

bool King::isAttacking(int destRow, int destCol) const
{
	return false;
}
