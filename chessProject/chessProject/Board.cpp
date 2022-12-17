#include "Board.h"


Board::Board(Piece* board[BOARD_LENGTH][BOARD_LENGTH], int turn)
{
	for (int i = 0; i < BOARD_LENGTH; i++)
	{
		for (int j = 0; j < BOARD_LENGTH; j++)
		{
			_board[i][j] = board[i][j];
		}
	}
	_turn = turn;
}

Board::~Board()
{
	for (int i = 0; i < BOARD_LENGTH; i++)
	{
		for (int j = 0; j < BOARD_LENGTH; j++)
		{
			delete _board[i][j];
		}
	}
}

void Board::printBoard()
{
	for (int i = 0; i < BOARD_LENGTH; i++)
	{
		for (int j = 0; j < BOARD_LENGTH; j++)
		{
			std::cout << _board[i][j]->getType() << " ";
		}
		std::cout << std::endl;
	}
}

void Board::castFromStringToArray(std::string str)
{
	for (int i = 0; i < BOARD_LENGTH; i++)
	{
		for (int j = 0; j < BOARD_LENGTH; j++)
		{
			char c = str[i * BOARD_LENGTH + j];
			if (c == BLACK_KING || c == WHITE_KING)
			{
				// create king object
			}
			else if (c == BLACK_ROOK || c == WHITE_ROOK)
			{

			}
			else          // empty 
			{
				_board[i][j] = (Piece*)new Empty(EMPTY, i, j);
			}
			// str[i * BOARD_LENGTH + j];
		}
	}
}
