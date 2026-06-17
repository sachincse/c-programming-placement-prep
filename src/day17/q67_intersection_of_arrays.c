/*
 * Q67 — Intersection of arrays
 * Companies: Amazon, Deloitte, Capgemini
 *
 * Problem: Read two arrays and print their intersection, i.e. every distinct
 *          value that appears in BOTH arrays.
 *
 * Sample input:
 *   4
 *   1 2 2 3
 *   3
 *   2 3 4
 * Sample output:
 *   Intersection: 2 3
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q67_intersection_of_arrays.c
 */

#include <stdio.h>

#define MAX 100  /* maximum elements allowed in EACH input array */

/* Returns 1 if value v exists somewhere in arr[0..count-1], else 0. */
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
    int result[MAX];  /* intersection cannot exceed the smaller array's size */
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

    /* --- Build the intersection ---
     * For each value in the first array, keep it only if:
     *   (1) it also exists in the second array, AND
     *   (2) we have not already stored it (to keep the result distinct).
     */
    int count = 0;
    for (int i = 0; i < n1; i++) {
        if (contains(b, n2, a[i]) && !contains(result, count, a[i])) {
            result[count] = a[i];
            count++;
        }
    }

    /* --- Print the intersection --- */
    printf("Intersection:");
    if (count == 0) {
        printf(" (none)");
    }
    for (int i = 0; i < count; i++) {
        printf(" %d", result[i]);
    }
    printf("\n");

    return 0;
}
