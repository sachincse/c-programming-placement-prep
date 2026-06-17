/*
 * Q82 — Reverse a string
 * Companies: Microsoft, Adobe, Paytm
 *
 * Problem: Read a line of text and print it in reverse order
 *          (last character first).
 *
 * Sample input:
 *   hello
 * Sample output:
 *   Reversed: olleh
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q82_reverse_string.c
 */

#include <stdio.h>

#define MAX 100  /* capacity including the terminating '\0' */

int main(void)
{
    char text[MAX];

    printf("Enter a line of text: ");

    /* fgets handles spaces and guards the buffer bound automatically. */
    if (fgets(text, MAX, stdin) == NULL) {
        printf("No input read.\n");
        return 0;
    }

    /*
     * Step 1: find the real length by walking to the end. We treat both
     * '\n' (added by fgets) and '\0' as "end of text". We compute the length
     * by hand instead of strlen() so the logic stays visible.
     */
    int length = 0;
    while (text[length] != '\0' && text[length] != '\n') {
        length++;
    }

    /* Trim the trailing newline so it is not part of the reversed text. */
    text[length] = '\0';

    /*
     * Step 2: reverse in place by swapping the outer pair of characters
     * and moving inward. i starts at the front, j at the back, and we stop
     * when they meet in the middle.
     */
    int i = 0;
    int j = length - 1;
    while (i < j) {
        char temp = text[i];  /* classic three-step swap */
        text[i] = text[j];
        text[j] = temp;
        i++;
        j--;
    }

    printf("Reversed: %s\n", text);
    return 0;
}
