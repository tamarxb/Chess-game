#include "Board.h"
#include <algorithm>

//c'tor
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

//d'tor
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

//printing board
void Board::printBoard()
{
	std::cout << "FIRST: " << _board[0][0]->getType() << "\n";
	for (int i = 0; i < BOARD_LENGTH; i++)
	{
		for (int j = 0; j < BOARD_LENGTH; j++)
		{
			std::cout << _board[i][j]->getType() << " ";
		}
		std::cout << std::endl;
	}
}

// checking all the rules of the chess game
const char* Board::move(int srcRow, int srcCol, int destCol, int destRow)
{
	std::cout << "src: " << _board[srcRow][srcCol]->getType() << "\n";
	std::cout << "dest: " << _board[destRow][destCol]->getType() << "\n";
	_board[srcRow][srcCol]->setSrcCol(srcCol);
	_board[srcRow][srcCol]->setSrcRow(srcRow);
	if (_board[srcRow][srcCol]->getColor() != _turn || _board[srcRow][srcCol]->getType() == '#')
	{
		return INVALID_MOVE_SRC_EMPTY;
	}
	if (_board[destRow][destCol]->getColor() == _turn && _board[destRow][destCol]->getType() != EMPTY)
	{
		return INVALID_MOVE_DEST_TAKEN;
	}
	// NEED TO ADD INVALID CHESS (4)
	if (destCol > BOARD_LENGTH || srcCol > BOARD_LENGTH)
	{
		return INVALID_MOVE_INDEX_INVALID;
	}
	if (destCol == srcCol && destRow == srcRow)
	{
		return INVALID_MOVE_SAME_SRC_AND_DEST;
	}
	if (_board[srcRow][srcCol]->isValidMove(destRow, destCol) == INVALID_MOVE_AND_INVALID_MOVEMENT)
	{
		return INVALID_MOVE_AND_INVALID_MOVEMENT;
	}

	// checking if there are pieces the blocking the Piece
	for (int col = std::min(srcCol, destCol) + 1; col < std::max(srcCol, destCol); col++)
	{
		if (_board[srcRow][col]->getType() != EMPTY)
		{
			return INVALID_MOVE_AND_INVALID_MOVEMENT;
		}
	}
	/* after all checking we know that the movement is valid and all that
	remains is to check if the move that took place caused check on the king*/
	if (isKingUnderAttack(srcRow, srcCol, destCol, destRow))
	{
		_board[destRow][destCol] = _board[srcRow][srcCol];
		_board[srcRow][srcCol] = (Piece*)new Empty(EMPTY, srcRow, srcCol, WHITE);
		return VALID_MOVE_AND_CHESS;
	}
	_board[destRow][destCol] = _board[srcRow][srcCol];
	_board[srcRow][srcCol] = (Piece*)new Empty(EMPTY, srcRow, srcCol, WHITE); // the type doesnt matter bc its Empty
	
	

	// need to add chess check
	return VALID_MOVE;
}


// casting the string we got from graphics to 2d array 
void Board::castFromStringToArray(std::string str)
{
	for (int i = 0; i < BOARD_LENGTH; i++)
	{
		for (int j = 0; j < BOARD_LENGTH; j++)
		{
			char c = str[i * BOARD_LENGTH + j];
			if (c == BLACK_KING)
			{
				_board[i][j] = (Piece*)new King(BLACK_KING, i, j, '1');
			}
			else if (c == WHITE_KING)
			{
				_board[i][j] = (Piece*)new King(WHITE_KING, i, j, WHITE);
			}
			else if (c == BLACK_ROOK)
			{
				_board[i][j] = (Piece*)new Rook(BLACK_ROOK, i, j, '1');
			}
			else if (c == WHITE_ROOK)
			{
				_board[i][j] = (Piece*)new Rook(WHITE_ROOK, i, j, WHITE);
			}
			else          // empty 
			{
				_board[i][j] = (Piece*)new Empty(EMPTY, i, j, EMPTY_COLOR);  
			}
		}
	}
}

/*return true if the king is under attack*/
bool Board::isKingUnderAttack(int srcRow, int srcCol, int destCol, int destRow) const
{
	King* king;
	bool checkCol = true;
	if (_turn == WHITE)
		king = _blackKing;   // enemy king
	else
		king = _whiteKing;
	int kingSrcCol = king->getSrcCol();
	int kingSrcRow = king->getSrcRow();
	int type = _board[srcRow][srcCol]->getType();
	if(type == BLACK_ROOK || type == WHITE_ROOK)
	{
		if (kingSrcRow == destRow)		// king and rook on the same col
		{
			int min = std::min(kingSrcCol, destCol);
			int max = std::max(kingSrcCol, destCol);
			checkCol = false;	// need to check row
			return isTherePiecesThatBlocking(min, max, srcRow, srcCol, destRow, destCol, checkCol);
		}
		else if (destCol == kingSrcCol)	// king and rook on the same col
		{
			int min = std::min(destRow, kingSrcRow);
			int max = std::max(destRow, kingSrcRow);
			return isTherePiecesThatBlocking(min, max, srcRow, srcCol, destRow, destCol, checkCol);
		}
		return false;
	}
	
	return false;
}

/* checking if there is pieces that blocking between the Piece and the king
 if there is so he is not attacking*/
bool Board::isTherePiecesThatBlocking(int min, int max, int srcRow, int srcCol, int destRow, int destCol, bool checkCol) const
{
	if (checkCol)
	{
		for (int i = min; i < max; i++)
		{
			if (_board[i][destCol]->getType() != EMPTY && _board[i][destCol]->getType() != BLACK_KING
				&& _board[i][destCol]->getType() != WHITE_KING)
			{
				return false;
			}
		}
	}
	else
	{
		for (int i = min; i < max; i++)
		{
			if (_board[destRow][i]->getType() != EMPTY && _board[destRow][i]->getType() != BLACK_KING
				&& _board[destRow][i]->getType() != WHITE_KING)
			{
				return false;
			}
		}
	}
	
	return true;
}
	
void Board::setTurn(const int turn)
{
	_turn = turn;
}
