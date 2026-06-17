/*
 * Q88 — Remove spaces from string
 * Companies: Microsoft, Adobe, Paytm
 *
 * Problem: Read a line of text and print it again with all space
 *          characters removed.
 *
 * Sample input:
 *   h e l l o   world
 * Sample output:
 *   Without spaces: helloworld
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q88_remove_spaces.c
 */

#include <stdio.h>   /* printf, fgets */

#define MAX 1000     /* longest line we can read (incl. '\0') */

int main(void)
{
    char line[MAX];
    char result[MAX];   /* a fresh box to build the space-free string */

    printf("Enter a string: ");

    /* fgets reads the whole line WITH spaces and protects buffer bounds. */
    if (fgets(line, MAX, stdin) == NULL) {
        printf("No input given.\n");
        return 0;
    }

    /*
     * Build the result by copying every character that is NOT a space.
     * 'j' tracks the next free slot in result, so the kept characters get
     * packed together with no gaps.
     */
    int j = 0;
    for (int i = 0; line[i] != '\0'; i++) {
        char c = line[i];

        if (c == '\n') {     /* drop the trailing newline fgets appends */
            continue;
        }
        if (c == ' ') {      /* skip plain space characters */
            continue;
        }

        result[j] = c;       /* keep this character */
        j++;
    }

    result[j] = '\0';        /* close the new string with the end marker */

    printf("Without spaces: %s\n", result);

    return 0;
}
