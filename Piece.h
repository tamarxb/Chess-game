#pragma once
//#include "MyBoard.h"
#include <string>

#define ValidMove 0                           					
#define ValidMoveAndChess 1							 
#define InValidMoveSrcEmpty 2									 
#define InValidMoveDestTaken 3										 
#define InValidMoveAndChess 4                              
#define InValidMoveAndIndexInValid 5                            
#define InValidMoveAndInValidMovement 6                            
#define InValidMoveAndSameSrcAndDest 7
#define ValidMoveAndCheckMate 8


class Piece
{
public:
	// Constructor
	Piece(std::string color, char type, int srcCol, int destCol, int srcRow, int destRow);

	//Destructor
	virtual ~Piece();

	// Getters
	std::string getColor() const;
	char getType() const;
	int getSrcCol() const;
	int getDestCol() const;
	int getSrcRow() const;
	int getDestRow() const;

	// Setters
	void setColor(const std::string color);
	void setType(const char type);
	void setSrcCol(const int srcCol);
	void setDestCol(const int destCol);
	void setSrcRow(const int srcRow);
	void setDestRow(const int destRow);

	// Methods
	virtual double isValidMove() const = 0;

	// Operator overloading
	Piece& operator=(const Piece& other);

protected:
	std::string _color;
	char _type;
	int _srcCol;
	int _destCol;
	int _srcRow;
	int _destRow;
};
