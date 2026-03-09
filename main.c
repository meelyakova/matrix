#include <stdio.h>
#include <stdlib.h>
#include "matrix.h"
#include "fieldinfo.h"
#include "tests.h"

void FillMatrix(Matrix *m)
{
    int n = m->size;

    printf("Введите элементы матрицы (%dx%d):\n", n, n);

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            void *temporary = malloc(m->type->size);

            if (m->type == GetIntFieldInfo())
            {
                scanf("%d", (int *)temporary);
            }
            else
            {
                scanf("%lf", (double *)temporary);
            }

            MatrixSet(m, i, j, temporary);
            free(temporary);
        }
    }
}

int main()
{
    int typeChoice;
    int size;
    int mode;

    printf("Выберите режим:\n");
    printf("1 - Запустить тесты\n");
    printf("2 - Работа с матрицей\n");
    scanf("%d", &mode);

    if (mode == 1)
    {
        RunAllTests();
        return 0;
    }
    else
    {

        printf("Выберите тип элементов матрицы:\n");
        printf("1 - int\n");
        printf("2 - double\n");
        scanf("%d", &typeChoice);

        FieldInfo *type = NULL;

        if (typeChoice == 1)
        {
            type = GetIntFieldInfo();
        }
        else
        {
            type = GetDoubleFieldInfo();
        }
        printf("Введите размер матрицы: ");
        scanf("%d", &size);

        int operation;

        printf("\nВыберите операцию:\n");
        printf("1 - Сложение матриц\n");
        printf("2 - Умножение матриц\n");
        printf("3 - Умножение на скаляр\n");
        printf("4 - Прибавление к строке линейной комбинации других строк\n");
        scanf("%d", &operation);

        if (operation == 1)
        {
            Matrix *A = MatrixCreate(size, type);
            Matrix *B = MatrixCreate(size, type);

            FillMatrix(A);
            FillMatrix(B);

            Matrix *C = MatrixAdd(A, B);

            printf("\nРезультат:\n");
            MatrixPrint(C);

            MatrixDestroy(A);
            MatrixDestroy(B);
            MatrixDestroy(C);
        }
        else if (operation == 2)
        {
            Matrix *A = MatrixCreate(size, type);
            Matrix *B = MatrixCreate(size, type);

            FillMatrix(A);
            FillMatrix(B);

            Matrix *C = MatrixMultiply(A, B);

            printf("\nРезультат:\n");
            MatrixPrint(C);

            MatrixDestroy(A);
            MatrixDestroy(B);
            MatrixDestroy(C);
        }
        else if (operation == 3)
        {
            Matrix *A = MatrixCreate(size, type);
            FillMatrix(A);

            void *scalar = malloc(type->size);

            printf("Введите скаляр: ");

            if (type == GetIntFieldInfo())
            {
                scanf("%d", (int *)scalar);
            }
            else
            {
                scanf("%lf", (double *)scalar);
            }

            MatrixScalarMultiply(A, scalar);

            printf("\nРезультат:\n");
            MatrixPrint(A);

            free(scalar);
            MatrixDestroy(A);
        }
        else if (operation == 4)
        {
            Matrix *A = MatrixCreate(size, type);
            FillMatrix(A);

            int targetRow, sourseRow;

            printf("Введите идекс строки, к которой прибавляем (0-%d):  ", size - 1);
            scanf("%d", &targetRow);

            printf("Введите индекс строки, лк которой будем прибавлять (0-%d): ", size - 1);
            scanf("%d", &sourseRow);

            void *alpha = malloc(type->size);

            printf("Введите коэффициент: ");

            if (type == GetIntFieldInfo())
            {
                scanf("%d", (int *)alpha);
            }
            else
            {
                scanf("%lf", (double *)alpha);
            }

            Matrix *C = MatrixAddLinearCombination(A, targetRow, sourseRow, alpha);

            printf("\nРезультат:\n");
            MatrixPrint(C);

            free(alpha);
            MatrixDestroy(A);
            MatrixDestroy(C);
        }
    }
    return 0;
}