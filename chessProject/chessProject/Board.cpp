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
	
	Piece* copyThisBoard[BOARD_LENGTH][BOARD_LENGTH];
	copyBoard(this->_board, copyThisBoard);
	
	char saveOldColor = _board[destRow][destCol]->getColor();
	this->_board[destRow][destCol] = _board[srcRow][srcCol];
	this->_board[srcRow][srcCol] = (Piece*)new Empty(EMPTY, srcRow, srcCol, WHITE); // the type doesnt matter bc its Empty
	
	this->_board[destRow][destCol]->setSrcCol(destCol);
	this->_board[destRow][destCol]->setSrcRow(destRow);
	


	/* after all checking we know that the movement is valid and all that
	remains is to check if the move that took place caused check on the king*/
	if (saveOldColor != _turn && isKingUnderAttack(*_board[destRow][destCol]))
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
			if (_board[i][j]->getType() != EMPTY && _board[i][j]->getColor() != _turn)  // we need to check the enemy color
			{
				if (isKingUnderAttack(*_board[i][j]))
				{
					_turn = _turn == BLACK ? WHITE : BLACK;

					copyBoard(copyThisBoard, _board);
					return INVALID_MOVE_AND_INVALID_MOVEMENT;
				}
			}
		}
	}
	// need to add chess check
	_turn = _turn == BLACK ? WHITE : BLACK;		// back to the turn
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
				_board[i][j] = (Piece*)new King(BLACK_KING, j, i, '1');
			}
			else if (c == WHITE_KING)
			{
				_board[i][j] = (Piece*)new King(WHITE_KING, j, i, WHITE);
			}
			else if (c == BLACK_ROOK)
			{
				_board[i][j] = (Piece*)new Rook(BLACK_ROOK, j, i, '1');
			}
			else if (c == WHITE_ROOK)
			{
				_board[i][j] = (Piece*)new Rook(WHITE_ROOK, j, i, WHITE);
			}
			else if (c == BLACK_BISHOP)
			{
				_board[i][j] = (Piece*)new Bishop(BLACK_BISHOP, j, i, BLACK);
			}
			else if (c == WHITE_BISHOP)
			{
				_board[i][j] = (Piece*)new Bishop(WHITE_BISHOP, j, i, WHITE);
			}
			else if (c == BLACK_KNIGHT)
			{
				_board[i][j] = (Piece*)new Knight(BLACK_KNIGHT, j, i, BLACK);
			}
			else if (c == WHITE_KNIGHT)
			{
				_board[i][j] = (Piece*)new Knight(WHITE_KNIGHT, j, i, WHITE);
			}
			else if (c == BLACK_QUEEN)
			{
				_board[i][j] = (Piece*)new Queen(BLACK_QUEEN, j, i, BLACK);
			}
			else if (c == WHITE_QUEEN)
			{
				_board[i][j] = (Piece*)new Queen(WHITE_QUEEN, j, i, WHITE);
			}
			else if (c == BLACK_PAWN)
			{
				_board[i][j] = (Piece*)new Pawn(BLACK_PAWN, j, i, BLACK);
			}
			else if (c == WHITE_PAWN)
			{
				_board[i][j] = (Piece*)new Pawn(WHITE_PAWN, j, i, WHITE);
			}
			else          // empty 
			{
				_board[i][j] = (Piece*)new Empty(EMPTY, j, i, EMPTY_COLOR);  
			}
		}
	}
}

bool Board::isKingUnderAttack(const Piece& piece)
{
	King* king;
	
	king = _turn == WHITE ? _blackKing : _whiteKing;	// we want enemy king

	for (int i = 0; i < BOARD_LENGTH; i++)
	{
		for (int j = 0; j < BOARD_LENGTH; j++)
		{
			if (_board[i][j]->getType() == EMPTY || _board[i][j]->getType() == king->getType() 
				|| _board[i][j]->getColor() == king->getColor())
			{
				continue;
			}
			if (_board[i][j]->isValidMove(_board, king->getSrcRow(), king->getSrcCol()) == VALID_MOVE)
			{
				return true;	
			}
			
		}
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
