#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "sparseMatrix.h"

int main() {
    srand((unsigned)time(NULL));

    sparseMatrix* sm = createSparseMatrix(10, 10);

    // 희소행렬 초기화 (20개)
    for (int i = 0; i < 20; i++) {
        int r = rand() % 10;
        int c = rand() % 10;
        int v = rand() % 100 + 1;

        insertSparseMatrix(sm, r, c, v);
    }

    printf("원본 희소행렬:\n");
    printSparseMatrix(sm);

    int moveCount;
    sparseMatrix* trans = transposeSparseMatrix(sm, &moveCount);

    printf("\n전치행렬:\n");
    printSparseMatrix(trans);

    printf("\n데이터 이동 횟수: %d\n", moveCount);

    destroySparseMatrix(sm);
    destroySparseMatrix(trans);

    return 0;
}