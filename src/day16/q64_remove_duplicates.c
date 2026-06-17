/*
 * Q64 — Remove duplicates from array
 * Companies: Amazon, Deloitte, Capgemini
 *
 * Problem: Given an array of integers, remove repeated values so each value
 *          appears only once, keeping the first occurrence's order.
 *
 * Sample input:
 *   Enter number of elements: 7
 *   Enter 7 integers: 1 2 2 3 4 4 1
 * Sample output:
 *   Array after removing duplicates: 1 2 3 4
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q64_remove_duplicates.c
 */

#include <stdio.h>

#define MAX 100  /* maximum number of elements */

int main(void)
{
    int arr[MAX];
    int unique[MAX];  /* will hold only the first occurrence of each value */
    int n;

    printf("Enter number of elements: ");
    if (scanf("%d", &n) != 1) {
        printf("Invalid input.\n");
        return 0;
    }

    if (n < 1 || n > MAX) {
        printf("Number of elements must be between 1 and %d.\n", MAX);
        return 0;
    }

    printf("Enter %d integers: ", n);
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &arr[i]) != 1) {
            printf("Invalid input.\n");
            return 0;
        }
    }

    /* Strategy: walk the original array left to right. For each value, check
     * whether we have ALREADY copied it into the "unique" array. If not, copy
     * it. This preserves the order of first appearance and needs no sorting. */
    int unique_count = 0;

    for (int i = 0; i < n; i++) {
        int already_seen = 0;  /* 0 = false, 1 = true */

        /* Search the unique list built so far for arr[i]. */
        for (int k = 0; k < unique_count; k++) {
            if (unique[k] == arr[i]) {
                already_seen = 1;
                break;  /* no need to keep checking */
            }
        }

        if (!already_seen) {
            unique[unique_count] = arr[i];
            unique_count++;
        }
    }

    printf("Array after removing duplicates: ");
    for (int i = 0; i < unique_count; i++) {
        printf("%d", unique[i]);
        if (i < unique_count - 1) {
            printf(" ");  /* space between numbers, none after the last */
        }
    }
    printf("\n");

    return 0;
}
