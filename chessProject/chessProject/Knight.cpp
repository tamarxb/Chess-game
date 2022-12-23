#include "Knight.h"
#include <algorithm>
#include <iostream>

// Constructor
Knight::Knight(char type, int srcCol, int srcRow, char color) : Piece(type, srcCol, srcRow, color)
{
}

//Destructor
Knight::~Knight()
{
}

// Setters
void Knight::setSrcCol(int srcCol)
{
    Piece::setSrcCol(srcCol);
}

void Knight::setSrcRow(int srcRow)
{
    Piece::setSrcRow(srcRow);
}


// Methods
std::string Knight::isValidMove(Piece* board[BOARD_LENGTH][BOARD_LENGTH], int destRow, int destCol)
{
    if ((abs(_srcCol - destCol) == 1 && abs(_srcRow - destRow) == 2 ||
        abs(_srcCol - destCol) == 2 && abs(_srcRow - destRow) == 1))
    {
        return VALID_MOVE;  // the knight can pass by another pieces so
        //no need to check if there are pieces that blocking
    }
    return INVALID_MOVE_AND_INVALID_MOVEMENT;
}
