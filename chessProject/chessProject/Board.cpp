#include "Board.h"


Board::Board(Piece* board[BOARD_LENGTH][BOARD_LENGTH], int turn, King* blackKing, King* whiteKing)
{
	for (int i = 0; i < BOARD_LENGTH; i++)
	{
		for (int j = 0; j < BOARD_LENGTH; j++)
		{
			_board[i][j] = board[i][j];
		}
	}
	_blackKing = blackKing;
	_whiteKing = whiteKing;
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
			if (c == BLACK_KING)
			{
				_board[i][j] = (Piece*)new King(BLACK_KING, i, j);
			}
			else if (c == WHITE_KING)
			{
				_board[i][j] = (Piece*)new King(WHITE_KING, i, j);
			}
			else if (c == BLACK_ROOK)
			{
				_board[i][j] = (Piece*)new Rook(BLACK_ROOK, i, j);
			}
			else if (c == WHITE_ROOK)
			{
				_board[i][j] = (Piece*)new Rook(WHITE_ROOK, i, j);
			}
			else          // empty 
			{
				_board[i][j] = (Piece*)new Empty(EMPTY, i, j);
			}
		}
	}
}
