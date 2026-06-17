/*
 * Q58 — Rotate array left
 * Companies: Amazon, Deloitte, Capgemini
 *
 * Problem: Read n integers and rotate the array to the LEFT by k positions,
 *          so the front k elements wrap around to the back.
 *
 * Sample input:
 *   5
 *   1 2 3 4 5
 *   2
 * Sample output:
 *   Rotated array: 3 4 5 1 2
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q58_rotate_array_left.c
 */

#include <stdio.h>

#define MAX 100  /* the most numbers we will ever store */

/*
 * Reverse the slice arr[start..end] (both ends included) in place.
 * This small helper powers the reversal-based rotation trick below.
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

    printf("Enter number of left rotations k: ");
    if (scanf("%d", &k) != 1) {
        printf("Invalid input.\n");
        return 0;
    }

    /*
     * Rotating by n brings everything back to the start, so only the
     * leftover matters. The ((k %% n) + n) %% n form also keeps k valid
     * (in range 0..n-1) even if the user types a big or negative number.
     */
    k = ((k % n) + n) % n;

    /*
     * Reversal trick for a LEFT rotation by k:
     *   1. reverse the first k elements
     *   2. reverse the remaining n-k elements
     *   3. reverse the whole array
     * WHY: reversing the two blocks separately and then the whole array
     * swaps the order of the two blocks, putting the back block in front.
     * This is an O(n) rotation that needs no second array.
     */
    reverse(arr, 0, k - 1);
    reverse(arr, k, n - 1);
    reverse(arr, 0, n - 1);

    printf("Rotated array:");
    for (int i = 0; i < n; i++) {
        printf(" %d", arr[i]);
    }
    printf("\n");

    return 0;
}
