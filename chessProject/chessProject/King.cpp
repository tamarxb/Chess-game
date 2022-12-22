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

std::string King::isValidMove(Piece* board[BOARD_LENGTH][BOARD_LENGTH], int destRow, int destCol) const
{
	
	if ((abs(destRow - _srcRow) <= 1) && (abs(destCol - _srcCol) <= 1))
	{
		return VALID_MOVE;
	}
	int start_row = std::min(_srcRow, destRow);
	int end_row = std::max(_srcRow, destRow);
	int start_col = std::min(_srcCol, destCol);
	int end_col = std::max(_srcCol, destCol);
	for (int i = start_row; i <= end_row; i++) 
	{
		for (int j = start_col; j <= end_col; j++) 
		{
			if (board[i][j] != 0) {
				return INVALID_MOVE_AND_INVALID_MOVEMENT;
			}
		}
	}

	return INVALID_MOVE_AND_INVALID_MOVEMENT;

}

// check if the king is attacking the other king

//bool King::isAttacking(Piece& king, Board& board) const
//{
//	return false;
//}
