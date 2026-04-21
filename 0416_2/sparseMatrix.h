#ifndef SPARSE_MATRIX_H
#define SPARSE_MATRIX_H

#include "arrayList.h"

typedef struct {
    int row;
    int col;
    int value;
} elementSM;

typedef struct {
    int rows;
    int cols;
    arrayList* list;   // 기존 arrayList 사용
} sparseMatrix;

// 함수
sparseMatrix* createSparseMatrix(int rows, int cols);
void insertSparseMatrix(sparseMatrix* sm, int row, int col, int value);
void printSparseMatrix(sparseMatrix* sm);
sparseMatrix* transposeSparseMatrix(sparseMatrix* sm, int* moveCount);
void destroySparseMatrix(sparseMatrix* sm);

#endif