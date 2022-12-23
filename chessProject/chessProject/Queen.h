#pragma once
#include "Piece.h"
#include <string>
#include <math.h>

#define MAX_ROW_AND_COL 8

class Queen : public Piece
{
public:

	// Constructor
	Queen(char type, int srcCol, int srcRow, char color);

	//Destructor
	~Queen();


	// methods
	std::string isValidMove(Piece* board[BOARD_LENGTH][BOARD_LENGTH], int destRow, int destCol) override;
	//bool isAttacking(Piece& king, Board& board) const override;

	// setters
	void setSrcCol(int srcCol);
	void setSrcRow(int srcRow);
};

