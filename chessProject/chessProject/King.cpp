#include "King.h"

King::King(char type, int srcCol, int srcRow, char color) : Piece(type, srcCol, srcRow, color)
{
}

King::~King()
{
}

std::string King::isValidMove(int destRow, int destCol) const
{
	if ((abs(this->_srcRow - this->_srcCol) <= 1) && (abs(destRow - destCol) <= 1))
	{
		return VALID_MOVE;
	}
	return INVALID_MOVE_AND_INVALID_MOVEMENT;

}
