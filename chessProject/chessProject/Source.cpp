/*
This file servers as an example of how to use Pipe.h file.
It is recommended to use the following code in your project, 
in order to read and write information from and to the Backend
*/

#include "Pipe.h"
#include "Piece.h"
#include "Board.h"
#include "Empty.h"
#include "King.h"
#include "Rook.h"
#include <string.h>
#include <iostream>
#include <thread>
#include <cstring>

using std::cout;
using std::endl;
using std::string;

#define WHITE_TURN '0'
#define BLACK_TURN '1'		
#define TURN_INDEX 64


void main()
{
	srand(time_t(NULL));

	
	Pipe p;
	bool isConnect = p.connect();
	int turn = -1;
	Piece* board[8][8];
	std::string code = VALID_MOVE;

	string ans;
	while (!isConnect)
	{
		cout << "cant connect to graphics" << endl;
		cout << "Do you try to connect again or exit? (0-try again, 1-exit)" << endl;
		std::cin >> ans;

		if (ans == "0")
		{
			cout << "trying connect again.." << endl;
			Sleep(5000);
			isConnect = p.connect();
		}
		else 
		{
			p.close();
			return;
		}
	}
	

	char msgToGraphics[1024];
	// msgToGraphics should contain the board string accord the protocol
	// YOUR CODE

	strcpy_s(msgToGraphics, "rnbkqbnrpppppppp################################PPPPPPPPRNBKQBNR1"); // just example...
	
	p.sendMessageToGraphics(msgToGraphics);   // send the board string

	// get message from graphics
	string msgFromGraphics = p.getMessageFromGraphics();


	if (msgToGraphics[TURN_INDEX] == WHITE_TURN)
		turn = WHITE_TURN;
	else
		turn = BLACK_TURN;
	King* bKing = new King(BLACK_KING, 0, 3, '1');		// position in the start of the game
	King* wKing = new King(WHITE_KING, 7, 3, WHITE);		//   ================

	Board* b = new Board(board, turn, bKing, wKing);

	b->castFromStringToArray(msgToGraphics);

	//p.sendMessageToGraphics(msgToGraphics);   // send the board string

	while (msgFromGraphics != "quit")
	{
		// should handle the string the sent from graphics
		// according the protocol. Ex: e2e4           (move e2 to e4)
		
		// YOUR CODE
		
		//////////////////////////////////////////////////
		int startColIndex = msgFromGraphics[0] - 'a';
		int startRowIndex = 7 - (msgFromGraphics[1] - '1');
		int  endColIndex = msgFromGraphics[2] - 'a';				// casting to indexes in 2d array
		int endRowIndex = 7 - (msgFromGraphics[3] - '1');
		//////////////////////////////////////////////////
		
		std::cout << "trying to move from " << startRowIndex << ", " << startColIndex << " to "
			<< endRowIndex << ", " << endColIndex << "\n";
		/*WHITE_TURN '0'
		BLACK_TURN '1'	*/
		const char* code = b->move(startRowIndex, startColIndex, endColIndex, endRowIndex);

		//strcpy_s()
		strcpy_s(msgToGraphics, code); // msgToGraphics should contain the result of the operation
		b->printBoard();
		/******* JUST FOR EREZ DEBUGGING ******/
	//	int r = rand() % 10; // just for debugging......
	//	msgToGraphics[0] = (char)(1 + '0');
	//	msgToGraphics[1] = 0;
		/******* JUST FOR EREZ DEBUGGING ******/

		if (turn == BLACK_TURN && code == VALID_MOVE || code == VALID_MOVE_AND_CHECKMATE || code == VALID_MOVE_AND_CHESS)
		{
			turn = WHITE_TURN;
			b->setTurn(WHITE_TURN);
		}
		else if (code == VALID_MOVE || code == VALID_MOVE_AND_CHECKMATE || code == VALID_MOVE_AND_CHESS)
		{
			turn = BLACK_TURN;
			b->setTurn(BLACK_TURN);
		}
			
		std::cout << "current turn: ";
		if (turn == BLACK_TURN)
			std::cout << "BLACK" << std::endl;
		else
			std::cout << "WHITE" << std::endl;
		// return result to graphics		
		p.sendMessageToGraphics(msgToGraphics);   

		// get message from graphics
		msgFromGraphics = p.getMessageFromGraphics();
		std::cout << msgFromGraphics << std::endl;
		
	}

	p.close();
}