/*
 * Q60 — Move zeroes to end
 * Companies: TCS, Infosys, Wipro
 *
 * Problem: Read n integers and move every 0 to the end of the array while
 *          keeping the order of the non-zero numbers unchanged.
 *
 * Sample input:
 *   6
 *   0 1 0 3 12 0
 * Sample output:
 *   Result: 1 3 12 0 0 0
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q60_move_zeroes_to_end.c
 */

#include <stdio.h>

#define MAX 100  /* the most numbers we will ever store */

int main(void)
{
    int arr[MAX];
    int n;

    printf("Enter number of elements (1..%d): ", MAX);
    if (scanf("%d", &n) != 1) {
        printf("Invalid input.\n");
        return 0;
    }
    if (n < 1 || n > MAX) {
        printf("Count must be between 1 and %d.\n", MAX);
        return 0;
    }

    printf("Enter %d integers: ", n);
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &arr[i]) != 1) {
            printf("Invalid input.\n");
            return 0;
        }
    }

    /*
     * Two-pointer (stable) approach:
     *   'pos' marks the next slot where a non-zero value belongs.
     * Scan the array once; each time we meet a non-zero element we copy it
     * forward to arr[pos] and advance pos.
     * WHY order is preserved: non-zero values are written in the exact
     * order we meet them, so their relative order never changes.
     */
    int pos = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] != 0) {
            arr[pos] = arr[i];
            pos++;
        }
    }

    /*
     * Every slot from 'pos' to the end held a zero (or a value already
     * copied earlier), so fill the tail with zeroes to finish.
     */
    while (pos < n) {
        arr[pos] = 0;
        pos++;
    }

    printf("Result:");
    for (int i = 0; i < n; i++) {
        printf(" %d", arr[i]);
    }
    printf("\n");

    return 0;
}
