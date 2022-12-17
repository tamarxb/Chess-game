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
	~King();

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
	char _type;
	int _srcCol;
	int _srcRow;
	char _color; // 0 - white, else - black
};

