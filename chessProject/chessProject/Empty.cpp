#include "Empty.h"

Empty::Empty(char type, int srcCol, int srcRow, char color) : Piece(type, srcCol, srcRow, color)
{
}

Empty::~Empty()
{
}

std::string Empty::isValidMove(int destRow, int destCol) const
{
	// its empty so no need to check
	return "0";
}
