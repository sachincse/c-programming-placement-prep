/*
 * Q63 — Find pair with given sum
 * Companies: TCS, Infosys, Wipro
 *
 * Problem: Given an array and a target value, find a pair of elements whose
 *          sum equals the target. Print every such pair (by index).
 *
 * Sample input:
 *   Enter number of elements: 5
 *   Enter 5 integers: 1 4 5 2 3
 *   Enter target sum: 6
 * Sample output:
 *   Pair found: arr[0] + arr[2] = 1 + 5 = 6
 *   Pair found: arr[1] + arr[3] = 4 + 2 = 6
 *   Total pairs found: 2
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q63_pair_with_given_sum.c
 */

#include <stdio.h>

#define MAX 100  /* maximum number of elements */

int main(void)
{
    int arr[MAX];
    int n;
    int target;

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

    printf("Enter target sum: ");
    if (scanf("%d", &target) != 1) {
        printf("Invalid input.\n");
        return 0;
    }

    /* We check every UNIQUE pair of positions (i, j) with i < j. Starting the
     * inner loop at j = i + 1 ensures we never pair an element with itself and
     * never count the same pair twice (e.g. (0,2) but not also (2,0)). */
    int pairs_found = 0;

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (arr[i] + arr[j] == target) {
                printf("Pair found: arr[%d] + arr[%d] = %d + %d = %d\n",
                       i, j, arr[i], arr[j], target);
                pairs_found++;
            }
        }
    }

    if (pairs_found == 0) {
        printf("No pair adds up to %d.\n", target);
    } else {
        printf("Total pairs found: %d\n", pairs_found);
    }

    return 0;
}
