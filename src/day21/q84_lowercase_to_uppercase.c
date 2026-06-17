/*
 * Q84 — Convert lowercase to uppercase
 * Companies: TCS, Infosys, Wipro
 *
 * Problem: Read a line of text and print it with every lowercase letter
 *          converted to uppercase. Other characters stay unchanged.
 *
 * Sample input:
 *   Hello World 123
 * Sample output:
 *   HELLO WORLD 123
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q84_lowercase_to_uppercase.c
 */

#include <stdio.h>

#define MAX 100  /* capacity including the terminating '\0' */

int main(void)
{
    char text[MAX];

    printf("Enter a line of text: ");

    /* fgets reads the full line (with spaces) and respects the buffer size. */
    if (fgets(text, MAX, stdin) == NULL) {
        printf("No input read.\n");
        return 0;
    }

    /*
     * Convert in place, walking to the string terminator '\0'.
     *
     * In ASCII, lowercase 'a'..'z' sit exactly 32 positions AFTER the
     * matching uppercase 'A'..'Z' (because 'a' - 'A' == 32). So to make a
     * lowercase letter uppercase we subtract 32. We do this by hand instead
     * of calling toupper() so the underlying idea is visible.
     */
    for (int i = 0; text[i] != '\0'; i++) {
        char c = text[i];
        if (c >= 'a' && c <= 'z') {
            text[i] = (char)(c - 32);
        }
        /* Non-lowercase chars (spaces, digits, already-uppercase) untouched. */
    }

    printf("%s", text);  /* fgets kept the newline, so no extra '\n' needed */
    return 0;
}
