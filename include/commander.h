#ifndef COMMANDER_H
#define COMMANDER_H

#include <string.h>
#include <time.h>

#include <fstream>
#include <iomanip>
#include <iostream>

#include "board.h"
// #include "fixPaint.h"
#include "lineSolving.h"
#include "logicSolver.h"

using namespace std;
class Commander {
	public:
		Commander() {}
		double Start(int *data, int probNum);
		void output(int, int, double, double, int);

		int lineSolvePixel = 0;
		double lineSolveTime = 0;
		int logicPixel = 0;
		double logicTime = 0;
};

#endif
