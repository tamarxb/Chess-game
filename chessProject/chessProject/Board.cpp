#include "Board.h"
#include "Piece.h"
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
	if (_board[srcRow][srcCol]->isValidMove(_board, destRow, destCol) == INVALID_MOVE_AND_INVALID_MOVEMENT)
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
	Piece* copyThisBoard[BOARD_LENGTH][BOARD_LENGTH];
	copyBoard(this->_board, copyThisBoard);
	
	_board[destRow][destCol] = _board[srcRow][srcCol];
	_board[srcRow][srcCol] = (Piece*)new Empty(EMPTY, srcRow, srcCol, WHITE); // the type doesnt matter bc its Empty
	
	_board[destRow][destCol]->setSrcCol(destCol);
	_board[destRow][destCol]->setSrcRow(destRow);
	


	/* after all checking we know that the movement is valid and all that
	remains is to check if the move that took place caused check on the king*/
	if (isKingUnderAttack(*_board[destRow][destCol]))
	{
		return VALID_MOVE_AND_CHESS;
	}
	
	
	// checking the all other Pieces
	_turn = _turn == BLACK ? WHITE : BLACK;
	for (int i = 0; i < BOARD_LENGTH; i++)
	{
		int rowKing = _turn == BLACK ? _blackKing->getSrcRow() : _whiteKing->getSrcRow();
		int colKing = _turn == BLACK ? _blackKing->getSrcCol() : _whiteKing->getSrcCol();
		for (int j = 0; j < BOARD_LENGTH; j++)
		{
			if (_board[i][j]->getType() != EMPTY)  // we need to check the enemy color
			{
				if (_turn == _board[i][j]->getColor() && isKingUnderAttack(*_board[i][j]))
				{
					_turn = _turn == BLACK ? WHITE : BLACK;

					copyBoard(copyThisBoard, _board);
					return INVALID_MOVE_AND_INVALID_MOVEMENT;
				}
				/*int row = _turn == BLACK ? _blackKing->getSrcRow() : _whiteKing->getSrcRow();
				int col = _turn == BLACK ? _blackKing->getSrcCol() : _whiteKing->getSrcCol();
				if (_board[i][j]->isValidMove(_board, row, col) == VALID_MOVE) {
					_turn = _turn == BLACK ? WHITE : BLACK;
					return INVALID_MOVE_CHESS;
				}*/
				

			}
		}
	}
	// need to add chess check
//	_turn = _turn == BLACK ? WHITE : BLACK;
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

bool Board::isKingUnderAttack(const Piece& piece) const
{
	King* king;
	if (_turn == WHITE)
		king = _blackKing;   // enemy king
	else
		king = _whiteKing;

	// if the piece is not on the same row/col/diagn so there is no need to check the Piece isnt
	// attcking the king
	/*if (piece.getSrcRow() != king->getSrcRow() && piece.getSrcCol() != king->getSrcCol() &&
		std::abs(piece.getSrcRow() - king->getSrcRow()) != std::abs(piece.getSrcCol() - king->getSrcCol()))
	{
		return false;
	}*/
		

	// checking if there is other Pieces the bloacking the king

	if (piece.getSrcRow() == king->getSrcRow())
	{
		int minCol = std::min(piece.getSrcCol(), king->getSrcCol());
		int maxCol = std::max(piece.getSrcCol(), king->getSrcCol());
	
		for (int i = minCol; i < maxCol; i++)
		{
			if (_board[piece.getSrcRow()][i]->getType() != EMPTY)
			{
				if (piece.getSrcCol() != i && king->getSrcCol() != i)
					return false;
			}
			//&& _board[i][piece.getSrcCol()]->getType() != BLACK_ROOK && _board[i][piece.getSrcCol()]->getType() != WHITE_ROOK)
		}
	}
	else if(piece.getSrcCol() == king->getSrcCol())		// same col
	{
		int minRow = std::min(piece.getSrcRow(), king->getSrcRow());
		int maxRow = std::max(piece.getSrcRow(), king->getSrcRow());

		for (int i = minRow; i < maxRow; i++)
		{
			if (_board[i][piece.getSrcCol()]->getType() != EMPTY)
			{
				if(piece.getSrcRow() != i && king->getSrcRow() != i)
					return false;
			}
			// && _board[piece.getSrcRow()][i]->getType() != BLACK_ROOK && _board[piece.getSrcRow()][i]->getType() != WHITE_ROOK
		}
	}
	// need to add else for diagonal but later
	if ((piece.getType() == BLACK_ROOK || piece.getType() == WHITE_ROOK) 
		&& (piece.getSrcRow() == king->getSrcRow() || piece.getSrcCol() == king->getSrcCol()))
	{ 
		return true;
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

void Board::copyBoard(Piece* srcPiece[BOARD_LENGTH][BOARD_LENGTH], Piece* destBoard[BOARD_LENGTH][BOARD_LENGTH])
{
	// deep copy
	for (int i = 0; i < BOARD_LENGTH; i++)
	{
		for (int j = 0; j < BOARD_LENGTH; j++)
		{
			destBoard[i][j] = srcPiece[i][j];
		}
	}
}
	
void Board::setTurn(const int turn)
{
	_turn = turn;
}

Board& Board::operator=(const Board& other)
{
	// copy fields
	this->_blackKing = other._blackKing;
	this->_whiteKing = other._whiteKing;	// I have = operator overload in Piece
	this->_turn = other._turn;

	// deep copy
	for (int i = 0; i < BOARD_LENGTH; i++)
	{
		for (int j = 0; j < BOARD_LENGTH; j++)
		{
			this->_board[i][j] = other._board[i][j];
		}
	}
	return *this;
}
