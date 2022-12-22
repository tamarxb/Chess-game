#pragma once
#include "Piece.h"
#include <string>
#include <math.h>

class King : public Piece
{
public:

	// Constructor
	King(char type, int srcCol, int srcRow, char color);

	//Destructor
	~King() override;

	// methods
	std::string isValidMove(Piece* board[BOARD_LENGTH][BOARD_LENGTH], int destRow, int destCol) const override;
	//bool isAttacking(Piece& king, Board& board) const override;

};

