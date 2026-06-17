/*
 * Q76 — Find diagonal sum
 * Companies: TCS, Infosys, Wipro
 *
 * Problem: Read a square matrix and print the sum of its main diagonal, the
 *          sum of its anti-diagonal, and the total (without double-counting
 *          the centre element when the size is odd).
 *
 * Sample input:
 *   3
 *   1 2 3
 *   4 5 6
 *   7 8 9
 * Sample output:
 *   Main diagonal sum: 15
 *   Anti-diagonal sum: 15
 *   Total diagonal sum: 25
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q76_diagonal_sum.c
 */

#include <stdio.h>

/* MAX is the maximum size (rows == columns) we can store. */
#define MAX 100

int main(void)
{
    int n;

    /* Diagonals are only defined for square matrices, so we read one size. */
    printf("Enter size n (square matrix): ");
    if (scanf("%d", &n) != 1) {
        printf("Invalid input.\n");
        return 0;
    }

    /* Bounds check before indexing the array. */
    if (n <= 0 || n > MAX) {
        printf("Size must be between 1 and %d.\n", MAX);
        return 0;
    }

    int a[MAX][MAX];

    /* Read the n x n matrix. */
    printf("Enter matrix (%d numbers):\n", n * n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (scanf("%d", &a[i][j]) != 1) {
                printf("Invalid input.\n");
                return 0;
            }
        }
    }

    /* The main diagonal runs top-left to bottom-right: elements where the row
     * index equals the column index, i.e. a[i][i].
     *
     * The anti-diagonal runs top-right to bottom-left: elements where
     * row + col == n - 1, i.e. a[i][n - 1 - i].
     *
     * We use long for the totals to leave room for large sums. */
    long main_diag = 0;
    long anti_diag = 0;
    for (int i = 0; i < n; i++) {
        main_diag += a[i][i];
        anti_diag += a[i][n - 1 - i];
    }

    long total = main_diag + anti_diag;

    /* If n is odd, the centre element sits on BOTH diagonals, so it was added
     * twice. Subtract it once to get the true total. */
    if (n % 2 == 1) {
        int mid = n / 2;
        total -= a[mid][mid];
    }

    printf("Main diagonal sum: %ld\n", main_diag);
    printf("Anti-diagonal sum: %ld\n", anti_diag);
    printf("Total diagonal sum: %ld\n", total);

    return 0;
}
