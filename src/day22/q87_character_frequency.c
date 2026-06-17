/*
 * Q87 — Character frequency
 * Companies: Microsoft, Adobe, Paytm
 *
 * Problem: Read a line of text and print how many times each character
 *          appears in it.
 *
 * Sample input:
 *   hello
 * Sample output:
 *   'e' -> 1
 *   'h' -> 1
 *   'l' -> 2
 *   'o' -> 1
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q87_character_frequency.c
 */

#include <stdio.h>   /* printf, fgets */

#define MAX 1000     /* longest line we can read (incl. '\0') */
#define RANGE 256    /* number of distinct values an unsigned char can hold */

int main(void)
{
    char line[MAX];

    printf("Enter a string: ");

    /* fgets keeps spaces and protects the buffer from overflow. */
    if (fgets(line, MAX, stdin) == NULL) {
        printf("No input given.\n");
        return 0;
    }

    /*
     * count[c] holds how many times the character with code c was seen.
     * One slot per possible byte value covers every character. The "= {0}"
     * initialises the whole table to zero before we start counting.
     */
    int count[RANGE] = {0};

    for (int i = 0; line[i] != '\0'; i++) {
        char c = line[i];

        if (c == '\n') {     /* ignore the trailing newline fgets stores */
            continue;
        }

        /*
         * Cast to unsigned char before indexing: plain char may be signed,
         * which would give a negative index for bytes >= 128 and corrupt memory.
         */
        unsigned char index = (unsigned char) c;
        count[index]++;
    }

    /*
     * Walk the table in code order (so the output is sorted by character)
     * and print only the characters that actually appeared.
     */
    printf("Character frequencies:\n");
    for (int code = 0; code < RANGE; code++) {
        if (count[code] > 0) {
            if (code == ' ') {
                printf("'space' -> %d\n", count[code]);
            } else {
                printf("'%c' -> %d\n", code, count[code]);
            }
        }
    }

    return 0;
}
