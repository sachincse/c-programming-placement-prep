/*
 * Q79 — Find row-wise sum
 * Companies: TCS, Infosys, Wipro
 *
 * Problem: Read an r x c matrix and print the sum of the elements in each row.
 *
 * Sample input:
 *   2 3
 *   1 2 3
 *   4 5 6
 * Sample output:
 *   Sum of row 0 = 6
 *   Sum of row 1 = 15
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q79_row_wise_sum.c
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

    /* Guard against zero/negative or oversized dimensions. */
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
     * For each row, start a fresh total (reset to 0) and add that row's
     * values across all columns. The outer loop picks the row, the inner
     * loop walks across that row.
     */
    for (int i = 0; i < rows; i++) {
        int sum = 0;
        for (int j = 0; j < cols; j++) {
            sum += m[i][j];
        }
        printf("Sum of row %d = %d\n", i, sum);
    }

    return 0;
}
