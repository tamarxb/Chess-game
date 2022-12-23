#pragma once
#include "Piece.h"
#include <string>
#include <math.h>

#define EMPTY2 '#'

class Knight : public Piece
{
public:

	// Constructor
	Knight(char type, int srcCol, int srcRow, char color);

	//Destructor
	~Knight();

	// Setters
	void setSrcCol(int srcCol);
	void setSrcRow(int srcRow);

	// Methods
	virtual std::string isValidMove(Piece* board[BOARD_LENGTH][BOARD_LENGTH], int destRow, int destCol) override;
};

