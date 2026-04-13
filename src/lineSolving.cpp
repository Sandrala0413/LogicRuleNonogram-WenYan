#include "lineSolving.h"

#define DEBUG

// variable
int C[Len + 1][Len + 1]; // 25*25nonogram
static int S[Len + 1];
static int d[Len / 2 + 1];
bool isConflict = false;
int rowChange[Len + 1];
int colChange[Len + 1];
int x = 0;
int row[Len + 1][Len / 2 + 1];
int col[Len + 1][Len / 2 + 1];
int row_count[Len + 1];
int col_count[Len + 1];

Board LineSolving::lineSolving(int *data, Board b) {
	x = 0;
	init_C();
	init_rowANDcol();
	init_count();
	init_RowChange();
	init_ColChange();
	int dataShift = 0;
	int j = 0;

	// col
	for (int num = 0; num < probLen / 2; num++) {
		dataShift = num * maxClue;
		j = data[dataShift];
		for (int i = 0; i < j; i++) {
			col[num][i] = data[dataShift + i + 1];
		}
		col_count[num] = j;
	}

	// row
	int k = 0;
	for (int num = probLen / 2; num < probLen; num++) {
		dataShift = num * maxClue;
		j = data[dataShift];
		for (int i = 0; i < j; i++) {
			row[k][i] = data[dataShift + i + 1];
		}
		row_count[k] = j;
		k++;
	}

	propagate();

	// write back
	for (int i = 1; i < Len + 1; i++) {
		b.LSRecover(C[i], i);
	}

	// b.printBoard(b);
	return b;
}

void LineSolving::propagate() {
	// col
	x = 0;
	while (x < Len) {
		propagationCol(x);
		if (isConflict) return;
		if (!isConflict) {
			for (int i = 0; i < Len + 1; i++) {
				C[i][x + 1] = S[i];
			}
		}

		init_d();
		x++;
	}

	// row
	x = 0;
	while (x < Len) {
		propagationRow(x);
		if (isConflict) return;
		if (!isConflict) {
			for (int i = 0; i < Len + 1; i++) {
				if (C[(x % 25) + 1][i] != S[i]) {
					colChange[i] = 1; // row����Acol�A��@��
				}
				C[(x % 25) + 1][i] = S[i];
			}
		}

		init_d();
		x++;
	}

	while (1) {
		int rowConfirm = 0;
		int colConfirm = 0;

		// col
		x = 0;
		while (x < Len) {
			if (colChange[x + 1] == 1) {
				propagationCol(x);
				if (isConflict) return;
				if (!isConflict) {
					for (int i = 0; i < Len + 1; i++) {
						if (C[i][x + 1] != S[i]) {
							rowChange[i] = 1; // col����Arow�A��@��
							rowConfirm++;     // row�T�w�粒
							C[i][x + 1] = S[i];
						}
					}
				}
			}
			init_d();
			x++;
		}
		init_ColChange();

		// row
		x = 0;
		while (x < Len) {
			if (rowChange[(x % Len) + 1] == 1) {
				propagationRow(x);
				if (isConflict) return;
				if (!isConflict) {
					for (int i = 0; i < Len + 1; i++) {
						if (C[(x % Len) + 1][i] != S[i]) {
							colChange[i] = 1;
							colConfirm++; // col�T�w�粒
							C[(x % Len) + 1][i] = S[i];
						}
					}
				}
			}
			init_d();
			x++;
		}
		init_RowChange();

		if (rowConfirm == 0 && colConfirm == 0) break;
	}
}

// col
void LineSolving::propagationCol(int c) {
	int ii = Len + 1;
	int jj = 0;
	isConflict = false;

	init_d();

	jj = col_count[c];

	for (int i = 0; i < jj; i++) {
		d[i] = col[c][i];
	}

	for (int i = 0; i < Len + 1; i++) { // x
		S[i] = C[i][c + 1];
	}

	paint(ii, jj);
}

// row
void LineSolving::propagationRow(int r) {
	int ii = Len + 1;
	int jj = 0;
	isConflict = false;

	init_d();

	jj = row_count[r];
	for (int i = 0; i < jj; i++) {
		d[i] = row[r][i];
	}

	for (int i = 0; i < Len + 1; i++) {
		S[i] = C[r + 1][i];
	}

	paint(ii, jj);
}

// fix
bool LineSolving::fix(int i, int j) {
	if (i == 0 && j == 0)
		return true;
	else if (i == 0 && j >= 1)
		return false;
	else {
		return fix0(i, j) || fix1(i, j);
	}
}

bool LineSolving::fix0(int i, int j) {
	if (S[i - 1] != 1)
		return fix(i - 1, j);
	else
		return false;
}

