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

	// Getters
	char getType() const;
	int getSrcCol() const;
	int getSrcRow() const;
	char getColor() const;

	// Setters
	void setType(const char type);
	void setSrcCol(const int srcCol);
	void setSrcRow(const int srcRow);
	void setColor(const char color);

	// methods
	int isValidMove(int destRow, int destCol) const override;

protected:
	char _color; // 0 - white, else - black
	char _type;
	int _srcCol;
	int _srcRow;
};

