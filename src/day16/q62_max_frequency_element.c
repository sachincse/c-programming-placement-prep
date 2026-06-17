/*
 * Q62 — Find maximum frequency element
 * Companies: TCS, Infosys, Wipro
 *
 * Problem: Given an array of integers, find the element that appears the most
 *          times (the mode) and how many times it appears.
 *
 * Sample input:
 *   Enter number of elements: 7
 *   Enter 7 integers: 2 3 2 4 2 3 5
 * Sample output:
 *   Element 2 appears 3 times (maximum frequency).
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q62_max_frequency_element.c
 */

#include <stdio.h>

#define MAX 100  /* maximum number of elements */

int main(void)
{
    int arr[MAX];
    int n;

    printf("Enter number of elements: ");
    if (scanf("%d", &n) != 1) {
        printf("Invalid input.\n");
        return 0;
    }

    /* Always guard the size before filling the array. */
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

    /* We compare every element against every other to count how many times
     * it occurs. This nested-loop approach is O(n*n) but needs no extra
     * memory and works for any integer values (positive, negative, large).
     *
     * We track the element with the highest count seen so far. If two
     * elements tie on frequency, we keep the FIRST one we encountered. */
    int best_value = arr[0];
    int best_count = 0;

    for (int i = 0; i < n; i++) {
        int count = 0;

        /* Count how many times arr[i] appears in the whole array. */
        for (int j = 0; j < n; j++) {
            if (arr[j] == arr[i]) {
                count++;
            }
        }

        /* Strictly greater so the earliest element wins on a tie. */
        if (count > best_count) {
            best_count = count;
            best_value = arr[i];
        }
    }

    printf("Element %d appears %d times (maximum frequency).\n",
           best_value, best_count);

    return 0;
}
