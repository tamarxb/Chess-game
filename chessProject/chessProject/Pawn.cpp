#include "Pawn.h"

//c'tor
Pawn::Pawn(char type, int srcCol, int srcRow, char color) : Piece(type, srcCol, srcRow, color)
{}

//d'tor
Pawn::~Pawn()
{
}

//setters
void Pawn::setSrcCol(int srcCol)
{
	_srcCol = srcCol;
}

void Pawn::setSrcRow(int srcRow)
{
	_srcRow = srcRow;
}

void Pawn::setType(char type)
{
	_type = type;
}

void Pawn::setColor(char color)
{
	_color = color;
}

//getters
int Pawn::getSrcCol()
{
	return _srcCol;
}

int Pawn::getSrcRow()
{
	return _srcRow;
}

char Pawn::getType()
{
	return _type;
}

char Pawn::getColor()
{
	return _color;
}

//methods
std::string Pawn::isValidMove(Piece* board[BOARD_LENGTH][BOARD_LENGTH], int destRow, int destCol)
{
	// pawn trying to move back
	if ((_color == WHITE && _srcRow < destRow) || (_color == BLACK && _srcRow > destRow))
	{
		return INVALID_MOVE_AND_INVALID_MOVEMENT;
	}
	else
	{

		// eating only in diagn
		if (abs(_srcCol - destCol) == 1 && abs(_srcRow-destRow) == 1 && board[destRow][destCol]->getType() != EMPTY2)	// not the same player color)
		{
			if (board[destRow][destCol]->getColor() != board[_srcRow][_srcCol]->getColor())
			{
				return VALID_MOVE;
			}
			return INVALID_MOVE_AND_INVALID_MOVEMENT;
		}

		// only one square move	and can't eat
		if ((_srcRow - destRow == 1 && _srcCol == destCol && board[destRow][destCol]->getType() == EMPTY2
			&& board[_srcRow][_srcCol]->getColor() == WHITE) ||
			destRow - _srcRow == 1 && _srcCol == destCol && board[destRow][destCol]->getType() == EMPTY2
			&& board[_srcRow][_srcCol]->getColor() == BLACK)
		{
			return VALID_MOVE;
		}

		// Because the position of the pawn in each game is fixed and does not change,
		// you can check if it is in its starting position and if so, then it is allowed to take two steps
		if ((board[_srcRow][_srcCol]->getColor() == WHITE && _srcRow == START_ROW_OF_WHITE_PAWN
			&& destRow == START_ROW_OF_WHITE_PAWN - 2) ||
			(board[_srcRow][_srcCol]->getColor() == BLACK && _srcRow == START_ROW_OF_BLACK_PAWN
				&& destRow == START_ROW_OF_BLACK_PAWN + 2))
		{
			if (board[(_srcRow + destRow) / 2][_srcCol]->getType() == EMPTY2)
			{
				return VALID_MOVE;
			}
		}
	}
	return INVALID_MOVE_AND_INVALID_MOVEMENT;
}
