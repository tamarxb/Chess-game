#pragma once
#include "Piece.h"
#include <string>
#include <math.h>

#define EMPTY2 '#'

class Bishop : public Piece
{
public:

	// Constructor
	Bishop(char type, int srcCol, int srcRow, char color);

	//Destructor
	~Bishop();

	// Setters
	void setSrcCol(int srcCol);
	void setSrcRow(int srcRow);
	void setType(char type);
	void setColor(char color);

	// getters 
	int getSrcCol();
	int getSrcRow();
	char getType();
	char getColor();

	// Methods
	virtual std::string isValidMove(Piece* board[BOARD_LENGTH][BOARD_LENGTH], int destRow, int destCol) override;

};

