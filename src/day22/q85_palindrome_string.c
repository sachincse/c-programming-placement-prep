/*
 * Q85 — Check palindrome string
 * Companies: Microsoft, Adobe, Paytm
 *
 * Problem: Read a word and decide whether it reads the same forwards
 *          and backwards (a palindrome), e.g. "madam".
 *
 * Sample input:
 *   madam
 * Sample output:
 *   "madam" is a palindrome.
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q85_palindrome_string.c
 */

#include <stdio.h>   /* printf, scanf */

#define MAX 100      /* maximum characters we can store (incl. '\0') */

/*
 * my_strlen: count characters until the terminating '\0'.
 * We implement length by hand because this question forbids using strlen().
 */
static int my_strlen(const char str[])
{
    int len = 0;
    while (str[len] != '\0') {   /* walk forward until the null terminator */
        len++;
    }
    return len;
}

int main(void)
{
    char text[MAX];   /* a box to hold the typed word */

    printf("Enter a string: ");

    /*
     * %99s reads ONE word (stops at whitespace) and the width limit leaves
     * room for the '\0', so we never overflow the buffer.
     */
    if (scanf("%99s", text) != 1) {
        printf("No input given.\n");
        return 0;
    }

    int n = my_strlen(text);   /* how many letters the word has */

    /*
     * Two-pointer technique: compare the first and last characters, then
     * move both fingers toward the middle. A single mismatch is enough to
     * prove it is not a palindrome.
     */
    int left = 0;          /* finger pointing at the first letter */
    int right = n - 1;     /* finger pointing at the last letter  */
    int is_palindrome = 1; /* assume "yes" until a mismatch is found */

    while (left < right) {
        if (text[left] != text[right]) {
            is_palindrome = 0;   /* mismatch -> NOT a palindrome */
            break;               /* no need to keep checking */
        }
        left++;
        right--;
    }

    if (is_palindrome) {
        printf("\"%s\" is a palindrome.\n", text);
    } else {
        printf("\"%s\" is NOT a palindrome.\n", text);
    }

    return 0;
}
