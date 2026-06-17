/*
 * Q98 — Find common characters in strings
 * Companies: Microsoft, Adobe, Paytm
 *
 * Problem: Read two words and print every distinct character that appears in
 *          BOTH words (the set intersection of their characters).
 *
 * Sample input:
 *   Word A: programming
 *   Word B: gaming
 * Sample output:
 *   Common characters: g r a m i n
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q98_common_characters.c
 *
 * Note: implemented WITHOUT <string.h> — we measure length by hand.
 */

#include <stdio.h>

#define MAX 100  /* maximum characters per word (incl. '\0') */

/*
 * my_strlen — count characters by hand (constraint: no strlen()).
 * Walk until the terminating null byte and report how many we passed.
 */
static int my_strlen(const char *s)
{
    int len = 0;
    while (s[len] != '\0') {
        len++;
    }
    return len;
}

int main(void)
{
    char a[MAX];   /* first word  */
    char b[MAX];   /* second word */
    int i, j;

    /* %s reads a single word and stops at whitespace; width guards the buffer. */
    printf("Word A: ");
    if (scanf("%99s", a) != 1) {
        printf("Invalid input.\n");
        return 0;
    }
    printf("Word B: ");
    if (scanf("%99s", b) != 1) {
        printf("Invalid input.\n");
        return 0;
    }

    int lenA = my_strlen(a);
    int lenB = my_strlen(b);

    /*
     * "printed" remembers which characters we have already shown, indexed by
     * the character's ASCII code. This makes each common character appear only
     * once even when it repeats (e.g. the two 'm's in "programming").
     */
    int printed[256] = {0};
    int found = 0;

    printf("Common characters:");
    for (i = 0; i < lenA; i++) {
        unsigned char c = (unsigned char) a[i];

        if (printed[c]) {
            continue;  /* already reported this character */
        }

        /* Does this character also occur somewhere in word B? */
        int inB = 0;
        for (j = 0; j < lenB; j++) {
            if (b[j] == a[i]) {
                inB = 1;
                break;
            }
        }

        if (inB) {
            printf(" %c", a[i]);
            printed[c] = 1;  /* don't print it again */
            found = 1;
        }
    }
    if (!found) {
        printf(" (none)");
    }
    printf("\n");

    return 0;
}
