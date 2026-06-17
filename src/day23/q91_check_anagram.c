/*
 * Q91 — Check anagram strings
 * Companies: Microsoft, Adobe, Paytm
 *
 * Problem: Two words are anagrams if one can be rearranged to form the other
 *          (same letters, same counts). Read two words and report whether
 *          they are anagrams. (Comparison here is case-sensitive.)
 *
 * Sample input:
 *   listen
 *   silent
 * Sample output:
 *   "listen" and "silent" ARE anagrams.
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q91_check_anagram.c
 */

#include <stdio.h>

#define MAX 100          /* maximum characters per word (plus the '\0') */
#define NUM_ASCII 256    /* one slot per possible char value */

/* Count characters of 'str' into the freq[] array.
 * We increment a slot for each character; we do NOT use strlen — the loop
 * stops on its own at the '\0' terminator. Returns the length of the word. */
static int tally(const char *str, int freq[])
{
    int len = 0;
    while (str[len] != '\0') {
        unsigned char c = (unsigned char) str[len];
        freq[c]++;
        len++;
    }
    return len;
}

int main(void)
{
    char a[MAX];
    char b[MAX];

    printf("Enter first word:  ");
    if (scanf("%99s", a) != 1) {       /* width guard avoids overflow */
        printf("No input read.\n");
        return 0;
    }
    printf("Enter second word: ");
    if (scanf("%99s", b) != 1) {
        printf("No input read.\n");
        return 0;
    }

    /* Build a frequency table for each word. If the two tables match exactly,
     * the words use the same letters the same number of times => anagrams. */
    int freqA[NUM_ASCII] = {0};
    int freqB[NUM_ASCII] = {0};

    int lenA = tally(a, freqA);
    int lenB = tally(b, freqB);

    int are_anagrams = 1;   /* assume yes, then try to disprove */

    /* Quick reject: different lengths can never be anagrams. */
    if (lenA != lenB) {
        are_anagrams = 0;
    } else {
        /* Compare the two frequency tables slot by slot. */
        int i;
        for (i = 0; i < NUM_ASCII; i++) {
            if (freqA[i] != freqB[i]) {
                are_anagrams = 0;
                break;
            }
        }
    }

    if (are_anagrams) {
        printf("\"%s\" and \"%s\" ARE anagrams.\n", a, b);
    } else {
        printf("\"%s\" and \"%s\" are NOT anagrams.\n", a, b);
    }

    return 0;
}
