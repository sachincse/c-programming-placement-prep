/*
 * Q94 — Compress a string (run-length encoding)
 * Companies: Microsoft, Adobe, Paytm
 *
 * Problem: Compress a string by replacing each run of repeated characters
 *          with the character followed by its count (e.g. "aaabb" -> "a3b2").
 *
 * Sample input:
 *   Enter a string: aaabbbcccd
 * Sample output:
 *   Compressed: a3b3c3d1
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q94_compress_string.c
 */

#include <stdio.h>   /* printf, fgets */

#define MAX 100      /* maximum input characters (excluding '\0') */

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
 * Append an integer to 'out' starting at index *pos, advancing *pos.
 * We do this by hand instead of sprintf to keep the program dependency-free
 * and to show how digit-to-character conversion works.
 *
 * 'cap' is the number of usable slots in 'out' (excluding the final '\0').
 * The function guards every write so it never overflows the buffer.
 */
static void append_int(char *out, int *pos, int cap, int value)
{
    /* Run-length counts are always >= 1, but handle 0 defensively. */
    if (value == 0) {
        if (*pos < cap) {
            out[(*pos)++] = '0';
        }
        return;
    }

    /* Extract digits in reverse order into a small temporary buffer. */
    char digits[12];   /* enough for any 32-bit int */
    int d = 0;
    while (value > 0) {
        digits[d++] = (char)('0' + (value % 10));
        value /= 10;
    }

    /* Write the digits back in correct (forward) order. */
    while (d > 0) {
        d--;
        if (*pos < cap) {
            out[(*pos)++] = digits[d];
        }
    }
}

/*
 * Build the run-length compressed form of 'in' into 'out'.
 * 'out_cap' is the capacity of 'out' including space for the '\0'.
 */
static void compress(const char *in, char *out, int out_cap)
{
    int n = my_length(in);
    int pos = 0;                 /* next free index in 'out' */
    int usable = out_cap - 1;    /* reserve one slot for '\0' */

    int i = 0;
    while (i < n) {
        char current = in[i];
        int count = 1;

        /* Count how long the current run of 'current' is. */
        while (i + count < n && in[i + count] == current) {
            count++;
        }

        /* Write the character, then its run length. */
        if (pos < usable) {
            out[pos++] = current;
        }
        append_int(out, &pos, usable, count);

        i += count;  /* jump past the whole run */
    }

    out[pos] = '\0';  /* terminate the result */
}

int main(void)
{
    char input[MAX + 1];
    /* Compressed output can be longer than the input in the worst case
     * (e.g. "abc" -> "a1b1c1"), so give it generous room. */
    char output[3 * MAX + 1];

    printf("Enter a string: ");

    /* fgets reads a full line; the string may contain spaces. */
    if (fgets(input, (int)sizeof(input), stdin) == NULL) {
        printf("Failed to read input.\n");
        return 0;
    }

    /* Strip the trailing newline that fgets keeps, if present. */
    int len = my_length(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    compress(input, output, (int)sizeof(output));

    printf("Compressed: %s\n", output);

    return 0;
}
