/*
 * Q65 — Merge arrays
 * Companies: Amazon, Deloitte, Capgemini
 *
 * Problem: Read two arrays and merge them into a single array by placing all
 *          elements of the first array followed by all elements of the second.
 *
 * Sample input:
 *   3
 *   1 2 3
 *   2
 *   4 5
 * Sample output:
 *   Merged array: 1 2 3 4 5
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q65_merge_arrays.c
 */

#include <stdio.h>

#define MAX 100  /* maximum elements allowed in EACH input array */

int main(void)
{
    int a[MAX], b[MAX];
    /* merged array can hold up to both arrays back to back */
    int merged[MAX * 2];
    int n1, n2;

    /* --- Read the first array --- */
    printf("Enter size of first array (max %d): ", MAX);
    if (scanf("%d", &n1) != 1 || n1 < 0 || n1 > MAX) {
        printf("Invalid size for first array.\n");
        return 0;
    }

    printf("Enter %d element(s) of first array: ", n1);
    for (int i = 0; i < n1; i++) {
        if (scanf("%d", &a[i]) != 1) {
            printf("Invalid input.\n");
            return 0;
        }
    }

    /* --- Read the second array --- */
    printf("Enter size of second array (max %d): ", MAX);
    if (scanf("%d", &n2) != 1 || n2 < 0 || n2 > MAX) {
        printf("Invalid size for second array.\n");
        return 0;
    }

    printf("Enter %d element(s) of second array: ", n2);
    for (int i = 0; i < n2; i++) {
        if (scanf("%d", &b[i]) != 1) {
            printf("Invalid input.\n");
            return 0;
        }
    }

    /* --- Merge: copy first array, then second array --- */
    int k = 0;  /* write position in merged[] */
    for (int i = 0; i < n1; i++) {
        merged[k] = a[i];
        k++;
    }
    for (int i = 0; i < n2; i++) {
        merged[k] = b[i];
        k++;
    }

    /* --- Print the merged result --- */
    printf("Merged array:");
    for (int i = 0; i < k; i++) {
        printf(" %d", merged[i]);
    }
    printf("\n");

    return 0;
}
