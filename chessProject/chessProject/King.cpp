#include "King.h"

//d'tor

King::King(char type, int srcCol, int srcRow, char color) : Piece(type, srcCol, srcRow, color)
{
}

//d'tor (only primitive fields)
King::~King()
{
}

// methods 

std::string King::isValidMove(int destRow, int destCol) const
{
	
	if ((abs(destRow - _srcRow) <= 1) && (abs(destCol - _srcCol) <= 1))
	{
		return VALID_MOVE;
	}
	return INVALID_MOVE_AND_INVALID_MOVEMENT;

}

// check if the king is attacking the other king

//bool King::isAttacking(Piece& king, Board& board) const
//{
//	return false;
//}
