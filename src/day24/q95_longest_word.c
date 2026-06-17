/*
 * Q95 — Find longest word
 * Companies: TCS, Infosys, Wipro
 *
 * Problem: Read a sentence and print the longest word in it
 *          (the word with the most characters).
 *
 * Sample input:
 *   Enter a sentence: the quick brown elephant jumped
 * Sample output:
 *   Longest word: elephant (8 letters)
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q95_longest_word.c
 */

#include <stdio.h>   /* printf, fgets */

#define MAX 100      /* maximum sentence length (excluding '\0') */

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
 * A character is treated as a word separator if it is a space, tab, or
 * the newline that may remain in the buffer. Everything else counts as
 * part of a word. We avoid <ctype.h> to keep the logic explicit.
 */
static int is_separator(char c)
{
    return (c == ' ' || c == '\t' || c == '\n');
}

int main(void)
{
    char sentence[MAX + 1];

    printf("Enter a sentence: ");

    /* A sentence has spaces, so we must use fgets, not %s. */
    if (fgets(sentence, (int)sizeof(sentence), stdin) == NULL) {
        printf("Failed to read input.\n");
        return 0;
    }

    int n = my_length(sentence);

    /*
     * We scan the string once, tracking the start index and length of the
     * current word. Whenever we hit a separator we close off the current
     * word and compare it against the best (longest) one found so far.
     */
    int best_start = 0;   /* start index of the longest word */
    int best_len = 0;     /* length of the longest word */

    int cur_start = 0;    /* start index of the current word */
    int cur_len = 0;      /* length of the current word so far */

    for (int i = 0; i <= n; i++) {
        /* Treat the final '\0' the same as a separator so the last word
         * also gets evaluated. */
        char c = sentence[i];
        if (c == '\0' || is_separator(c)) {
            /* End of a word (if we were inside one). */
            if (cur_len > best_len) {
                best_len = cur_len;
                best_start = cur_start;
            }
            cur_len = 0;          /* reset for the next word */
            cur_start = i + 1;    /* next word may start after this char */
        } else {
            cur_len++;            /* extend the current word */
        }
    }

    if (best_len == 0) {
        printf("No words found.\n");
    } else {
        /* Print exactly best_len characters starting at best_start using
         * the precision form %.*s, which never reads past the word. */
        printf("Longest word: %.*s (%d letters)\n",
               best_len, &sentence[best_start], best_len);
    }

    return 0;
}
