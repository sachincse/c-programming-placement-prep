/*
 * Q96 — Remove duplicate characters
 * Companies: Microsoft, Adobe, Paytm
 *
 * Problem: Remove duplicate characters from a string, keeping only the
 *          first occurrence of each character (order preserved).
 *
 * Sample input:
 *   Enter a string: programming
 * Sample output:
 *   After removing duplicates: progamin
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q96_remove_duplicate_chars.c
 */

#include <stdio.h>   /* printf, fgets */

#define MAX 100      /* maximum input characters (excluding '\0') */

/*
 * Number of distinct values an (unsigned) char can hold. We use this as
 * the size of our "have we seen this character yet?" lookup table so the
 * solution works for ANY byte value, not just letters.
 */
#define CHAR_RANGE 256

/*
 * Compute string length by hand (no strlen()).
 */
static int my_length(const char *s)
{
    int len = 0;
    while (s[len] != '\0') {
        len++;
    }
    return len;
}

/*
 * Remove duplicates in place inside 'str', preserving the order of first
 * appearance. We keep a boolean table 'seen', indexed by the character's
 * numeric value, so each character lookup is O(1) and the whole pass is
 * O(length).
 *
 * 'write' is the index where the next kept character goes; it only moves
 * forward when we keep a character, so it never gets ahead of 'read'.
 */
static void remove_duplicates(char *str)
{
    int seen[CHAR_RANGE] = {0};  /* 0 = not yet seen, 1 = already seen */
    int n = my_length(str);
    int write = 0;

    for (int read = 0; read < n; read++) {
        /* Cast through unsigned char so a negative char value can't index
         * the array out of bounds. */
        unsigned char uc = (unsigned char)str[read];

        if (!seen[uc]) {
            seen[uc] = 1;              /* mark this character as encountered */
            str[write++] = str[read];  /* keep it */
        }
        /* If already seen, we simply skip it (do not advance 'write'). */
    }

    str[write] = '\0';  /* terminate the de-duplicated string */
}

int main(void)
{
    char input[MAX + 1];

    printf("Enter a string: ");

    /* The string may contain spaces, so use fgets rather than %s. */
    if (fgets(input, (int)sizeof(input), stdin) == NULL) {
        printf("Failed to read input.\n");
        return 0;
    }

    /* Strip the trailing newline kept by fgets, if present. */
    int len = my_length(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    remove_duplicates(input);

    printf("After removing duplicates: %s\n", input);

    return 0;
}
