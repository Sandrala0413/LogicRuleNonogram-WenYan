#ifndef LINESOLVING_H
#define LINESOLVING_H

#include <cstdio>
#include <cstring>

#include "board.h"

class LineSolving {
	public:
		LineSolving() {};
		Board lineSolving(int*, Board);

		// propagate
		bool fix(int, int);
		bool fix0(int, int);
		bool fix1(int, int);
		void paint(int, int);
		void paintP(int, int);
		void paint0(int, int);
		void paint1(int, int);
		void merge(int, int);
		void mergeC(int*, int*);

		// function
		void init_C();
		void init_rowANDcol();
		void init_count();
		void init_d();
		void init_RowChange();
		void init_ColChange();
		void propagationCol(int);
		void propagationRow(int);
		void propagate();
		void print();
};

#endif
