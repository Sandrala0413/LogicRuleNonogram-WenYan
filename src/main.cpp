#include <stdlib.h>

#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <vector>

#include "board.h"
#include "cdef.h"
#include "commander.h"
#include "scanner.h"

using namespace std;

int main(int argc, char *argv[]) {
	double time;
	double tli = 0, tlo = 0;
	// 讀取整個檔案
	int probData[probMaxLen] = {}; // 當前問題數據
	readFile();

	// 記錄每個 Rule 的結果（追加模式）
	// ofstream outData;
	// outData.open("Rule.csv", ios::app);
	// outData << ",TOTAL,Pre,RULE1,RULE245,RULE3,RULE1_5,newRule" << endl;
	// outData.close();

	// ofstream output;
	// output.open("output.csv", ios::app);
	// output << "probNum,cli,clo,tli,tlo" << endl;
	// output.close();

	// 開始解題
	Commander command;
	for (int probNum = 0; probNum < totaNum; probNum++) {
		// int probNum = 2; // 檢查
		// printf("################################################\n
		// $%d\n################################################\n", probNum+1);
		printf("$%d\n", probNum + 1);
		// 獲取當前問題數據
		/*
		    j => probData[0] -> 0, 14, 28... j
		    i => probData[1] -> 1, 2, 3... 14*j + i ( 14 == maxClue )
		*/

		getData(probData, probNum);

		// 開始

		time = command.Start(probData, probNum + 1);
		tlo += time;
	}
	printf("Total pixel:\nLineSolving : %d\nLogicRule : %d\n",
	       command.lineSolvePixel, command.logicPixel);
	printf("Total time:\nLineSolving : %lf\nLogicRule : %lf\n",
	       command.lineSolveTime, command.logicTime);

	printf("--------------------Logic Solve--------------------\n");
	printf("total=%d \n", command.logicPixel);
	printf("Average pixel: %f\n", (double)command.logicPixel / 1000);
	printf("Total Propagation Time: %lf sec\n",
	       command.logicTime);
	printf("Average Propagation Time: %lf sec\n",
	       command.logicTime / 1000);

	printf("--------------------Line Solving--------------------\n");
	printf("total=%d \n", command.lineSolvePixel);
	printf("Average pixel: %f\n", (double)command.lineSolvePixel / 1000);
	printf("Total Propagation Time: %lf sec\n",
	       command.lineSolveTime );
	printf("Average Propagation Time: %lf sec\n",
	       command.lineSolveTime / 1000);

	return 0;
}
