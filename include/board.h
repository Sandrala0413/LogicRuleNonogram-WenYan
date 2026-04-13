#ifndef BOARD_H
#define BOARD_H

#include "cdef.h"

class Board {
	public:
		int orgBoard[Len][Len];
		int rule[8] = {0};
		// int newPaint = 1;
		Board();
		void getLine(int*, int);
		void recover(int*, int);
		void printLine(int*);
		void printBoard(Board&);
		int CompareBoard(Board&, Board&);
		void FindError(Board&, Board&);
		void LSRecover(int*, int);
		bool check(int);
};

#endif
