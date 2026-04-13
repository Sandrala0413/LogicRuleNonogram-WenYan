#include "logicSolver.h"

#include <stdlib.h>

int shift = 0;
int finish[probLen]{};

Board LogicSolver::RLmost_init(int *data, Board b) {
	// 執行每一行
	for (int num = 0; num < probLen; num++) {
		// 獲取行
		int line[Len];
		b.getLine(line, num);          // 獲取每一行並存入line
		int dataShift = num * maxClue; // 行*10(10*10 nonogram)
		int j = data[dataShift];       // 提示數

		int totaClue = 0;
		for (int i = 0; i < j; i++) {
			totaClue += data[dataShift + i + 1];
		}
		totaClue = totaClue + j - 1; // 計算總提示數
		shift = Len - totaClue;      // 剩餘的空格或位置
		int point = shift;
		for (int i = 0; i < j; i++) { // 0~提示數
			if (shift < data[dataShift + i + 1]) {
				int paint = data[dataShift + i + 1] - shift; // 需要填充的空格數
				for (int p = 0; p < paint; p++) {
					// cau
					if (line[p + point] != 1) b.rule[0]++;

					line[p + point] = 1;
				}
			}
			point += data[dataShift + i + 1];
			point++;
		}
		b.recover(line, num); // 寫回
	}
	return b;
}

static int line[Len];
int left[Len], right[Len];

struct Pixel {
		int h = 0;
		int t = 24;
} l[14], r[14];

void LogicSolver::RLmost(int *data, int num) {
	// 初始化
	for (int i = 0; i < 25; i++) {
		left[i] = 2;
		right[i] = 2;
	}
	int dataShift = num * maxClue;
	int j = data[dataShift];

	int finish = 0, start = 0, k, currentClue = 0, end = 25;
	bool error = false;
	// 左到右
	while (finish != 1) {
		finish = 1;
		leftmost(data, dataShift, line, start, end, currentClue);

		for (int i = 0; i < 25; i++) {
			// 檢查每個位置是否符合條件
			if (line[i] == 1) {
				for (k = j - 1; k > 0; k--) {
					/*
					line[i]在提示之間
					**範例**
					提示 -> 1 2 3
					行 : x x x x x 1 x x x 1
					左 : 1 x 1 1 x x x 1 1 1 => 最終結果
					最終: 1 x x x 1 1 x 1 1 1
					*/
					if (l[k].h > i && l[k - 1].t < i) {
						finish = -1;
						break;
					}
				}

				/*
				檢查提示是否在line[i]之前
				**範例**
				提示 -> 1 2
				行 : x x x x x x x x 1 x
				左 : 1 x 1 1 x x x x x x => 最終結果
				最終: 1 x x x x x x 1 1 x
				*/
				if (l[j - 1].t < i) {
					finish = -1;
					k = j;
				}
				// 如果未完成，從start開始重新計算leftmost
				if (finish == -1) {
					start = l[k - 1].h + 1;
					currentClue = k - 1;
					break;
				}
			}
		}
	}
	// 將Pixel的範圍寫入left
	for (int i = 0; i < j; i++) {
		for (int k = l[i].h; k <= l[i].t; k++) {
			/*
			每個提示的範圍
			**範例**
			提示 -> 1 2
			行 : x x x x x x x x 1 x
			左 : 3 3 x x x x x 4 4 x
			*/
			left[k] = i + 3;
		}
	}
	finish = 0, currentClue = j - 1, start = 24, end = 0;
	// 右到左

	while (finish != 1) {
		finish = 1;
		rightmost(data, dataShift, line, start, end, currentClue);

		for (int i = 24; i >= 0; i--) {
			if (line[i] == 1) {
				for (k = 1; k < j; k++) {
					if (r[k].h > i && r[k - 1].t < i) {
						finish = -1;
						break;
					}
				}
				if (r[0].h > i) {
					finish = -1;
					k = 0;
				}
				if (finish == -1) {
					start = r[k].t - 1;
					currentClue = k;
					break;
				}
			}
		}
	}

	for (int i = 0; i < j; i++) {
		for (int k = r[i].h; k <= r[i].t; k++) {
			right[k] = i + 3;
		}
	}
}

