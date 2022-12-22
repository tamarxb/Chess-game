#include "Empty.h"

Empty::Empty(char type, int srcCol, int srcRow, char color) : Piece(type, srcCol, srcRow, color)
{
}

Empty::~Empty()
{
}

std::string Empty::isValidMove(Piece* board[BOARD_LENGTH][BOARD_LENGTH], int destRow, int destCol)
{
	// its empty so no need to check
	return VALID_MOVE;
}



//bool Empty::isAttacking(Piece& king, Board& board) const
//{
//	return false;		// empty cant attack king
//}
