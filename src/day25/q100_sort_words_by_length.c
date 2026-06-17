/*
 * Q100 — Sort words by length
 * Companies: Amazon, Deloitte, Capgemini
 *
 * Problem: Read several words and print them ordered from shortest to longest.
 *
 * Sample input:
 *   How many words? 5
 *   Enter 5 words:
 *   the quick brown fox jumps
 * Sample output:
 *   Words sorted by length:
 *   the (3)
 *   fox (3)
 *   quick (5)
 *   brown (5)
 *   jumps (5)
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q100_sort_words_by_length.c
 *
 * Note: implemented WITHOUT <string.h> — length and copy done by hand.
 */

#include <stdio.h>

#define MAX 50   /* how many words we can hold */
#define LEN 50   /* longest word (49 letters + the '\0' stop sign) */

/* my_strlen — count characters by hand (constraint: no strlen()). */
static int my_strlen(const char *s)
{
    int len = 0;
    while (s[len] != '\0') {
        len++;
    }
    return len;
}

/* my_strcpy — copy src into dst by hand (no strcpy()). */
static void my_strcpy(char *dst, const char *src)
{
    int i = 0;
    while (src[i] != '\0') {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

int main(void)
{
    char words[MAX][LEN];
    char temp[LEN];
    int lengths[MAX];   /* precomputed length of each word */
    int n = 0;
    int i, j;

    printf("How many words? ");
    if (scanf("%d", &n) != 1 || n < 0 || n > MAX) {
        printf("Invalid count. Must be between 0 and %d.\n", MAX);
        return 0;
    }

    printf("Enter %d words:\n", n);
    for (i = 0; i < n; i++) {
        if (scanf("%49s", words[i]) != 1) {
            printf("Invalid input.\n");
            return 0;
        }
        lengths[i] = my_strlen(words[i]);  /* compute once, reuse while sorting */
    }

    /*
     * Bubble sort by length: a longer word "sinks" to the right. We compare the
     * cached lengths instead of measuring repeatedly. Using strict '>' keeps
     * equal-length words in their original relative order (stable).
     */
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (lengths[j] > lengths[j + 1]) {
                /* swap the word strings */
                my_strcpy(temp, words[j]);
                my_strcpy(words[j], words[j + 1]);
                my_strcpy(words[j + 1], temp);

                /* swap the matching cached lengths */
                int t = lengths[j];
                lengths[j] = lengths[j + 1];
                lengths[j + 1] = t;
            }
        }
    }

    printf("Words sorted by length:\n");
    for (i = 0; i < n; i++) {
        printf("%s (%d)\n", words[i], lengths[i]);
    }

    return 0;
}
