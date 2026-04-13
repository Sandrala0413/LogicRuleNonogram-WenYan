#ifndef LOGICSOLVER_H
#define LOGICSOLVER_H

#include <cstdio>
#include <cstring>

#include "board.h"

class LogicSolver {
	public:
		LogicSolver() {}
		// 初始化
		Board RLmost_init(int*, Board);
		// 規則
		Board logicRule(int*, Board);
		// 計算範圍
		void leftmost(int[], int, int[], int, int, int);
		void rightmost(int[], int, int[], int, int, int);
		void RLmost(int*, int);
		bool check(int[], int, int[]);
};

#endif
