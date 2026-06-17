/*
 * Q86 — Count words in a sentence
 * Companies: TCS, Infosys, Wipro
 *
 * Problem: Read a full line of text and count how many words it contains,
 *          where a word is any run of non-space characters.
 *
 * Sample input:
 *   the quick brown fox
 * Sample output:
 *   Number of words: 4
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q86_count_words.c
 */

#include <stdio.h>   /* printf, fgets */

#define MAX 1000     /* longest sentence we can read (incl. '\0') */

/*
 * is_space: true when the character separates words.
 * We check space, tab and newline so the counter is robust.
 */
static int is_space(char c)
{
    return (c == ' ' || c == '\t' || c == '\n');
}

int main(void)
{
    char line[MAX];

    printf("Enter a sentence: ");

    /*
     * fgets reads the WHOLE line including spaces (unlike %s which stops at
     * the first space) and keeps us safely inside the buffer.
     */
    if (fgets(line, MAX, stdin) == NULL) {
        printf("No input given.\n");
        return 0;
    }

    /*
     * Counting logic: a new word begins each time we step from a gap (or the
     * start of the line) onto a non-space character. We remember whether we
     * are currently standing inside a word.
     */
    int words = 0;        /* how many words found so far */
    int inside_word = 0;  /* 0 = in a gap, 1 = inside a word */

    for (int i = 0; line[i] != '\0'; i++) {
        if (is_space(line[i])) {
            inside_word = 0;          /* a gap ends the current word */
        } else if (!inside_word) {
            inside_word = 1;          /* first non-space after a gap */
            words++;                  /* -> a brand-new word starts here */
        }
        /* already inside a word and still non-space: nothing to do */
    }

    printf("Number of words: %d\n", words);

    return 0;
}
