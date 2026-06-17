/*
 * Q71 — Binary search
 * Companies: Amazon, Deloitte, Capgemini
 *
 * Problem: Read n sorted integers and a target, then use binary search to find
 *          whether the target exists and at which index.
 *
 * Sample input:
 *   6
 *   2 5 8 12 16 23
 *   16
 * Sample output:
 *   Found 16 at index 4.
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q71_binary_search.c
 */

#include <stdio.h>

#define MAX 100  /* the most numbers we allow */

int main(void)
{
    int arr[MAX];
    int n;
    int target;

    printf("How many numbers (sorted ascending)? ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Please enter a count between 1 and %d.\n", MAX);
        return 0;  /* guard the array bounds */
    }

    printf("Enter %d sorted numbers: ", n);
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &arr[i]) != 1) {
            printf("Invalid input.\n");
            return 0;
        }
    }

    printf("Number to find: ");
    if (scanf("%d", &target) != 1) {
        printf("Invalid input.\n");
        return 0;
    }

    /*
     * Binary search works ONLY on a sorted array. WHY it is fast: each step
     * looks at the middle element and throws away half of the remaining range,
     * so it needs only about log2(n) comparisons instead of n.
     * Note: we compute mid as low + (high - low) / 2 rather than
     * (low + high) / 2 to avoid integer overflow on very large indices.
     */
    int low = 0;        /* leftmost box still in play */
    int high = n - 1;   /* rightmost box still in play */
    int found = -1;     /* will hold the index, or stay -1 if missing */

    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == target) {
            found = mid;          /* hit! remember where */
            break;
        } else if (arr[mid] < target) {
            low = mid + 1;        /* target is bigger -> search the right half */
        } else {
            high = mid - 1;       /* target is smaller -> search the left half */
        }
    }

    if (found != -1) {
        printf("Found %d at index %d.\n", target, found);
    } else {
        printf("%d is not in the list.\n", target);
    }
    return 0;
}
