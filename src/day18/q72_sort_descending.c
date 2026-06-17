/*
 * Q72 — Sort array in descending order
 * Companies: Amazon, Deloitte, Capgemini
 *
 * Problem: Read n integers and sort them in descending (largest-first) order.
 *
 * Sample input:
 *   5
 *   3 1 4 1 5
 * Sample output:
 *   Sorted (descending): 5 4 3 1 1
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q72_sort_descending.c
 */

#include <stdio.h>

#define MAX 100  /* the most numbers we allow */

int main(void)
{
    int arr[MAX];
    int n;

    printf("How many numbers? ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Please enter a count between 1 and %d.\n", MAX);
        return 0;  /* guard the array bounds */
    }

    printf("Enter %d numbers: ", n);
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &arr[i]) != 1) {
            printf("Invalid input.\n");
            return 0;
        }
    }

    /*
     * Descending sort using bubble sort. The ONLY change from an ascending
     * sort is the comparison: we swap when the left value is SMALLER than the
     * right one (arr[j] < arr[j + 1]), so larger values move toward the front.
     * WHY the swapped flag: stop early once a full pass makes no swaps.
     */
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] < arr[j + 1]) {   /* smaller on the left? push it right */
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = 1;
            }
        }
        if (swapped == 0) {
            break;
        }
    }

    printf("Sorted (descending):");
    for (int i = 0; i < n; i++) {
        printf(" %d", arr[i]);
    }
    printf("\n");
    return 0;
}
