#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

#define MAX 10

void print_matrix(int A[MAX][MAX], int m, int n)
{
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
            printf("%5d", A[i][j]);
        printf("\n");
    }
}

void shaker_sort(int A[MAX][MAX], int m, int col, int* cmp, int* swp)
{
    int l = 1;
    int r = m - 1;
    int k = m - 1;
    int temp;

    while (l <= r)
    {
        // знизу вгору: більші елементи спливають нагору
        for (int i = r; i >= l; i--)
        {
            (*cmp)++;
            if (A[i - 1][col] < A[i][col])
            {
                temp = A[i - 1][col];
                A[i - 1][col] = A[i][col];
                A[i][col] = temp;
                (*swp)++;
                k = i;
            }
        }
        // вище останньої перестановки все вже на місці
        l = k + 1;

        // згори вниз: менші елементи йдуть донизу
        for (int i = l; i <= r; i++)
        {
            (*cmp)++;
            if (A[i - 1][col] < A[i][col])
            {
                temp = A[i - 1][col];
                A[i - 1][col] = A[i][col];
                A[i][col] = temp;
                (*swp)++;
                k = i;
            }
        }
        r = k - 1;
    }
}

void wait_enter(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
    getchar();
}

int main(void)
{
    int A[MAX][MAX];
    int m, n, mode;
    int cmp = 0, swp = 0;

    SetConsoleOutputCP(CP_UTF8);

    printf("Введіть m і n (за умовою від 7 до 10): ");
    if (scanf("%d %d", &m, &n) != 2 || m < 1 || m > MAX || n < 1 || n > MAX)
    {
        printf("Розміри мають бути від 1 до %d\n", MAX);
        wait_enter();
        return 1;
    }

    printf("заповнення матриці 1 - вручну, 2 - випадковими числами: ");
    if (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2))
    {
        printf("Треба ввести 1 або 2\n");
        wait_enter();
        return 1;
    }

    if (mode == 1)
    {
        for (int i = 0; i < m; i++)
        {
            printf("Рядок %d (елементів: %d): ", i + 1, n);
            for (int j = 0; j < n; j++)
            {
                if (scanf("%d", &A[i][j]) != 1)
                {
                    printf("\nЦе не ціле число\n");
                    wait_enter();
                    return 1;
                }
            }
        }
    }
    else
    {
        srand(time(NULL));
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                A[i][j] = rand() % 199 - 99;
    }

    printf("\nМатриця до сортування:\n");
    print_matrix(A, m, n);

    for (int j = 0; j < n; j++)
        shaker_sort(A, m, j, &cmp, &swp);

    printf("\nПісля сортування кожного стовпчика за незбільшенням:\n");
    print_matrix(A, m, n);
    printf("\nПорівнянь: %d, обмінів: %d\n", cmp, swp);

    wait_enter();
    return 0;
}
