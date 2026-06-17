/*
 * Q78 — Check symmetric matrix
 * Companies: TCS, Infosys, Wipro
 *
 * Problem: Read a square matrix and decide whether it is symmetric, i.e.
 *          element[i][j] equals element[j][i] for every pair (the matrix
 *          equals its own transpose). Only square matrices can be symmetric.
 *
 * Sample input:
 *   3
 *   1 2 3
 *   2 4 5
 *   3 5 6
 * Sample output:
 *   Symmetric
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q78_symmetric_matrix.c
 */
#include <stdio.h>

#define MAX 100  /* biggest side we allow */

int main(void)
{
    int n;  /* a symmetric matrix is square, so one size is enough */

    printf("Enter size n of the square matrix: ");
    if (scanf("%d", &n) != 1) {
        printf("Invalid input.\n");
        return 0;
    }

    /* Guard the size against zero/negative or oversized values. */
    if (n <= 0 || n > MAX) {
        printf("Size must be between 1 and %d.\n", MAX);
        return 0;
    }

    int m[MAX][MAX];

    /* Read all n*n values. */
    printf("Enter %d values:\n", n * n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (scanf("%d", &m[i][j]) != 1) {
                printf("Invalid input.\n");
                return 0;
            }
        }
    }

    /* Assume symmetric until we find a mismatch (a "flag" idea). */
    int symmetric = 1;

    /*
     * Compare each element with its mirror across the diagonal. We only need
     * to check the upper triangle (j starts at i+1): the diagonal is always
     * equal to itself and the lower triangle mirrors the upper one. As soon
     * as one mismatch is found we can stop early.
     */
    for (int i = 0; i < n && symmetric; i++) {
        for (int j = i + 1; j < n; j++) {
            if (m[i][j] != m[j][i]) {
                symmetric = 0;
                break;
            }
        }
    }

    if (symmetric) {
        printf("Symmetric\n");
    } else {
        printf("Not symmetric\n");
    }

    return 0;
}
