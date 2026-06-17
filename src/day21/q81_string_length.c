/*
 * Q81 — Find string length without strlen()
 * Companies: Microsoft, Adobe, Paytm
 *
 * Problem: Read a line of text and count how many characters it has,
 *          WITHOUT using the library function strlen().
 *
 * Sample input:
 *   Hello World
 * Sample output:
 *   Length = 11
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q81_string_length.c
 */

#include <stdio.h>

#define MAX 100  /* maximum characters we can store (including the '\0') */

int main(void)
{
    char text[MAX];

    printf("Enter a line of text: ");

    /*
     * We use fgets (not %s) because the input may contain spaces,
     * e.g. "Hello World". fgets reads the whole line up to MAX-1 chars
     * and always leaves room for the terminating '\0'.
     */
    if (fgets(text, MAX, stdin) == NULL) {
        printf("No input read.\n");
        return 0;
    }

    /*
     * A C string is just an array of chars ending in '\0'. fgets keeps the
     * trailing newline ('\n') if it fit in the buffer, but that newline is
     * NOT part of the real text. So we count manually, walking forward and
     * stopping at either the newline or the string terminator '\0'.
     */
    int length = 0;
    while (text[length] != '\0' && text[length] != '\n') {
        length++;  /* one more real character seen */
    }

    printf("Length = %d\n", length);
    return 0;
}
