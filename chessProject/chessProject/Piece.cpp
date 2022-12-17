#include "Piece.h"

// Constructor
//Piece::Piece(char type, int srcCol, int srcRow, char color)
//{

//}

Piece::Piece(char type, int srcCol, int srcRow, char color)
{
	_type = type;
	_srcCol = srcCol;
	_srcRow = srcRow;
	_color = color;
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

char Piece::getColor() const
{
	return _color;
}


// Setters

void Piece::setSrcCol(const int srcCol)
{
	this->_srcCol = srcCol;
}

void Piece::setSrcRow(const int srcRow)
{
	this->_srcRow = srcRow;
}

void Piece::setType(const int type)
{
	_type = type;
}

void Piece::setColor(const char color)
{
	_color = color;
}


Piece& Piece::operator=(const Piece& other)
{
	// copy fields
	this->_srcCol = other._srcCol;
	this->_srcRow = other._srcRow;
	this->_type = other._type;
	return *this;
}

