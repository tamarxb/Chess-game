#include "Piece.h"

// Constructor
Piece::Piece(std::string color, char type, int srcCol, int srcRow)
{
	this->_color = color;
	this->_type = type;
	this->_srcCol = srcCol;
	this->_srcRow = srcRow;
}

//Destructor
Piece::~Piece()
{
}

// Getters
std::string Piece::getColor() const
{
	return this->_color;
}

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
void Piece::setColor(const std::string color)
{
	this->_color = color;
}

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
	this->_color = other._color;
	this->_srcCol = other._srcCol;
	this->_srcRow = other._srcRow;
	this->_type = other._type;
	return *this;
}
