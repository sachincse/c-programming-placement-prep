/*
 * Q73 — Add matrices
 * Companies: TCS, Infosys, Wipro
 *
 * Problem: Read two matrices of the same size and print their element-wise sum.
 *
 * Sample input:
 *   2 2
 *   1 2
 *   3 4
 *   5 6
 *   7 8
 * Sample output:
 *   6 8
 *   10 12
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q73_add_matrices.c
 */

#include <stdio.h>

/* MAX is the maximum number of rows/columns we can store. */
#define MAX 100

int main(void)
{
    int rows, cols;

    /* Read the grid size first so we know how many boxes to fill. */
    printf("Enter rows and columns: ");
    if (scanf("%d %d", &rows, &cols) != 2) {
        printf("Invalid input.\n");
        return 0;
    }

    /* Guard the bounds so we never write outside the fixed-size array. */
    if (rows <= 0 || cols <= 0 || rows > MAX || cols > MAX) {
        printf("Size must be between 1 and %d.\n", MAX);
        return 0;
    }

    int a[MAX][MAX];
    int b[MAX][MAX];
    int sum[MAX][MAX];

    /* Fill the first matrix, row by row. We check each scanf so a bad
     * value never leaves an element uninitialised. */
    printf("Enter matrix A (%d numbers):\n", rows * cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (scanf("%d", &a[i][j]) != 1) {
                printf("Invalid input.\n");
                return 0;
            }
        }
    }

    /* Fill the second matrix the same way. */
    printf("Enter matrix B (%d numbers):\n", rows * cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (scanf("%d", &b[i][j]) != 1) {
                printf("Invalid input.\n");
                return 0;
            }
        }
    }

    /* Addition is element-wise: sum[i][j] = a[i][j] + b[i][j].
     * Both matrices share the same shape, so positions line up. */
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            sum[i][j] = a[i][j] + b[i][j];
        }
    }

    /* Print the result as a neat grid. */
    printf("Sum:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            /* Space between numbers, newline at the end of each row. */
            printf("%d%c", sum[i][j], (j == cols - 1) ? '\n' : ' ');
        }
    }

    return 0;
}
