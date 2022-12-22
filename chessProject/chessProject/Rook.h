#pragma once
#include "Piece.h"
#include <string>
#include <math.h>

#define MAX_ROW_AND_COL 8

class Rook : public Piece
{
public:

	// Constructor
	Rook(char type, int srcCol, int srcRow, char color);

	//Destructor
	~Rook();


	// methods
	std::string isValidMove(Piece* board[BOARD_LENGTH][BOARD_LENGTH], int destRow, int destCol) const override;
	//bool isAttacking(Piece& king, Board& board) const override;

	// setters
	void setSrcCol(int srcCol);
	void setSrcRow(int srcRow);
};

