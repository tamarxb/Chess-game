#include "Rook.h"
#include <algorithm>
#include <iostream>
//c'tor

Rook::Rook(char type, int srcCol, int srcRow, char color) : Piece(type, srcCol, srcRow, color)
{
}

//d'tor

Rook::~Rook()
{
}

// methods

// checking if the movement of the rook is valid according chess rules
std::string Rook::isValidMove(int destRow, int destCol) const
{
	if (_srcRow != destRow && _srcCol != destCol)
	{
		return INVALID_MOVE_AND_INVALID_MOVEMENT;
	}
	return VALID_MOVE;
}

// checking if the rook is attacking the king
//bool Rook::isAttacking(Piece& king, Board& board) const
//{
//	if (king.getSrcRow() == this->_srcRow)		// king and rook on the same row
//	{
//		// checking if there is pieces that blocking between the rook and the king
//		// if there is so he is not attacking
//		int srcCol = this->_srcCol;
//		int min = std::min(king.getSrcCol(), srcCol);
//		int max = std::max(king.getSrcCol(), srcCol);
//		for (int i = min; i < max; i++)
//		{
//			
//		}
//	}
//	return false;
//}

void Rook::setSrcCol(int srcCol)
{
	_srcCol = srcCol;
}

void Rook::setSrcRow(int srcRow)
{
	_srcRow = srcRow;
}
