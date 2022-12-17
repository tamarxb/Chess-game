#include "Piece.h"

// Constructor
Piece::Piece(char type, int srcCol, int srcRow, char color)
{
	this->_type = type;
	this->_srcCol = srcCol;
	this->_srcRow = srcRow;
	this->_color = color;
}

//Destructor
Piece::~Piece()
{
}

// Getters

char Piece::getType() const
{
	return this->_type;
}

int Piece::getSrcCol() const
{
	return this->_srcCol;
}


int Piece::getSrcRow() const
{
	return this->_srcRow;
}


// Setters

void Piece::setType(const char type)
{
	this->_type = type;
}

void Piece::setSrcCol(const int srcCol)
{
	this->_srcCol = srcCol;
}

void Piece::setSrcRow(const int srcRow)
{
	this->_srcRow = srcRow;
}


Piece& Piece::operator=(const Piece& other)
{
	// copy fields
	this->_srcCol = other._srcCol;
	this->_srcRow = other._srcRow;
	this->_type = other._type;
	return *this;
}
