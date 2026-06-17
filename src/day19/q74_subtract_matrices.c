/*
 * Q74 — Subtract matrices
 * Companies: TCS, Infosys, Wipro
 *
 * Problem: Read two matrices of the same size and print A minus B element-wise.
 *
 * Sample input:
 *   2 2
 *   5 7
 *   9 11
 *   1 2
 *   3 4
 * Sample output:
 *   4 5
 *   6 7
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q74_subtract_matrices.c
 */

#include <stdio.h>

/* MAX is the maximum number of rows/columns we can store. */
#define MAX 100

int main(void)
{
    int rows, cols;

    /* Read the size so both matrices are the same shape. */
    printf("Enter rows and columns: ");
    if (scanf("%d %d", &rows, &cols) != 2) {
        printf("Invalid input.\n");
        return 0;
    }

    /* Bounds check before we touch the fixed-size arrays. */
    if (rows <= 0 || cols <= 0 || rows > MAX || cols > MAX) {
        printf("Size must be between 1 and %d.\n", MAX);
        return 0;
    }

    int a[MAX][MAX];
    int b[MAX][MAX];
    int diff[MAX][MAX];

    /* Read matrix A. */
    printf("Enter matrix A (%d numbers):\n", rows * cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (scanf("%d", &a[i][j]) != 1) {
                printf("Invalid input.\n");
                return 0;
            }
        }
    }

    /* Read matrix B. */
    printf("Enter matrix B (%d numbers):\n", rows * cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (scanf("%d", &b[i][j]) != 1) {
                printf("Invalid input.\n");
                return 0;
            }
        }
    }

    /* Subtraction is element-wise: diff[i][j] = a[i][j] - b[i][j].
     * The order matters (A - B is not B - A), so A stays on the left. */
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            diff[i][j] = a[i][j] - b[i][j];
        }
    }

    /* Print the difference matrix. */
    printf("Difference (A - B):\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d%c", diff[i][j], (j == cols - 1) ? '\n' : ' ');
        }
    }

    return 0;
}