void LogicSolver::leftmost(int data[], int dataShift, int line[], int start,
                           int end, int c) {
	int j = data[dataShift];
	// 每個提示的範圍
	for (int i = start; i < end, c < j; i++) {
		bool error = false;
		if (i - 1 >= 0 && line[i - 1] == 1 ||
		    i + data[dataShift + c + 1] < 25 &&
		        line[i + data[dataShift + c + 1]] == 1) {
			continue;
		}
		for (int k = i; k < i + data[dataShift + c + 1]; k++) {
			if (line[k] == 0) {
				error = true;
				break;
			}
		}
		if (!error) {
			// 設定每個提示的起點(h)和終點(t)
			l[c].h = i;
			l[c].t = i + data[dataShift + c + 1] - 1;
			i = l[c].t + 1;
			c++;
		}
	}
}
void LogicSolver::rightmost(int data[], int dataShift, int line[], int start,
                            int end, int c) {
	int j = data[dataShift];

	for (int i = start; i >= 0, c >= end; i--) {
		bool error = false;
		if (i + 1 < 25 && line[i + 1] == 1 ||
		    i - data[dataShift + c + 1] >= 0 &&
		        line[i - data[dataShift + c + 1]] == 1) {
			continue;
		}
		for (int k = i; k > i - data[dataShift + c + 1]; k--) {
			if (line[k] == 0) {
				error = true;
				break;
			}
		}
		if (!error) {
			r[c].h = i - data[dataShift + c + 1] + 1;
			r[c].t = i;
			i = r[c].h - 1;
			c--;
		}
	}
}

