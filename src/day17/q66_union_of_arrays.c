/*
 * Q66 — Union of arrays
 * Companies: Amazon, Deloitte, Capgemini
 *
 * Problem: Read two arrays and print their union, i.e. every distinct value
 *          that appears in either array, with no duplicates.
 *
 * Sample input:
 *   4
 *   1 2 2 3
 *   3
 *   2 3 4
 * Sample output:
 *   Union: 1 2 3 4
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q66_union_of_arrays.c
 */

#include <stdio.h>

#define MAX 100  /* maximum elements allowed in EACH input array */

/*
 * Helper: returns 1 if value v is already present in arr[0..count-1],
 * otherwise 0. We use this to avoid storing duplicates in the result.
 */
static int contains(const int arr[], int count, int v)
{
    for (int i = 0; i < count; i++) {
        if (arr[i] == v) {
            return 1;
        }
    }
    return 0;
}

int main(void)
{
    int a[MAX], b[MAX];
    int result[MAX * 2];  /* union can be at most n1 + n2 distinct values */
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

    /* --- Build the union --- */
    int count = 0;  /* number of distinct values stored in result[] */

    /* Add every NEW value from the first array */
    for (int i = 0; i < n1; i++) {
        if (!contains(result, count, a[i])) {
            result[count] = a[i];
            count++;
        }
    }
    /* Add every NEW value from the second array */
    for (int i = 0; i < n2; i++) {
        if (!contains(result, count, b[i])) {
            result[count] = b[i];
            count++;
        }
    }

    /* --- Print the union --- */
    printf("Union:");
    for (int i = 0; i < count; i++) {
        printf(" %d", result[i]);
    }
    printf("\n");

    return 0;
}
