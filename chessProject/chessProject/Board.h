#pragma once
#include "Empty.h"
#include "King.h"
#include "Bishop.h"
#include "Knight.h"
#include "Piece.h"
#include "Queen.h"
#include "Pawn.h"
#include "Rook.h"
#include <stdio.h>
#include <iostream>
#include <string.h>


#define BOARD_LENGTH 8
#define WHITE '0'
#define BLACK '1'
#define EMPTY_COLOR '2'

enum pieces{BLACK_KING = 'k', WHITE_KING = 'K',BLACK_QUEEN = 'q', WHITE_QUEEN = 'Q',
		BLACK_ROOK = 'r', WHITE_ROOK = 'R', BLACK_KNIGHT = 'n', WHITE_KNIGHT = 'N',
		BLACK_BISHOP = 'b', WHITE_BISHOP = 'B', BLACK_PAWN = 'p', WHITE_PAWN = 'P',
		EMPTY = '#' };


class Board
{
public:
	//fields
	Piece* _board[BOARD_LENGTH][BOARD_LENGTH];
	char _turn;			// 0 - white, else - black
	King* _blackKing;
	King* _whiteKing;

public:
	//d'tor
	Board(Piece* board[BOARD_LENGTH][BOARD_LENGTH], int turn, King* blackKing, King* whiteKing);
	
	//c'tor
	~Board();

	//methods
	void printBoard();							// print _board
	const char* move(int srcRow, int srcCol, int destCol, int destRow);		// update the board and check if valid
	void castFromStringToArray(std::string str);	// cast the string into _board
	bool isKingUnderAttack(const Piece& piece);
	bool isTherePiecesThatBlocking(int min, int max, int srcRow, 
		int srcCol, int destRow, int destCol, bool checkCol) const;
	void copyBoard(Piece* srcPiece[BOARD_LENGTH][BOARD_LENGTH], Piece* destBoard[BOARD_LENGTH][BOARD_LENGTH]);
	// setters
	void setTurn(const int turn);

	// operator overload
	Board& operator=(const Board& other);

};
