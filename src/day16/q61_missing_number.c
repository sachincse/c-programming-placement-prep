/*
 * Q61 — Find missing number in array
 * Companies: Amazon, Deloitte, Capgemini
 *
 * Problem: An array is supposed to hold all numbers from 1 to n exactly once,
 *          but exactly one number is missing. Find that missing number.
 *
 * Sample input:
 *   Enter n (the array should contain 1..n): 5
 *   Enter 4 numbers (one is missing from 1..5): 1 2 4 5
 * Sample output:
 *   The missing number is: 3
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q61_missing_number.c
 */

#include <stdio.h>

#define MAX 100  /* maximum value of n we will support */

int main(void)
{
    int n;

    /* n is how many numbers the FULL sequence 1..n would have.
     * The array we read actually has only (n-1) numbers because one is
     * missing. */
    printf("Enter n (the array should contain 1..n): ");
    if (scanf("%d", &n) != 1) {
        printf("Invalid input.\n");
        return 0;
    }

    /* Guard the bounds so we never read a nonsensical size. */
    if (n < 1 || n > MAX) {
        printf("n must be between 1 and %d.\n", MAX);
        return 0;
    }

    /* The trick: the sum of all numbers from 1..n is known by the formula
     *     expected = n * (n + 1) / 2
     * If we then add up the numbers actually present, the difference between
     * the expected sum and the actual sum IS the missing number. This is
     * O(n) time and uses no extra array. */
    int expected_sum = n * (n + 1) / 2;
    int actual_sum = 0;

    int count_to_read = n - 1;  /* one number is missing */
    printf("Enter %d numbers (one is missing from 1..%d): ", count_to_read, n);

    for (int i = 0; i < count_to_read; i++) {
        int value;
        if (scanf("%d", &value) != 1) {
            printf("Invalid input.\n");
            return 0;
        }
        actual_sum += value;
    }

    int missing = expected_sum - actual_sum;
    printf("The missing number is: %d\n", missing);

    return 0;
}
