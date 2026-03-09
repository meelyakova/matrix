#include "matrix.h"
#include "fieldinfo.h"
#include "tests.h"
#include <stdio.h>
#include <math.h>

static int double_equal(double a, double b)
{
    return fabs(a - b) < 1e-9;
}

// Addition

static int test_add_int()
{
    Matrix *a = MatrixCreate(2, GetIntFieldInfo());
    Matrix *b = MatrixCreate(2, GetIntFieldInfo());

    int v;
    v = 1;
    MatrixSet(a, 0, 0, &v);
    v = 2;
    MatrixSet(b, 0, 0, &v);

    Matrix *c = MatrixAdd(a, b);
    int result = *(int *)MatrixGet(c, 0, 0);

    MatrixDestroy(a);
    MatrixDestroy(b);
    MatrixDestroy(c);

    return result == 3;
}

static int test_add_double()
{
    Matrix *a = MatrixCreate(2, GetDoubleFieldInfo());
    Matrix *b = MatrixCreate(2, GetDoubleFieldInfo());

    double v;

    v = 1.5;
    MatrixSet(a, 0, 0, &v);
    v = 2.5;
    MatrixSet(b, 0, 0, &v);

    Matrix *c = MatrixAdd(a, b);
    double result = *(double *)MatrixGet(c, 0, 0);

    MatrixDestroy(a);
    MatrixDestroy(b);
    MatrixDestroy(c);

    return double_equal(result, 4.0);
}

// Multiplication

static int test_mul_int()
{
    Matrix *a = MatrixCreate(2, GetIntFieldInfo());
    Matrix *b = MatrixCreate(2, GetIntFieldInfo());

    int v;

    v = 2;
    MatrixSet(a, 0, 0, &v);
    v = 3;
    MatrixSet(b, 0, 0, &v);

    Matrix *c = MatrixMultiply(a, b);
    int result = *(int *)MatrixGet(c, 0, 0);

    MatrixDestroy(a);
    MatrixDestroy(b);
    MatrixDestroy(c);

    return result == 6;
}

static int test_mul_double()
{
    Matrix *a = MatrixCreate(2, GetDoubleFieldInfo());
    Matrix *b = MatrixCreate(2, GetDoubleFieldInfo());

    double v;

    v = 2.0;
    MatrixSet(a, 0, 0, &v);
    v = 3.0;
    MatrixSet(b, 0, 0, &v);

    Matrix *c = MatrixMultiply(a, b);
    double result = *(double *)MatrixGet(c, 0, 0);

    MatrixDestroy(a);
    MatrixDestroy(b);
    MatrixDestroy(c);

    return double_equal(result, 6.0);
}

// Multiplication by a scalar

static int test_scalar_int()
{
    Matrix *m = MatrixCreate(2, GetIntFieldInfo());

    int v;

    v = 2;
    MatrixSet(m, 0, 0, &v);
    v = 3;
    MatrixSet(m, 0, 1, &v);

    int scalar = 5;

    MatrixScalarMultiply(m, &scalar);

    int r1 = *(int *)MatrixGet(m, 0, 0);
    int r2 = *(int *)MatrixGet(m, 0, 1);

    MatrixDestroy(m);

    return (r1 == 10) && (r2 == 15);
}

static int test_scalar_double()
{
    Matrix *m = MatrixCreate(2, GetDoubleFieldInfo());

    double v;

    v = 1.5;
    MatrixSet(m, 0, 0, &v);
    v = 2.0;
    MatrixSet(m, 0, 1, &v);

    double scalar = 2.0;

    MatrixScalarMultiply(m, &scalar);

    double r1 = *(double *)MatrixGet(m, 0, 0);
    double r2 = *(double *)MatrixGet(m, 0, 1);

    MatrixDestroy(m);

    return double_equal(r1, 3.0) && double_equal(r2, 4.0);
}

// Linear Combination

static int test_row_combination_int()
{
    Matrix *m = MatrixCreate(2, GetIntFieldInfo());

    int v;

    v = 1;
    MatrixSet(m, 0, 0, &v);
    v = 2;
    MatrixSet(m, 1, 0, &v);

    int alpha = 3;

    Matrix *resultMatrix = MatrixAddLinearCombination(m, 1, 0, &alpha);

    int result = *(int *)MatrixGet(resultMatrix, 1, 0);

    MatrixDestroy(m);
    MatrixDestroy(resultMatrix);

    return result == 5;
}

static int test_row_combination_double()
{
    Matrix *m = MatrixCreate(2, GetDoubleFieldInfo());

    double v;

    v = 1.5;
    MatrixSet(m, 0, 0, &v);
    v = 2.0;
    MatrixSet(m, 1, 0, &v);

    double alpha = 2.0;

    Matrix *resultMatrix = MatrixAddLinearCombination(m, 1, 0, &alpha);
    double result = *(double *)MatrixGet(resultMatrix, 1, 0);

    MatrixDestroy(m);
    MatrixDestroy(resultMatrix);

    return double_equal(result, 5.0);
}

// Running Tests

void RunAllTests()
{
    int passed = 0;
    int total = 8;

    if (test_add_int())
        passed++;
    else
        printf("test_add_int failed\n");
    if (test_add_double())
        passed++;
    else
        printf("test_add_double failed\n");
    if (test_mul_int())
        passed++;
    else
        printf("test_mul_int failed\n");
    if (test_mul_double())
        passed++;
    else
        printf("test_mul_double failed\n");
    if (test_scalar_int())
        passed++;
    else
        printf("test_scalar_int failed\n");
    if (test_scalar_double())
        passed++;
    else
        printf("test_scalar_double failed\n");
    if (test_row_combination_int())
        passed++;
    else
        printf("test_row_combination_int failed\n");
    if (test_row_combination_double())
        passed++;
    else
        printf("test_row_combination_double failed\n");

    printf("\nПройдено %d из %d тестов\n", passed, total);
}
