#include "Piece.h"

// Constructor
Piece::Piece(std::string color, char type, int srcCol, int destCol, int srcRow, int destRow)
{
	this->_color = color;
	this->_type = type;
	this->_srcCol = srcCol;
	this->_destCol = destCol;
	this->_srcRow = srcRow;
	this->_destRow = destRow;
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

int Piece::getDestCol() const
{
	return this->_destCol;
}

int Piece::getSrcRow() const
{
	return this->_srcRow;
}

int Piece::getDestRow() const
{
	return this->_destRow;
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

void Piece::setDestCol(const int destCol)
{
	this->_destCol = destCol;
}

void Piece::setSrcRow(const int srcRow)
{
	this->_srcRow = srcRow;
}

void Piece::setDestRow(const int destRow)
{
	this->_destRow = destRow;
}

Piece& Piece::operator=(const Piece& other)
{
	// copy fields
	this->_color = other._color;
	this->_destCol = other._destCol;
	this->_destRow = other._destRow;
	this->_srcCol = other._srcCol;
	this->_srcRow = other._srcRow;
	this->_type = other._type;
	return *this;
}
