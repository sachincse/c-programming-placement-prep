/*
 * Q70 — Selection sort
 * Companies: Amazon, Deloitte, Capgemini
 *
 * Problem: Read n integers and sort them in ascending order using selection sort.
 *
 * Sample input:
 *   5
 *   29 10 14 37 13
 * Sample output:
 *   Sorted (ascending): 10 13 14 29 37
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q70_selection_sort.c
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
     * Selection sort: for each spot i, scan the unsorted right side and find
     * the smallest leftover value, then swap it into spot i. WHY: this keeps
     * arr[0..i] sorted and holding the i+1 smallest values, and it does at most
     * n-1 swaps, which helps when writing memory is expensive.
     */
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;            /* start by guessing arr[i] is smallest */
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;        /* remember the smaller one's index */
            }
        }
        if (minIndex != i) {         /* swap only if a smaller one was found */
            int temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
        }
    }

    printf("Sorted (ascending):");
    for (int i = 0; i < n; i++) {
        printf(" %d", arr[i]);
    }
    printf("\n");
    return 0;
}