Board LogicSolver::logicRule(int *data, Board board) {
	for (int lineNum = 0; lineNum < 50; ++lineNum) {
		// printf("%d\n", lineNum);
		board.getLine(line, lineNum);

		int dataShift = lineNum * maxClue;
		int j = data[dataShift];

		RLmost(data, lineNum); // 計算左到右和右到左

		// 規則 2 4 5
		/*
		計算每個提示的範圍
		**範例**
		提示 -> 2 2
		行 : x x 1 x x x x 1 x x
		左 : x 3 3 x x x 4 4 x x
		右 : x x 3 3 x x x 4 4 x

		計算每個提示的起點和終點
		scope_head[0] = 1
		scope_tail[0] = 3
		scope_head[1] = 6
		scope_tail[1] = 8
		---------------------------------
		將範圍內的空格設為0
		最終: 0 x 1 x 0 0 x 1 x 0
		*/
		int scope_head[j], scope_tail[j], sh_cont[j], st_cont[j], cont = 0;
		int final[25];

		for (int i = 0; i < j; i++) {
			scope_head[i] = 0;
			scope_tail[i] = 0;
			sh_cont[i] = 0;
			st_cont[i] = 0;
		}
		for (int i = 0; i < 25; i++) {
			final[i] = 0;
		}

		// 找到每個提示的範圍
		for (int i = 0; i < 25; i++) {
			if (left[i] > 2 && !sh_cont[left[i] - 3]) {
				scope_head[left[i] - 3] = i;
				sh_cont[left[i] - 3] = 1;
			}
			if (right[25 - i - 1] > 2 && !st_cont[right[25 - i - 1] - 3]) {
				scope_tail[right[25 - i - 1] - 3] = 25 - i - 1;
				st_cont[right[25 - i - 1] - 3] = 1;
			}
		}
		int this_clue, cont_t = 0, cont_h = 0;

		for (int i = 0; i < j; i++) {
			this_clue = data[dataShift + i + 1];
			for (int k = scope_head[i]; k <= scope_tail[i] - this_clue + 1;
			     k++) {
				cont = 0, cont_t = 0, cont_h = 0;
				for (int z = 0; z < this_clue; z++) {
					if (line[k + z] == 0) {
						cont = 1;
						break;
					}
				}
				if (k + this_clue < 25 && line[k + this_clue] == 1) {
					cont_t = 1;
				}
				if (k - 1 >= 0 && line[k - 1] == 1) {
					cont_h = 1;
				}
				if (!cont && !cont_t && !cont_h) {
					for (int z = 0; z < this_clue; z++) {
						final[k + z] = 1;
					}
				}
			}
		}

		for (int i = 0; i < 25; i++) {
			if (line[i] == 2 && final[i] == 0) {
				// cau
				if (line[i] != 0) board.rule[2]++;
				line[i] = 0;
			}
		}

		// 規則1_5
		/*
		計算每個提示的範圍
		**範例**
		提示 -> 3 4
		行 : x x x 0 x 1 x x x x x x x
		左 : 3 3 3 0 4 4 4 4 x x x x x
		右 : x x x 0 x 3 3 3 x 4 4 4 4

		計算提示的範圍
		hPSeg_head[0] = 5
		hPSeg_tail[0] = 5
		hPSeg_len[0] = 1

		將範圍內的空格設為1
		(如果範圍內有0，則設為0)
		最終: x x x 0 1 1 1 0 x x x x x
		最終: x x x 0 0 1 1 0 x x x x x
		最終: x x x 0 0 1 1 0 0 x x x x
		最終: x x x 0 0 1 1 0 0 x x x x
		---------------------------------
		將範圍內的空格設為1
		最終: x x x 0 x 1 1 x x x x x x
		*/
		int hPSeg = 0;
		int hPSeg_head[Len / 2];
		int hPSeg_tail[Len / 2];
		int hPSeg_len[Len / 2];

		// 初始化陣列
		for (int i = 0; i < Len / 2; i++) {
			hPSeg_head[i] = 0;
			hPSeg_tail[i] = 0;
			hPSeg_len[i] = 0;
		}
		cont = 0;
		for (int i = 0; i < 25; i++) {
			if (line[i] == 1 && !cont) {
				hPSeg_head[hPSeg] = i;
				cont = 1;
			} else if (line[i] != 1 && cont) {
				hPSeg_tail[hPSeg] = i - 1;
				hPSeg_len[hPSeg] = i - hPSeg_head[hPSeg];
				hPSeg++;
				cont = 0;
			} else if (i + 1 == 25 && cont) {
				hPSeg_tail[hPSeg] = i;
				hPSeg_len[hPSeg] = i - hPSeg_head[hPSeg] + 1;
				hPSeg++;
				cont = 0;
			}
		}

		for (int i = 0; i < Len; i++) {
			final[i] = 2;
		}

		int h = 0, t = 0;
		for (int i = 0; i < hPSeg; i++) {
			for (int k = 0; k < j; k++) {
				this_clue = data[dataShift + k + 1];
				if (scope_head[k] <= hPSeg_head[i] &&
				    scope_tail[k] >= hPSeg_tail[i]) {
					if (scope_tail[k] - this_clue + 1 >= scope_head[k]) {
						h = scope_tail[k] - this_clue + 1;
					} else {
						h = scope_head[k];
					}
					if (scope_head[k] + this_clue - 1 <= scope_tail[k]) {
						t = scope_head[k] + this_clue - 1;
					} else {
						t = scope_tail[k];
					}
					for (int z = h; z <= t - this_clue + 1; z++) {
						cont = false;
						for (int zz = z; zz < z + this_clue; zz++) {
							if (line[zz] == 0) cont = true;
						}
						if (!cont) {
							final[z - 1] = 0;
							final[z + this_clue] = 0;
							for (int zz = z; zz < z + this_clue; zz++) {
								if (final != 0) final[zz] = 1;
							}
						}
					}
				}
			}
		}

		// 合併
		for (int i = 0; i < Len; i++) {
			if (line[i] == 2 && final[i] == 1) {
				line[i] = 1;
				board.rule[7]++;
				// num_s=1;
			}
		}

		for (int i = 0; i < Len; i++) {
			final[i] = 2;
		}

		// 規則 2 4 5的合併(檢查前後提示的範圍)
		// printf("lineNum = %d\n", lineNum);
		for (int i = 0; i < hPSeg; i++) {
			if (right[hPSeg_head[i]] != left[hPSeg_head[i]]) {
				int dh = right[hPSeg_head[i]] - 3, dt = left[hPSeg_head[i]] - 3;
				if (dt - dh == 1 &&
				    (dh > 0 && l[dh - 1].h == r[dh - 1].h || dh == 0)) {
					Pixel ll[2];
					for (int k = l[dh].h; k <= r[dh].h; k++) {
						if ((k - 1 >= 0 && line[k - 1] == 1) ||
						    (k + data[dataShift + dh + 1] < 25 &&
						     line[k + data[dataShift + dh + 1]] == 1)) {
							continue;
						}
						for (int m = l[dt].h; m <= r[dt].h; m++) {
							bool error = false;
							if ((m - 1 >= 0 && line[m - 1] == 1) ||
							    (m + data[dataShift + dt + 1] < 25 &&
							     line[m + data[dataShift + dt + 1]] == 1) ||
							    (k + data[dataShift + dh + 1] == m) ||
							    (hPSeg_tail[i] < k ||
							     (hPSeg_head[i] >=
							          k + data[dataShift + dh + 1] &&
							      hPSeg_tail[i] < m) ||
							     hPSeg_head[i] >=
							         m + data[dataShift + dt + 1])) {
								continue;
							}
							for (int d = k; d < k + data[dataShift + dh + 1];
							     d++) {
								if (line[d] == 0) {
									error = true;
									break;
								}
							}
							for (int d = m; d < m + data[dataShift + dt + 1];
							     d++) {
								if (line[d] == 0) {
									error = true;
									break;
								}
							}
							if (!error) {
								for (int d = k;
								     d < k + data[dataShift + dh + 1]; d++) {
									final[d] = 1;
								}
								for (int d = m;
								     d < m + data[dataShift + dt + 1]; d++) {
									final[d] = 1;
								}
							}
						}
					}

					for (int k = l[dh].h; k <= r[dh].t; k++) {
						/*
						printf("k = %d\n", k);
						printf("line[%d] = %d, final[%d] = %d\n", k, line[k], k,
						final[k]);
						*/
						if (line[k] == 2 && final[k] == 2) {
							line[k] = 0;
							// cau
							board.rule[2]++;
						}
					}
				}
			}
		}

		// 規則1
		/*
		每個提示的範圍
		**範例**
		提示 -> 3 4
		行 : x 1 x x x x x x 1 x
		左 : 3 3 3 x x 4 4 4 4 x
		右 : x 3 3 3 x x 4 4 4 4
		最終: x 1 1 x x x 1 1 1 x
		*/
		for (int i = 0; i < 25; i++) {
			if (left[i] == right[i] && left[i] > 2) {
				// cau
				if (line[i] != 1) board.rule[1]++;
				line[i] = 1;
			}
		}

		// 規則3
		/*
		計算每個段落的範圍
		**範例**
		提示 -> 2 4
		行 : x x 0 1 x x x x x x
		左 : 3 3 x 4 4 4 4 x x x
		右 : x x x 3 3 x 4 4 4 4

		計算每個段落的範圍
		differ[0] = 2 //01 段落的開始
		seg_place[0] = 3
		seg_len[0] = 2

		計算最小提示
		min_clue = 2
		---------------------------
		最終: x x 0 1 1 x x x x x
		*/
		int seg_len[j + 1];
		int seg_place[j + 1];
		int segment = 0;
		int differ[j + 1];
		for (int i = 0; i < j + 1; i++) {
			seg_len[i] = 0;
			seg_place[i] = 0;
			differ[i] = 0;
		}
		cont = 0;
		// 計算每個段落的範圍
		for (int i = 1; i < 24; i++) {
			if (line[i] == 0) {
				if (line[i - 1] == 1 && cont == 0) {
					differ[segment] = 1; // 10 段落的開始
					for (int k = i; k > 0; k--) {
						if (line[k - 1] != 1) {
							seg_place[segment] = k;
							break;
						} else if (k == 1) {
							seg_place[segment] = 0;
						}
					}
					seg_len[segment] = i - seg_place[segment];
					segment++;
				}
				if (line[i + 1] == 1) {
					cont = 1;
					differ[segment] = 2; // 01 段落的開始
					seg_place[segment] = i + 1;
					for (int k = i; k < 24; k++) {
						if (line[k + 1] != 1) {
							seg_len[segment] = k - seg_place[segment] + 1;
							break;
						} else if (k == 23) {
							seg_len[segment] = 25 - seg_place[segment];
							break;
						}
					}
					segment++;
				}
			} else if (line[i] == 2 && cont == 1) {
				cont = 0;
			}
		}
		// 計算每個段落的範圍並確定最小提示
		for (int i = 0; i < segment; i++) {
			int min_clue = 24, head = 0, tail = 0;
			if (differ[i] == 1) { // 10
				for (int k = right[seg_place[i]] - 3;
				     k <= left[seg_place[i]] - 3; k++) {
					// printf("lineNum1 = %d, min_clue = %d,
					// ls.clue[lineNum].num[k] = %d\n", lineNum, min_clue,
					// ls.clue[lineNum].num[k]);
					if (data[dataShift + k + 1] < min_clue) {
						min_clue = data[dataShift + k + 1];
					}
				}
				tail = seg_place[i] + seg_len[i] - 1;
				head = tail - min_clue + 1;
				cont = 0;
				for (int k = tail; k >= head; k--) {
					if (line[k] == 0) {
						cont = 1;
						break;
					}
				}
				if (cont == 0) {
					for (int k = head; k <= tail; k++) {
						// cau
						if (line[k] != 1) board.rule[3]++;
						line[k] = 1;
					}
				}
			} else if (differ[i] == 2) { // 01
				for (int k = right[seg_place[i]] - 3;
				     k <= left[seg_place[i]] - 3; k++) {
					if (data[dataShift + k + 1] < min_clue) {
						min_clue = data[dataShift + k + 1];
					}
				}
				head = seg_place[i];
				tail = seg_place[i] + min_clue - 1;
				cont = 0;
				for (int k = head; k <= tail; k++) {
					if (line[k] == 0) {
						cont = 1;
						break;
					}
				}
				if (cont == 0) {
					for (int k = head; k <= tail; k++) {
						// cau
						if (line[k] != 1) board.rule[3]++;
						line[k] = 1;
					}
				}
			}
		}

		// EXTRA_PLUS
		/*
		檢查額外的規則
		**範例**
		提示 -> 3 1 1
		行 : x x x 0 1 x x x x 0 1
		左 : 3 3 3 x 4 x x x x x 5
		右 : x x x x 3 3 3 x 4 x 5

		計算提示的範圍
		dh = 0
		dt = 1

		檢查dh和dt之間的範圍，並確定dh到dt之間的空格
		檢查dt是否在範圍內，並確定下一個位置是否固定
		-----------------------------
		將段落內的空格設為1，並確定dh到dt之間的範圍
		       x x x 0 1 1 1 x x 0 1
		最終結果
		final: x x x 0 1 x x 0 x 0 1
		*/
		int stop = 0;
		for (int i = segment - 1; i >= 0; i--) {
			if (differ[i] == 2) {
				// 檢查是否符合條件
				int dh = right[seg_place[i]] - 3, dt = left[seg_place[i]] - 3;
				if (dt - dh == 1 &&
				    data[dataShift + dt + 1] <= data[dataShift + dh + 1] &&
				    seg_len[i] != data[dataShift + dh + 1]) {
					// 檢查dt是否在範圍內，並確定下一個位置是否固定
					if (dt == j - 1 ||
					    (dt != j - 1 && r[dt + 1].h == l[dt + 1].h)) {
						// cau
						if (line[seg_place[i] + data[dataShift + dh + 1]] != 0)
							board.rule[6]++;
						line[seg_place[i] + data[dataShift + dh + 1]] = 0;
					}
				}
			}
		}
		stop = 0;
		for (int i = 0; i < segment; i++) {
			if (differ[i] == 1) {
				// 檢查是否符合條件
				int dh = right[seg_place[i]] - 3, dt = left[seg_place[i]] - 3;
				// 檢查dt是否在範圍內，並確定下一個位置是否固定
				if (dt - dh == 1 &&
				    data[dataShift + dt + 1] > data[dataShift + dh + 1] &&
				    seg_len[i] != data[dataShift + dt + 1]) {
					if (dh == 0 || (dh != 0 && r[dh - 1].h == l[dh - 1].h)) {
						// cau
						if (line[seg_place[i] + seg_len[i] -
						         data[dataShift + dt + 1] - 1] != 0)
							board.rule[6]++;
						line[seg_place[i] + seg_len[i] -
						     data[dataShift + dt + 1] - 1] = 0;
					}
				}
			}
		}

		board.recover(line, lineNum);
	}
	return board;
}
