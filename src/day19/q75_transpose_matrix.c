/*
 * Q75 — Transpose matrix
 * Companies: TCS, Infosys, Wipro
 *
 * Problem: Read a matrix and print its transpose (rows become columns).
 *
 * Sample input:
 *   2 3
 *   1 2 3
 *   4 5 6
 * Sample output:
 *   1 4
 *   2 5
 *   3 6
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q75_transpose_matrix.c
 */

#include <stdio.h>

/* MAX is the maximum number of rows/columns we can store. */
#define MAX 100

int main(void)
{
    int rows, cols;

    /* The matrix can be rectangular, so we read both dimensions. */
    printf("Enter rows and columns: ");
    if (scanf("%d %d", &rows, &cols) != 2) {
        printf("Invalid input.\n");
        return 0;
    }

    /* Bounds check before indexing the arrays. */
    if (rows <= 0 || cols <= 0 || rows > MAX || cols > MAX) {
        printf("Size must be between 1 and %d.\n", MAX);
        return 0;
    }

    int matrix[MAX][MAX];
    int transpose[MAX][MAX];

    /* Read the original matrix. */
    printf("Enter matrix (%d numbers):\n", rows * cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (scanf("%d", &matrix[i][j]) != 1) {
                printf("Invalid input.\n");
                return 0;
            }
        }
    }

    /* Transpose swaps the indices: the element at (i, j) in the original goes
     * to position (j, i) in the transpose. A matrix with 'rows' rows and
     * 'cols' columns therefore becomes one with 'cols' rows and 'rows'
     * columns. */
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            transpose[j][i] = matrix[i][j];
        }
    }

    /* The transpose has 'cols' rows and 'rows' columns. */
    printf("Transpose:\n");
    for (int i = 0; i < cols; i++) {
        for (int j = 0; j < rows; j++) {
            printf("%d%c", transpose[i][j], (j == rows - 1) ? '\n' : ' ');
        }
    }

    return 0;
}
