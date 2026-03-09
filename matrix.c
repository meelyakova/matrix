#include <stdio.h>
#include <stdlib.h>
#include "matrix.h"

Matrix *MatrixCreate(int size, const FieldInfo *type)
{
    if (size <= 0 || type == NULL)
    {
        return NULL;
    }
    Matrix *m = (Matrix *)malloc(sizeof(Matrix));
    if (m == NULL)
    {
        return NULL;
    }

    m->size = size;
    m->type = type;

    m->data = malloc(size * size * type->size);
    if (m->data == NULL)
    {
        free(m);
        return NULL;
    }
    return m;
}

void MatrixDestroy(Matrix *m)
{
    if (m == NULL)
    {
        return;
    }
    if (m->data != NULL)
    {
        free(m->data);
    }
    free(m);
}

void MatrixSet(Matrix *m, int row, int col, void *value)
{
    if (m == NULL || value == NULL)
    {
        return;
    }
    if (row < 0 || row >= m->size || col < 0 || col >= m->size)
    {
        return;
    }

    char *base = (char *)m->data;
    int index = row * m->size + col;

    void *destination = base + index * m->type->size;

    for (size_t i = 0; i < m->type->size; i++)
    {
        ((char *)destination)[i] = ((char *)value)[i];
    }
}

void *MatrixGet(Matrix *m, int row, int col)
{
    if (m == NULL)
    {
        return NULL;
    }
    if (row < 0 || row >= m->size || col < 0 || col >= m->size)
    {
        return NULL;
    }

    char *base = (char *)m->data;
    int index = row * m->size + col;

    return base + index * m->type->size;
}

void MatrixPrint(Matrix *m)
{
    if (m == NULL)
    {
        return;
    }
    for (int i = 0; i < m->size; i++)
    {
        for (int j = 0; j < m->size; j++)
        {
            void *element = MatrixGet(m, i, j);
            m->type->print(element);
        }
        printf("\n");
    }
}

///////

Matrix *MatrixAdd(Matrix *a, Matrix *b)
{
    if (a == NULL || b == NULL)
    {
        return NULL;
    }
    if (a->size != b->size)
    {
        return NULL;
    }
    if (a->type != b->type)
    {
        return NULL;
    }
    Matrix *result = MatrixCreate(a->size, a->type);
    if (result == NULL)
    {
        return NULL;
    }

    for (int i = 0; i < a->size; i++)
    {
        for (int j = 0; j < a->size; j++)
        {
            void *elementA = MatrixGet(a, i, j);
            void *elementB = MatrixGet(b, i, j);

            void *temporary = malloc(a->type->size);
            if (temporary == NULL)
            {
                MatrixDestroy(result);
                return NULL;
            }

            a->type->add(elementA, elementB, temporary);
            MatrixSet(result, i, j, temporary);

            free(temporary);
        }
    }
    return result;
}

Matrix *MatrixMultiply(Matrix *a, Matrix *b)
{
    if (a == NULL || b == NULL)
    {
        return NULL;
    }
    if (a->size != b->size)
    {
        return NULL;
    }
    if (a->type != b->type)
    {
        return NULL;
    }

    int n = a->size;

    Matrix *result = MatrixCreate(n, a->type);
    if (result == NULL)
    {
        return NULL;
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            void *sum = malloc(a->type->size);
            if (sum == NULL)
            {
                MatrixDestroy(result);
                return NULL;
            }

            for (size_t s = 0; s < a->type->size; s++)
            {
                ((char *)sum)[s] = 0;
            }
            for (int k = 0; k < n; k++)
            {
                void *elementA = MatrixGet(a, i, k);
                void *elementB = MatrixGet(b, k, j);

                void *product = malloc(a->type->size);
                if (product == NULL)
                {
                    free(sum);
                    MatrixDestroy(result);
                    return NULL;
                }

                a->type->mul(elementA, elementB, product);

                void *newSum = malloc(a->type->size);
                if (newSum == NULL)
                {
                    free(product);
                    free(sum);
                    MatrixDestroy(result);
                    return NULL;
                }

                a->type->add(sum, product, newSum);

                free(sum);
                free(product);

                sum = newSum;
            }

            MatrixSet(result, i, j, sum);
            free(sum);
        }
    }
    return result;
}

void MatrixScalarMultiply(Matrix *m, void *scalar)
{
    if (m == NULL || scalar == NULL)
    {
        return;
    }
    int n = m->size;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            void *element = MatrixGet(m, i, j);

            void *temporary = malloc(m->type->size);
            if (temporary == NULL)
            {
                return;
            }

            m->type->scalar_mul(element, scalar, temporary);
            MatrixSet(m, i, j, temporary);
            free(temporary);
        }
    }
}

Matrix *MatrixAddLinearCombination(Matrix *m, int targetRow, int sourseRow, void *alpha)
{
    if (m == NULL || alpha == NULL)
    {
        return NULL;
    }
    if (targetRow < 0 || targetRow >= m->size)
    {
        return NULL;
    }
    if (sourseRow < 0 || sourseRow >= m->size)
    {
        return NULL;
    }
    if (targetRow == sourseRow)
    {
        return NULL;
    }
    int n = m->size;

    Matrix *result = MatrixCreate(n, m->type);
    if (result == NULL)
    {
        return NULL;
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            void *element = MatrixGet(m, i, j);
            MatrixSet(result, i, j, element);
        }
    }

    for (int j = 0; j < n; j++)
    {
        void *targetElement = MatrixGet(result, targetRow, j);
        void *sourseElement = MatrixGet(m, sourseRow, j);

        void *product = malloc(m->type->size);
        void *newValue = malloc(m->type->size);

        if (product == NULL || newValue == NULL)
        {
            if (product)
                free(product);
            if (newValue)
                free(newValue);
            MatrixDestroy(result);
            return NULL;
        }

        m->type->scalar_mul(sourseElement, alpha, product);
        m->type->add(targetElement, product, newValue);
        MatrixSet(result, targetRow, j, newValue);

        free(product);
        free(newValue);
    }

    return result;
}