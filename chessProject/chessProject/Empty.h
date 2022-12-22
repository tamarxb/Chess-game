#pragma once
#include "Piece.h"
class Empty : Piece
{
public:
	//d'tor
	Empty(char type, int srcCol, int srcRow, char color);

	//c'tor
	~Empty();


	// methods
	std::string isValidMove(Piece* board[BOARD_LENGTH][BOARD_LENGTH], int destRow, int destCol) const override;
	//bool isAttacking(Piece& king, Board& board) const override;

};
#pragma once
