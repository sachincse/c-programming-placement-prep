/*
 * Q93 — Check string rotation
 * Companies: Microsoft, Adobe, Paytm
 *
 * Problem: Given two strings, check whether the second string is a
 *          rotation of the first (e.g. "waterbottle" rotated gives
 *          "erbottlewat").
 *
 * Sample input:
 *   Enter first string: waterbottle
 *   Enter second string: erbottlewat
 * Sample output:
 *   "erbottlewat" IS a rotation of "waterbottle"
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q93_string_rotation.c
 */

#include <stdio.h>   /* printf, scanf */

#define MAX 100      /* maximum characters per string (excluding '\0') */

/*
 * Compute string length by hand (the classic "without strlen()" rule).
 * We walk until the terminating '\0' and count the steps.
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
 * Check whether 'rot' is a rotation of 'original'.
 *
 * KEY IDEA: a rotation of a string always appears as a substring of the
 * original string concatenated with itself. For example, doubling
 * "waterbottle" -> "waterbottlewaterbottle" contains "erbottlewat".
 *
 * We avoid building the doubled string in memory. Instead, for every
 * possible starting offset in 'original', we compare 'rot' against the
 * doubled-original characters accessed via the modulo trick:
 *   original[(start + k) % n]
 *
 * Returns 1 if it is a rotation, 0 otherwise.
 */
static int is_rotation(const char *original, const char *rot)
{
    int n = my_length(original);
    int m = my_length(rot);

    /* Rotations must have the same length to match. */
    if (n != m) {
        return 0;
    }

    /* Two empty strings are trivially rotations of each other. */
    if (n == 0) {
        return 1;
    }

    /* Try every starting position in the (conceptually) doubled string. */
    for (int start = 0; start < n; start++) {
        int matched = 1;  /* assume match until a character disagrees */
        for (int k = 0; k < n; k++) {
            if (original[(start + k) % n] != rot[k]) {
                matched = 0;
                break;
            }
        }
        if (matched) {
            return 1;
        }
    }
    return 0;
}

int main(void)
{
    char first[MAX + 1];   /* +1 leaves room for the '\0' terminator */
    char second[MAX + 1];

    /*
     * These are single words (no spaces), so %s is appropriate.
     * The width limit %100s prevents writing past the buffer.
     */
    printf("Enter first string: ");
    if (scanf("%100s", first) != 1) {
        printf("Failed to read first string.\n");
        return 0;
    }

    printf("Enter second string: ");
    if (scanf("%100s", second) != 1) {
        printf("Failed to read second string.\n");
        return 0;
    }

    if (is_rotation(first, second)) {
        printf("\"%s\" IS a rotation of \"%s\"\n", second, first);
    } else {
        printf("\"%s\" is NOT a rotation of \"%s\"\n", second, first);
    }

    return 0;
}
