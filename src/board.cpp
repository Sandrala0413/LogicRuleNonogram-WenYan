#include "board.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

Board::Board() {
	for (int i = 0; i < Len; i++) {
		for (int j = 0; j < Len; j++) {
			orgBoard[i][j] = 2; // 2=x
		}
	}
}

void Board::getLine(int* line, int num) {
	if (num < Len) { // col
		for (int i = 0; i < Len; i++) {
			line[i] = orgBoard[i][num];
		}
	} else { // row
		memcpy(line, orgBoard[num - Len], Len << 2);
	}
}

void Board::recover(int* line, int num) {
	/*
	if( num < Len ){ // col
	    for( int i = 0; i < Len; i++ ){
	        if( orgBoard[i][num] != line[i] ){
	            orgBoard[i][num] = line[i];
	            //newPaint = 1;
	        }
	    }
	}
	else{ // row
	    for( int i = 0; i < Len; i++ ){
	        if( orgBoard[num - Len ][i] != line[i] ){
	            if(orgBoard[num - Len ][i] == 2)
	                orgBoard[num - Len ][i] = line[i];
	            else
	                orgBoard[num - Len ][i] = 2;
	            //printf( " !!  %d, %d\n", num, Len );
	            //newPaint = 1;
	        }
	    }
	}
	*/

	if (num < Len) { // col
		for (int i = 0; i < Len; i++) {
			if (orgBoard[i][num] != line[i] && line[i] != 2) {
				orgBoard[i][num] = line[i];
				// newPaint = 1;
			}
		}
	} else { // row
		for (int i = 0; i < Len; i++) {
			if (orgBoard[num - Len][i] != line[i] && line[i] != 2) {
				orgBoard[num - Len][i] = line[i];
				// printf( " !!  %d, %d\n", num, Len );
				// newPaint = 1;
			}
		}
	}
}

void Board::printLine(int* line) {
	for (int i = 0; i < Len; i++) {
		if (line[i] == 0) {
			printf("0 ");
		} else if (line[i] == 1) {
			printf("1 ");
		} else {
			printf("x ");
		}
	}
	printf("\n");
}

void Board::printBoard(Board& board) {
	printf("\n\n=======================================================\n\n");

	// print margin
	printf("    ");
	for (int m = 1; m < Len + 1; m++) {
		printf("%2d", m);
	}
	printf("\n\n");

	for (int i = 0; i < Len; i++) {
		printf("%2d   ", i + 1);
		for (int j = 0; j < Len; j++) {
			if (board.orgBoard[i][j] == 0) {
				printf("0 ");
			} else if (board.orgBoard[i][j] == 1) {
				printf("1 ");
			} else {
				printf("x ");
			}
		}
		printf("\n");
	}
	printf("\n=======================================================\n\n");
}

int Board::CompareBoard(Board& oldBoard, Board& newBoard) {
	int hasNew = 0;

	for (int i = 0; i < Len; i++) {
		for (int j = 0; j < Len; j++) {
			if (oldBoard.orgBoard[i][j] == 2 && newBoard.orgBoard[i][j] == 1) {
				hasNew++;
				// printf("[%d][%d] has new 1\n", j+1, i+1 );
			} else if (oldBoard.orgBoard[i][j] == 2 &&
			           newBoard.orgBoard[i][j] == 0) {
				hasNew++;
				// printf("[%d][%d] has new 0\n", j+1, i+1 );
			} else if (oldBoard.orgBoard[i][j] != newBoard.orgBoard[i][j]) {
				hasNew++;
				// printf("[%d][%d] is different => %d -> %d\n", j+1, i+1,
				// oldBoard.orgBoard[i][j],  newBoard.orgBoard[i][j]);
			}
		}
	}

	/*
	if( hasNew == 0 ){
	    printf("\nThere is NO new pixel\n\n");
	}
	else{
	    printf("\n%d pixel are different\n\n", hasNew );
	}
	*/
	return hasNew;
}

void Board::FindError(Board& Board1, Board& Board2) {
	for (int i = 0; i < Len; i++) {
		for (int j = 0; j < Len; j++) {
			if (Board1.orgBoard[i][j] != 2 && Board2.orgBoard[i][j] != 2 &&
			    Board1.orgBoard[i][j] != Board2.orgBoard[i][j]) {
				printf("[%d][%d] is different => %d -> %d\n", j + 1, i + 1,
				       Board1.orgBoard[i][j], Board2.orgBoard[i][j]);
				system("PAUSE");
			}
		}
	}
}

void Board::LSRecover(int* C, int num) {
	for (int i = 0; i < Len; i++) {
		if (orgBoard[num - 1][i] != C[i + 1] && orgBoard[num - 1][i] == 2) {
			orgBoard[num - 1][i] = C[i + 1];
		}
	}
}

bool Board::check(int num) {
	int hasPainted = 0;
	if (num < Len) { // col
		for (int i = 0; i < Len; i++) {
			if (orgBoard[i][num] == 1 || orgBoard[i][num] == 0) hasPainted++;
		}
	} else { // row
		for (int i = 0; i < Len; i++) {
			if (orgBoard[num - Len][i] == 1 || orgBoard[num - Len][i] == 0)
				hasPainted++;
		}
	}
	if (hasPainted >= Len) return true;
	return false;
}
