/*
 * Q68 — Find common elements
 * Companies: TCS, Infosys, Wipro
 *
 * Problem: Read two arrays and report the distinct values that appear in both;
 *          if none exist, say so clearly.
 *
 * Sample input:
 *   5
 *   10 20 30 40 50
 *   3
 *   25 30 50
 * Sample output:
 *   Common elements: 30 50
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q68_common_elements.c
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
    int common[MAX];  /* at most as many common values as the smaller array */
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

    /* --- Collect distinct values present in BOTH arrays --- */
    int count = 0;
    for (int i = 0; i < n1; i++) {
        /* keep a[i] if it is also in b AND not already collected */
        if (contains(b, n2, a[i]) && !contains(common, count, a[i])) {
            common[count] = a[i];
            count++;
        }
    }

    /* --- Print the result (handle the "none" case explicitly) --- */
    if (count == 0) {
        printf("Common elements: none\n");
    } else {
        printf("Common elements:");
        for (int i = 0; i < count; i++) {
            printf(" %d", common[i]);
        }
        printf("\n");
    }

    return 0;
}
