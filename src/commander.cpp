#include "commander.h"

double Commander::Start(int* data, int probNum) {
	// initialize board
	Board b;
	Board useBoard;

	LogicSolver lgSolver;
	LineSolving lineSolver;
	Board newBoard;
	Board oldBoard;
	Board lineSolveBoard;
	int new_pixel = 1;
	double start_time, end_time, start_time2, end_time2;

	// Line Solving and Propogate
	start_time = clock();
	lineSolveBoard = lineSolver.lineSolving(data, lineSolveBoard);
	end_time = clock();

	lineSolvePixel += useBoard.CompareBoard(b, lineSolveBoard);

	// Logic Rule
	new_pixel = 1;

	// 初始化每個Rule的計數
	for (int i = 0; i < 8; i++) {
		newBoard.rule[i] = 0;
	}

	start_time2 = clock();
	newBoard = lgSolver.RLmost_init(data, newBoard);
	while (new_pixel > 0) {
		oldBoard = newBoard;
		newBoard = lgSolver.logicRule(data, newBoard);
		new_pixel = useBoard.CompareBoard(oldBoard, newBoard);
	}
	end_time2 = clock();

	logicPixel += useBoard.CompareBoard(b, newBoard);

	// printf("Total = %d, Pre = %d, Rule1 = %d, Rule245 = %d, Rule3 = %d,
	// Rule1_5 = %d Extra = %d \n", useBoard.CompareBoard( b, newBoard ),
	// newBoard.rule[0], newBoard.rule[1], newBoard.rule[2], newBoard.rule[3],
	// newBoard.rule[7], newBoard.rule[6]);

	// 記錄每個Rule的結果
	// ofstream outData;
	// outData.open("Rule.csv", ios::app);
	// outData << probNum << "," << useBoard.CompareBoard(b, newBoard) << ","
	//         << newBoard.rule[0] << "," << newBoard.rule[1] << ","
	//         << newBoard.rule[2] << "," << newBoard.rule[3] << ","
	//         << newBoard.rule[7] << "," << newBoard.rule[6] << endl;
	// outData.close();

	// 比較結果
	int cli = useBoard.CompareBoard(b, lineSolveBoard);
	int clo = useBoard.CompareBoard(b, newBoard);

	// 時間
	double tli = (end_time - start_time) / CLOCKS_PER_SEC;
	double tlo = (end_time2 - start_time2) / CLOCKS_PER_SEC;

	lineSolveTime += tli;
	logicTime += tlo;

	// 輸出結果
	// output(cli, clo, tli, tlo, probNum);

	/*
	useBoard.printBoard(lineSolveBoard);
	useBoard.printBoard(newBoard);
	*/

	printf("\tLineSolving|LogicRule\n");
	printf("\t-----------|-----------\n");

	printf("pixel  \t   %4d    ", cli, clo);
	if (cli > clo)
		printf(">");
	else if (cli == clo)
		printf("=");
	else
		printf("<");
	printf(" %4d\n", clo);

	printf("time(s)\t  %.3lf    ", tli, tlo);
	if (tli > tlo)
		printf(">");
	else if (tli == tlo)
		printf("=");
	else
		printf("<");
	printf("  %.3lf\n\n", tlo);

	printf("################################################\n\n\n");

	FILE* f = fopen("log.txt", "a+");
	fprintf(f, "$%d\n", probNum);
	fprintf(f, "logicSolve: %d\n", clo);
	fprintf(f, "Time: %3.6lf\n", tlo);
	fclose(f);
	return tlo;
}

void Commander::output(int cli, int clo, double tli, double tlo, int probNum) {
	ofstream output;
	output.open("output.csv", ios::app);
	output << probNum << "," << cli << "," << clo << "," << tli << "," << tlo
	       << endl;
	output.close();
}
