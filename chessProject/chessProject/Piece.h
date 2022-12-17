#pragma once
//#include "MyBoard.h"
#include <string>

#define VALID_MOVE 0                           					
#define VALID_MOVE_AND_CHESS 1							 
#define IVALID_MOVE_SRC_EMPTY 2		

#define INVALID_MOVE_DEST_TAKEN 3										 
#define INVALID_MOVE_CHESS 4                              
#define INVALID_MOVE_INDEX_INVALID 5    
#define INVALID_MOVE_AND_INVALID_MOVEMENT 6                            
#define INVALID_MOVE_SAME_SRC_AND_DEST 7
#define VALID_MOVE_AND_CHECKMATE 8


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
