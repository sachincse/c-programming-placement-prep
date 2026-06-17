/*
 * Q77 — Multiply matrices
 * Companies: TCS, Infosys, Wipro
 *
 * Problem: Read two matrices A (r1 x c1) and B (r2 x c2) and print their
 *          product A x B, which is defined only when c1 == r2.
 *
 * Sample input:
 *   2 3
 *   3 2
 *   1 2 3
 *   4 5 6
 *   7 8
 *   9 10
 *   11 12
 * Sample output:
 *   Result matrix:
 *   58 64
 *   139 154
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q77_multiply_matrices.c
 */
#include <stdio.h>

#define MAX 100  /* biggest matrix side we allow, keeps arrays safe */

int main(void)
{
    int r1, c1, r2, c2;  /* rows and cols of matrix A and matrix B */

    /* Read sizes of the first matrix. */
    printf("Enter rows and cols of matrix A: ");
    if (scanf("%d %d", &r1, &c1) != 2) {
        printf("Invalid input.\n");
        return 0;
    }

    /* Read sizes of the second matrix. */
    printf("Enter rows and cols of matrix B: ");
    if (scanf("%d %d", &r2, &c2) != 2) {
        printf("Invalid input.\n");
        return 0;
    }

    /* Guard the sizes so we never write outside our fixed-size arrays. */
    if (r1 <= 0 || c1 <= 0 || r2 <= 0 || c2 <= 0 ||
        r1 > MAX || c1 > MAX || r2 > MAX || c2 > MAX) {
        printf("Sizes must be between 1 and %d.\n", MAX);
        return 0;
    }

    /* The key rule: A's columns must equal B's rows, else product undefined. */
    if (c1 != r2) {
        printf("Cannot multiply: cols of A must equal rows of B.\n");
        return 0;
    }

    int a[MAX][MAX], b[MAX][MAX], result[MAX][MAX];

    /* Read matrix A values, one row at a time. */
    printf("Enter %d values for matrix A:\n", r1 * c1);
    for (int i = 0; i < r1; i++) {
        for (int j = 0; j < c1; j++) {
            if (scanf("%d", &a[i][j]) != 1) {
                printf("Invalid input.\n");
                return 0;
            }
        }
    }

    /* Read matrix B values. */
    printf("Enter %d values for matrix B:\n", r2 * c2);
    for (int i = 0; i < r2; i++) {
        for (int j = 0; j < c2; j++) {
            if (scanf("%d", &b[i][j]) != 1) {
                printf("Invalid input.\n");
                return 0;
            }
        }
    }

    /*
     * Multiply: result has r1 rows and c2 columns. To get result[i][j] we
     * walk across A's row i and down B's column j, multiply the matching
     * pairs, and add them up. sum starts at 0 because we accumulate.
     */
    for (int i = 0; i < r1; i++) {
        for (int j = 0; j < c2; j++) {
            int sum = 0;
            for (int k = 0; k < c1; k++) {
                sum += a[i][k] * b[k][j];
            }
            result[i][j] = sum;
        }
    }

    /* Print the answer matrix, one row per line. */
    printf("Result matrix:\n");
    for (int i = 0; i < r1; i++) {
        for (int j = 0; j < c2; j++) {
            printf("%d", result[i][j]);
            if (j < c2 - 1) {
                printf(" ");  /* space between numbers, not after the last */
            }
        }
        printf("\n");
    }

    return 0;
}
