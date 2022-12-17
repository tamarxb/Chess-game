#pragma once
#include "Piece.h"
class Empty : Piece
{
public:
	//d'tor
	Empty(char type, int srcCol, int srcRow);

	//c'tor
	~Empty();


	// getters
	char getType() const;
	int getSrcCol() const;
	int getSrcRow() const;

	// setters
	void setType(const char type);
	void setSrcCol(const int srcCol);
	void setSrcRow(const int srcRow);

	// methods
	int isValidMove(int destRow, int destCol) const override;

protected:
	//fields
	char _type;
	int _srcCol;
	int _srcRow;
};
#pragma once
