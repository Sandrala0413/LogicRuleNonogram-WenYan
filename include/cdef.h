#ifndef CDEF_H
#define CDEF_H

// Number of Problem

// 25 x 25

#define totaNum 1000
#define Len 25         // 5
#define probLen 50     // 25 * 2, 5 * 2
#define maxClue 14     // 25/2 + 1 + 1( total of the line ), 4
#define probMaxLen 700 // probLen * maxClue, 40

// 10 x 10
/*
#define totaNum 1
#define Len 10
#define probLen 20
#define maxClue 6 // 25/2 + 1 + 1( total of the line ), 4
#define probMaxLen 120
*/

// 5 x 5
/*
#define totaNum 1
#define Len 5
#define probLen 10 // 25 * 2, 5 * 2
#define maxClue 4 // 25/2 + 1 + 1( total of the line ), 4
#define probMaxLen 40 // probLen * maxClue, 40
*/

// File Name
// #define INPUT_FILE_NAME "one_question_25.txt"
#define INPUT_FILE_NAME "TCGA2020.txt"

// True of False
#define CONFLICT 0
#define CORRECT 1

#endif
