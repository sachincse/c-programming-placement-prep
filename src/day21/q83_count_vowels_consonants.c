/*
 * Q83 — Count vowels and consonants
 * Companies: TCS, Infosys, Wipro
 *
 * Problem: Read a line of text and count how many vowels (a,e,i,o,u)
 *          and how many consonants it contains (ignore spaces, digits
 *          and punctuation).
 *
 * Sample input:
 *   Hello World
 * Sample output:
 *   Vowels     = 3
 *   Consonants = 7
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q83_count_vowels_consonants.c
 */

#include <stdio.h>

#define MAX 100  /* capacity including the terminating '\0' */

int main(void)
{
    char text[MAX];

    printf("Enter a line of text: ");

    /* fgets so sentences with spaces are read correctly and safely. */
    if (fgets(text, MAX, stdin) == NULL) {
        printf("No input read.\n");
        return 0;
    }

    int vowels = 0;
    int consonants = 0;

    /*
     * Walk through every character until the string terminator '\0'.
     * (A C string is an array of chars ending in '\0'.)
     */
    for (int i = 0; text[i] != '\0'; i++) {
        char c = text[i];

        /*
         * Normalise to lowercase so 'A' and 'a' are treated the same.
         * 'A'..'Z' are 65..90 and 'a'..'z' are 97..122 in ASCII; adding
         * 32 (= 'a' - 'A') converts an uppercase letter to lowercase.
         */
        if (c >= 'A' && c <= 'Z') {
            c = (char)(c + 32);
        }

        /* Only count actual alphabet letters; skip spaces, digits, etc. */
        if (c >= 'a' && c <= 'z') {
            if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
                vowels++;
            } else {
                consonants++;
            }
        }
    }

    printf("Vowels     = %d\n", vowels);
    printf("Consonants = %d\n", consonants);
    return 0;
}
