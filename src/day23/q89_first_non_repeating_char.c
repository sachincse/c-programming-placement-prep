/*
 * Q89 — Find first non-repeating character
 * Companies: Microsoft, Adobe, Paytm
 *
 * Problem: Read a word and print the first character that appears exactly
 *          once (left to right). If every character repeats, say so.
 *
 * Sample input:
 *   swiss
 * Sample output:
 *   First non-repeating character: w
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q89_first_non_repeating_char.c
 */

#include <stdio.h>

#define MAX 100          /* maximum characters we will read (plus the '\0') */
#define NUM_ASCII 256    /* one slot for every possible char value (0..255) */

int main(void)
{
    char word[MAX];

    printf("Enter a word (no spaces): ");
    /* %s reads a single word (stops at whitespace). The width MAX-1 prevents
     * overflow because it leaves room for the terminating '\0'. */
    if (scanf("%99s", word) != 1) {
        printf("No input read.\n");
        return 0;
    }

    /* count[c] will hold how many times character c appears in the word.
     * Using the character's value as an index gives us O(n) counting without
     * any nested loops. We initialise every slot to 0. */
    int count[NUM_ASCII] = {0};

    /* First pass: count every character. We use the char as an unsigned value
     * so negative chars (values > 127 on signed-char systems) index safely. */
    int i;
    for (i = 0; word[i] != '\0'; i++) {
        unsigned char c = (unsigned char) word[i];
        count[c]++;
    }

    /* Second pass: walk left to right; the first char whose count is 1 wins. */
    int found_index = -1;   /* -1 means "not found yet" */
    for (i = 0; word[i] != '\0'; i++) {
        unsigned char c = (unsigned char) word[i];
        if (count[c] == 1) {
            found_index = i;
            break;          /* leftmost match found — stop immediately */
        }
    }

    if (found_index == -1) {
        printf("No non-repeating character (all characters repeat).\n");
    } else {
        printf("First non-repeating character: %c\n", word[found_index]);
    }

    return 0;
}
