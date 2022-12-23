#include "Queen.h"
#include "Bishop.h"
#include "Rook.h"

Queen::Queen(char type, int srcCol, int srcRow, char color) : Piece(type, srcCol, srcRow, color)
{
}

Queen::~Queen()
{
}

std::string Queen::isValidMove(Piece* board[BOARD_LENGTH][BOARD_LENGTH], int destRow, int destCol)
{
	if (abs(_srcRow - destRow) == abs(_srcCol - destCol))		// diagonal movement
	{
		Bishop b(_type, _srcCol, _srcRow, _color);
		return(b.isValidMove(board, destRow, destCol));
	}
	// if its not diagonal so lets check the rook
	Rook r(_type, _srcCol, _srcRow, _color);
	return(r.isValidMove(board, destRow, destCol));
}

void Queen::setSrcCol(int srcCol)
{
	_srcCol = srcCol;
}

void Queen::setSrcRow(int srcRow)
{
	_srcRow = srcRow;
}
