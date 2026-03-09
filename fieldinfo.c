#include <stdio.h>
#include <stdlib.h>
#include "fieldinfo.h"

// int
static void IntAdd(void *a, void *b, void *result)
{
    *(int *)result = *(int *)a + *(int *)b;
}

static void IntMul(void *a, void *b, void *result)
{
    *(int *)result = *(int *)a * *(int *)b;
}

static void IntScalarMul(void *a, void *scalar, void *result)
{
    *(int *)result = *(int *)a * *(int *)scalar;
}

static void IntPrint(void *a)
{
    printf("%d ", *(int *)a);
}

// double
static void DoubleAdd(void *a, void *b, void *result)
{
    *(double *)result = *(double *)a + *(double *)b;
}

static void DoubleMul(void *a, void *b, void *result)
{
    *(double *)result = *(double *)a * *(double *)b;
}

static void DoubleScalarMul(void *a, void *scalar, void *result)
{
    *(double *)result = *(double *)a * *(double *)scalar;
}

static void DoublePrint(void *a)
{
    printf("%.2lf ", *(double *)a);
}

static const FieldInfo INT_FIELD = {
    .size = sizeof(int),
    .add = IntAdd,
    .mul = IntMul,
    .scalar_mul = IntScalarMul,
    .print = IntPrint};

static const FieldInfo DOUBLE_FIELD = {
    .size = sizeof(double),
    .add = DoubleAdd,
    .mul = DoubleMul,
    .scalar_mul = DoubleScalarMul,
    .print = DoublePrint};

const FieldInfo *GetIntFieldInfo()
{
    return &INT_FIELD;
}

const FieldInfo *GetDoubleFieldInfo()
{
    return &DOUBLE_FIELD;
}
