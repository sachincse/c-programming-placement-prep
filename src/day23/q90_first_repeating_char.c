/*
 * Q90 — Find first repeating character
 * Companies: Microsoft, Adobe, Paytm
 *
 * Problem: Read a word and print the first character that appears more than
 *          once. "First" means the one whose *first* occurrence is leftmost.
 *
 * Sample input:
 *   geeksforgeeks
 * Sample output:
 *   First repeating character: g
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q90_first_repeating_char.c
 */

#include <stdio.h>

#define MAX 100          /* maximum characters we will read (plus the '\0') */
#define NUM_ASCII 256    /* one slot for every possible char value (0..255) */

int main(void)
{
    char word[MAX];

    printf("Enter a word (no spaces): ");
    if (scanf("%99s", word) != 1) {   /* width guard prevents buffer overflow */
        printf("No input read.\n");
        return 0;
    }

    /* count[c] = number of times character c occurs in the whole word. */
    int count[NUM_ASCII] = {0};

    /* First pass: tally every character. */
    int i;
    for (i = 0; word[i] != '\0'; i++) {
        unsigned char c = (unsigned char) word[i];
        count[c]++;
    }

    /* Second pass: the first char (scanning left to right) whose total count
     * is at least 2 is the answer. Because we scan in order, the very first
     * such hit is the one whose first appearance is leftmost. */
    int found_index = -1;
    for (i = 0; word[i] != '\0'; i++) {
        unsigned char c = (unsigned char) word[i];
        if (count[c] >= 2) {
            found_index = i;
            break;
        }
    }

    if (found_index == -1) {
        printf("No repeating character (every character is unique).\n");
    } else {
        printf("First repeating character: %c\n", word[found_index]);
    }

    return 0;
}
