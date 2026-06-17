/*
 * Q59 — Rotate array right
 * Companies: Amazon, Deloitte, Capgemini
 *
 * Problem: Read n integers and rotate the array to the RIGHT by k positions,
 *          so the back k elements wrap around to the front.
 *
 * Sample input:
 *   5
 *   1 2 3 4 5
 *   2
 * Sample output:
 *   Rotated array: 4 5 1 2 3
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q59_rotate_array_right.c
 */

#include <stdio.h>

#define MAX 100  /* the most numbers we will ever store */

/*
 * Reverse the slice arr[start..end] (both ends included) in place.
 */
static void reverse(int arr[], int start, int end)
{
    while (start < end) {
        int temp = arr[start];
        arr[start] = arr[end];
        arr[end] = temp;
        start++;
        end--;
    }
}

int main(void)
{
    int arr[MAX];
    int n;
    int k;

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

    printf("Enter number of right rotations k: ");
    if (scanf("%d", &k) != 1) {
        printf("Invalid input.\n");
        return 0;
    }

    /* Trim whole loops and keep k in range 0..n-1 (handles big/negative k). */
    k = ((k % n) + n) % n;

    /*
     * Reversal trick for a RIGHT rotation by k:
     *   1. reverse the whole array
     *   2. reverse the first k elements
     *   3. reverse the remaining n-k elements
     * WHY: reversing everything drags the last k values to the front (but
     * backwards); reversing each block then restores their proper order.
     * The result is a clean right rotation in O(n) with no second array.
     */
    reverse(arr, 0, n - 1);
    reverse(arr, 0, k - 1);
    reverse(arr, k, n - 1);

    printf("Rotated array:");
    for (int i = 0; i < n; i++) {
        printf(" %d", arr[i]);
    }
    printf("\n");

    return 0;
}
