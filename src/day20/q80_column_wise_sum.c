/*
 * Q80 — Find column-wise sum
 * Companies: TCS, Infosys, Wipro
 *
 * Problem: Read an r x c matrix and print the sum of the elements in each
 *          column.
 *
 * Sample input:
 *   2 3
 *   1 2 3
 *   4 5 6
 * Sample output:
 *   Sum of column 0 = 5
 *   Sum of column 1 = 7
 *   Sum of column 2 = 9
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q80_column_wise_sum.c
 */
#include <stdio.h>

#define MAX 100  /* maximum rows and columns */

int main(void)
{
    int rows, cols;

    printf("Enter rows and cols: ");
    if (scanf("%d %d", &rows, &cols) != 2) {
        printf("Invalid input.\n");
        return 0;
    }

    if (rows <= 0 || cols <= 0 || rows > MAX || cols > MAX) {
        printf("Sizes must be between 1 and %d.\n", MAX);
        return 0;
    }

    int m[MAX][MAX];

    printf("Enter %d values:\n", rows * cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (scanf("%d", &m[i][j]) != 1) {
                printf("Invalid input.\n");
                return 0;
            }
        }
    }

    /*
     * To sum a column we hold the column index fixed (the OUTER loop, j) and
     * slide DOWN every row (the INNER loop, i). This is the mirror image of
     * the row-wise sum, where the row was held fixed instead. sum is reset to
     * 0 for every new column.
     */
    for (int j = 0; j < cols; j++) {
        int sum = 0;
        for (int i = 0; i < rows; i++) {
            sum += m[i][j];
        }
        printf("Sum of column %d = %d\n", j, sum);
    }

    return 0;
}
