#ifndef MATRIX_H
#define MATRIX_H

#include "fieldinfo.h"

typedef struct
{
    int size;
    void *data;
    const FieldInfo *type;
} Matrix;

Matrix *MatrixCreate(int size, const FieldInfo *type);
void MatrixDestroy(Matrix *m);

void MatrixSet(Matrix *m, int row, int col, void *value);
void *MatrixGet(Matrix *m, int row, int col);

Matrix *MatrixAdd(Matrix *a, Matrix *b);
Matrix *MatrixMultiply(Matrix *a, Matrix *b);
void MatrixScalarMultiply(Matrix *m, void *scalar);
Matrix *MatrixAddLinearCombination(Matrix *m, int targetRow, int sourseRow, void *alpha);

void MatrixPrint(Matrix *m);

#endif
