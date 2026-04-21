#include <stdio.h>
#include <stdlib.h>
#include "sparseMatrix.h"

// 생성
sparseMatrix* createSparseMatrix(int rows, int cols) {
    sparseMatrix* sm = (sparseMatrix*)malloc(sizeof(sparseMatrix));
    sm->rows = rows;
    sm->cols = cols;
    sm->list = createArrayList(20);  // 최대 20개
    return sm;
}

// 삽입
void insertSparseMatrix(sparseMatrix* sm, int row, int col, int value) {
    elementSM e;
    e.row = row;
    e.col = col;
    e.value = value;

    insertArrayList(sm->list, sm->list->size, *(int*)&e);
    // 기존 arrayList가 int 기반이라 강제 캐스팅 사용
}

// 출력
void printSparseMatrix(sparseMatrix* sm) {
    printf("\n(row, col, value)\n");

    for (int i = 0; i < sm->list->size; i++) {
        elementSM e = *(elementSM*)&sm->list->data[i];
        printf("(%d, %d, %d)\n", e.row, e.col, e.value);
    }
}

// 전치행렬
sparseMatrix* transposeSparseMatrix(sparseMatrix* sm, int* moveCount) {
    sparseMatrix* result = createSparseMatrix(sm->cols, sm->rows);
    *moveCount = 0;

    for (int c = 0; c < sm->cols; c++) {
        for (int i = 0; i < sm->list->size; i++) {

            elementSM e = *(elementSM*)&sm->list->data[i];

            if (e.col == c) {
                insertSparseMatrix(result, e.col, e.row, e.value);
                (*moveCount)++;
            }
        }
    }
    return result;
}

// 메모리 해제
void destroySparseMatrix(sparseMatrix* sm) {
    destroyArrayList(sm->list);
    free(sm);
}