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
std::string Rook::isValidMove(Piece* board[BOARD_LENGTH][BOARD_LENGTH], int destRow, int destCol) const
{
	if (_srcRow != destRow && _srcCol != destCol)
	{
		return INVALID_MOVE_AND_INVALID_MOVEMENT;
	}

    int start_row = _srcRow;
    int end_row = destRow;
    int start_col = _srcCol;
    int end_col = destCol;
    if (_srcRow == destRow) 
    {
        // Destination is on the same row, so iterate over the columns
        start_col = std::min(_srcCol, destCol) + 1;
        end_col = std::max(_srcCol, destCol);
    }
    else 
    {
        // Destination is on the same column, so iterate over the rows
        start_row = std::min(_srcRow, destRow) + 1;
        end_row = std::max(_srcRow, destRow);
    }
    for (int i = start_row; i < end_row; i++)
    {
        for (int j = start_col; j <= end_col; j++)
        {
            std::cout << "CHECK" << std::endl;
            if (board[i][j]->getType() != EMPTY2)
            {
                return INVALID_MOVE_AND_INVALID_MOVEMENT;
            }
        }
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
