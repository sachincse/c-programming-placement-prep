/*
 * Q92 — Find maximum occurring character
 * Companies: Microsoft, Adobe, Paytm
 *
 * Problem: Read a line of text (may contain spaces) and print the character
 *          that appears most often, along with how many times it appears.
 *          On a tie, the character that appears earliest in the text wins.
 *
 * Sample input:
 *   test stream
 * Sample output:
 *   Maximum occurring character: 't' (appears 3 times)
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q92_max_occurring_char.c
 */

#include <stdio.h>

#define MAX 100          /* maximum line length (plus the '\0') */
#define NUM_ASCII 256    /* one slot per possible char value */

int main(void)
{
    char line[MAX];

    printf("Enter a line of text: ");
    /* The text may contain spaces, so we use fgets to read the whole line
     * instead of %s (which would stop at the first space). fgets also keeps
     * us safe by never reading more than MAX-1 characters. */
    if (fgets(line, MAX, stdin) == NULL) {
        printf("No input read.\n");
        return 0;
    }

    /* fgets keeps the trailing newline when there is room. Strip it so it is
     * not counted as a character. We scan to the '\0' by hand (no strlen). */
    int i;
    for (i = 0; line[i] != '\0'; i++) {
        if (line[i] == '\n') {
            line[i] = '\0';
            break;
        }
    }

    /* count[c] = how many times char c appears. first_pos[c] = index of its
     * first appearance, used to break ties in favour of the earliest char. */
    int count[NUM_ASCII] = {0};
    int first_pos[NUM_ASCII];
    for (i = 0; i < NUM_ASCII; i++) {
        first_pos[i] = -1;   /* -1 means "not seen yet" */
    }

    /* Tally every character and remember where each first appeared. */
    for (i = 0; line[i] != '\0'; i++) {
        unsigned char c = (unsigned char) line[i];
        if (first_pos[c] == -1) {
            first_pos[c] = i;
        }
        count[c]++;
    }

    /* Find the character with the highest count. On a tie (equal counts),
     * prefer the one whose first appearance came earlier in the line. */
    int best = -1;   /* index into the tables of the current winner */
    for (i = 0; i < NUM_ASCII; i++) {
        if (count[i] == 0) {
            continue;    /* this character never appeared */
        }
        if (best == -1 ||
            count[i] > count[best] ||
            (count[i] == count[best] && first_pos[i] < first_pos[best])) {
            best = i;
        }
    }

    if (best == -1) {
        printf("No characters in the input.\n");
    } else {
        printf("Maximum occurring character: '%c' (appears %d times)\n",
               (char) best, count[best]);
    }

    return 0;
}
