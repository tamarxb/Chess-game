#pragma once
#include "Piece.h"
#include <string>
#include <math.h>

#define EMPTY2 '#'
#define WHITE '0'
#define BLACK '1'
#define START_ROW_OF_WHITE_PAWN 6
#define START_ROW_OF_BLACK_PAWN 1


class Pawn : public Piece
{
public:

	// Constructor
	Pawn(char type, int srcCol, int srcRow, char color);

	//Destructor
	~Pawn();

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