bool LineSolving::fix1(int i, int j) {
	int countone = 0;
	int shouldone = 0;

	int total = 0;

	for (int counter = 0; counter < j; counter++) {
		total += (d[counter] + 1);
	}

	if (j >= 1 && i >= (d[j - 1] + 1) && i >= total) {
		for (int counter = 0; counter < d[j - 1]; counter++) {
			if (S[i - 1 - counter] == 0) return false;
		}

		if (S[i - d[j - 1]] == 0) return false;

		if (S[i - d[j - 1] - 1] == 1) return false;

		for (int counter = 0; counter < i - (d[j - 1]); counter++) {
			if (S[counter] == 1) countone++;
		}

		for (int counter = 0; counter < (j - 1); counter++) {
			shouldone += d[counter];
		}

		if (countone > shouldone) return false;

		return (fix(i - d[j - 1] - 1, j - 1));
	} else {
		return false;
	}
}

// paint
void LineSolving::paint(int i, int j) {
	if (i == 0)
		return;
	else
		paintP(i, j);
}

void LineSolving::paintP(int i, int j) {
	if (fix0(i, j) && !fix1(i, j)) {
		paint0(i, j);
	} else if (!fix0(i, j) && fix1(i, j)) {
		paint1(i, j);
	} else if (fix0(i, j) && fix1(i, j)) {
		merge(i, j);
	} else {
		isConflict = true;
	}
}

void LineSolving::paint0(int i, int j) {
	S[i - 1] = 0;
	paint(i - 1, j);
}

void LineSolving::paint1(int i, int j) {
	int total = 0;

	for (int counter = 0; counter < j; counter++) {
		total += (d[counter] + 1);
	}

	// i:SIZE+1 j:store
	if (i >= total && j >= 0) {
		for (int counteri = 0; counteri < d[j - 1]; counteri++) {
			S[i - 1] = 1;
			i--;
		}
		S[i - 1] = 0;
		i--;

		paint(i, j - 1);
	} else {
		paint(0, j);
	}
}

// merge
void LineSolving::merge(int i, int j) {
	int s1[Len + 1];
	int s2[Len + 1];
	int temp[Len + 1];

	for (int counteri = 0; counteri < Len + 1; counteri++) {
		s1[counteri] = 2;
		s2[counteri] = 2;
		temp[counteri] = 2;
	}

	for (int counteri = 0; counteri < Len + 1; counteri++) {
		temp[counteri] = S[counteri];
	}
	paint0(i, j);
	// s1=S
	for (int counteri = 0; counteri < Len + 1; counteri++) {
		s1[counteri] = S[counteri];
	}

	// S=temp
	for (int counteri = 0; counteri < Len + 1; counteri++) {
		S[counteri] = temp[counteri];
	}
	paint1(i, j);
	// s2=S
	for (int counteri = 0; counteri < Len + 1; counteri++) {
		s2[counteri] = S[counteri];
	}

	mergeC(s1, s2);
}

void LineSolving::mergeC(int s[], int t[]) {
	int s1[Len + 1];
	int s2[Len + 1];

	for (int counteri = 0; counteri < Len + 1; counteri++) {
		s1[counteri] = s[counteri];
		s2[counteri] = t[counteri];
	}

	for (int i = 0; i < Len + 1; i++) {
		if (s1[i] == 1 && s2[i] == 1) {
			S[i] = 1;
		} else if (s1[i] == 0 && s2[i] == 0) {
			S[i] = 0;
		} else {
			S[i] = 2;
		}
	}
}

// init
void LineSolving::init_C() {
	for (int i = 0; i < 26; i++) {
		for (int j = 0; j < 26; j++) {
			C[i][j] = 2;
		}
	}
}

void LineSolving::init_rowANDcol() {
	for (int i = 0; i < Len; i++) {
		for (int j = 0; j < Len / 2 + 1; j++) {
			row[i][j] = 0;
		}
	}
	for (int i = 0; i < Len; i++) {
		for (int j = 0; j < Len / 2 + 1; j++) {
			col[i][j] = 0;
		}
	}
}

void LineSolving::init_count() {
	for (int i = 0; i < Len; i++) {
		row_count[i] = 0;
	}
	for (int i = 0; i < Len; i++) {
		col_count[i] = 0;
	}
}

void LineSolving::init_d() {
	for (int i = 0; i < Len / 2 + 1; i++) {
		d[i] = 0;
	}
}

void LineSolving::init_RowChange() {
	for (int i = 0; i < Len + 1; i++) {
		rowChange[i] = 0;
	}
}

void LineSolving::init_ColChange() {
	for (int i = 0; i < Len + 1; i++) {
		colChange[i] = 0;
	}
}
