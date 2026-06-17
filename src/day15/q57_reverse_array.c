/*
 * Q57 — Reverse array
 * Companies: Amazon, Deloitte, Capgemini
 *
 * Problem: Read n integers into an array and print them in reverse order
 *          by reversing the array in place (no second array used).
 *
 * Sample input:
 *   5
 *   1 2 3 4 5
 * Sample output:
 *   Reversed array: 5 4 3 2 1
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q57_reverse_array.c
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

    /* Guard the bounds so we never index outside the array. */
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
     * Reverse in place with two indices walking toward each other.
     * WHY this works: swap the first with the last, the second with the
     * second-last, and so on. Each swap mirrors one pair; when the two
     * indices meet in the middle every element has been placed correctly.
     */
    int left = 0;
    int right = n - 1;
    while (left < right) {
        int temp = arr[left];   /* a helper box holds one value during the swap */
        arr[left] = arr[right];
        arr[right] = temp;
        left++;                 /* move the left finger forward  */
        right--;                /* move the right finger backward */
    }

    printf("Reversed array:");
    for (int i = 0; i < n; i++) {
        printf(" %d", arr[i]);
    }
    printf("\n");

    return 0;
}
