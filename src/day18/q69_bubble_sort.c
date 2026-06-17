/*
 * Q69 — Bubble sort
 * Companies: Amazon, Deloitte, Capgemini
 *
 * Problem: Read n integers and sort them in ascending order using bubble sort.
 *
 * Sample input:
 *   5
 *   64 34 25 12 22
 * Sample output:
 *   Sorted (ascending): 12 22 25 34 64
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q69_bubble_sort.c
 */

#include <stdio.h>

#define MAX 100  /* the most numbers we allow */

int main(void)
{
    int arr[MAX];  /* our row of boxes */
    int n;         /* how many numbers the user will enter */

    printf("How many numbers? ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Please enter a count between 1 and %d.\n", MAX);
        return 0;  /* stop safely if the count is out of range */
    }

    printf("Enter %d numbers: ", n);
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &arr[i]) != 1) {  /* fill each box, check it worked */
            printf("Invalid input.\n");
            return 0;
        }
    }

    /*
     * Bubble sort: repeatedly walk the list and swap any neighbour pair that
     * is out of order, so big numbers "bubble" to the right. After round i the
     * largest i values are locked at the end, so the inner loop shrinks.
     * WHY the swapped flag: if a whole pass makes no swaps the list is already
     * sorted and we can stop early.
     */
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {   /* out of order? swap them */
                int temp = arr[j];       /* temporary box holds the value */
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = 1;
            }
        }
        if (swapped == 0) {
            break;  /* no swaps this round -> already sorted */
        }
    }

    printf("Sorted (ascending):");
    for (int i = 0; i < n; i++) {
        printf(" %d", arr[i]);
    }
    printf("\n");
    return 0;
}
