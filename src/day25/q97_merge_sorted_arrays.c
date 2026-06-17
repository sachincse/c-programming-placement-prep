/*
 * Q97 — Merge two sorted arrays
 * Companies: Amazon, Deloitte, Capgemini
 *
 * Problem: Read two already-sorted integer arrays and combine them into one
 *          array that is also sorted (ascending), without re-sorting.
 *
 * Sample input:
 *   Size of list A: 3
 *   Enter 3 sorted numbers for A: 1 3 5
 *   Size of list B: 4
 *   Enter 4 sorted numbers for B: 2 4 6 8
 * Sample output:
 *   Merged sorted array: 1 2 3 4 5 6 8
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q97_merge_sorted_arrays.c
 */

#include <stdio.h>

#define MAX 100  /* biggest list size we allow for each array */

int main(void)
{
    int a[MAX];           /* first sorted array  */
    int b[MAX];           /* second sorted array */
    int result[2 * MAX];  /* large enough to hold both arrays joined */
    int n = 0;            /* number of elements in a */
    int m = 0;            /* number of elements in b */
    int x;

    /* --- Read list A --- */
    printf("Size of list A: ");
    if (scanf("%d", &n) != 1 || n < 0 || n > MAX) {
        printf("Invalid size. Must be between 0 and %d.\n", MAX);
        return 0;
    }
    printf("Enter %d sorted numbers for A: ", n);
    for (x = 0; x < n; x++) {
        if (scanf("%d", &a[x]) != 1) {
            printf("Invalid input.\n");
            return 0;
        }
    }

    /* --- Read list B --- */
    printf("Size of list B: ");
    if (scanf("%d", &m) != 1 || m < 0 || m > MAX) {
        printf("Invalid size. Must be between 0 and %d.\n", MAX);
        return 0;
    }
    printf("Enter %d sorted numbers for B: ", m);
    for (x = 0; x < m; x++) {
        if (scanf("%d", &b[x]) != 1) {
            printf("Invalid input.\n");
            return 0;
        }
    }

    /*
     * Two-pointer merge. Because both inputs are ALREADY sorted, we walk both
     * arrays together and always copy the smaller front value next. This is
     * O(n + m) and avoids sorting the combined array from scratch.
     */
    int i = 0;  /* read position in a */
    int j = 0;  /* read position in b */
    int k = 0;  /* write position in result */

    while (i < n && j < m) {
        if (a[i] <= b[j]) {
            result[k++] = a[i++];
        } else {
            result[k++] = b[j++];
        }
    }
    /* Copy whatever is left over (only one of these loops actually runs). */
    while (i < n) {
        result[k++] = a[i++];
    }
    while (j < m) {
        result[k++] = b[j++];
    }

    /* --- Print the merged sorted list --- */
    printf("Merged sorted array:");
    for (x = 0; x < k; x++) {
        printf(" %d", result[x]);
    }
    printf("\n");

    return 0;
}
