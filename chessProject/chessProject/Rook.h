#pragma once
#include "Piece.h"
#include <string>
#include <math.h>

#define MAX_ROW_AND_COL 8

class Bishop : public Piece
{
public:

	// Constructor
	Bishop(char type, int srcCol, int srcRow);

	//Destructor
	~Bishop();

	// Getters
	char getType() const;
	int getSrcCol() const;
	int getSrcRow() const;

	// Setters
	void setType(const char type);
	void setSrcCol(const int srcCol);
	void setSrcRow(const int srcRow);

	// methods
	int isValidMove(int destRow, int destCol) const override;

protected:
	char _type;
	int _srcCol;
	int _srcRow;
};

