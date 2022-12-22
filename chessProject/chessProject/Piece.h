#pragma once
#include <string>
#include <algorithm>
#include <iostream>

#define VALID_MOVE "0"                           					
#define VALID_MOVE_AND_CHESS "1"							 
#define INVALID_MOVE_SRC_EMPTY "2"		
#define INVALID_MOVE_DEST_TAKEN "3"										 
#define INVALID_MOVE_CHESS "4"                              
#define INVALID_MOVE_INDEX_INVALID "5"    
#define INVALID_MOVE_AND_INVALID_MOVEMENT "6"                            
#define INVALID_MOVE_SAME_SRC_AND_DEST "7"
#define VALID_MOVE_AND_CHECKMATE "8"
#define BOARD_LENGTH 8
#define EMPTY2 '#'

class Piece
{
public:
	// Constructor
	Piece(char type, int srcCol, int srcRow, char color);

	//Destructor
	virtual ~Piece();

	// Getters
	char getType() const;
	int getSrcCol() const;
	int getSrcRow() const;
	char getColor() const;

	// Setters
	void setSrcCol(const int srcCol);
	void setSrcRow(const int srcRow);
	void setType(const int type);
	void setColor(const char color);

	// Methods
	virtual std::string isValidMove(Piece* board[BOARD_LENGTH][BOARD_LENGTH], int destRow, int destCol) const = 0;
	//virtual bool isAttacking(Piece& king, Board& board) const = 0;

	// Operator overloading
	Piece& operator=(const Piece& other);

protected:
	char _type;
	int _srcCol;
	int _srcRow;
	char _color; // 0 - white, else - black
};
