/*
 * Q99 — Sort names alphabetically
 * Companies: Amazon, Deloitte, Capgemini
 *
 * Problem: Read a list of names and print them in alphabetical
 *          (dictionary / ascending) order.
 *
 * Sample input:
 *   How many names? 4
 *   Enter 4 names:
 *   Charlie
 *   Alice
 *   delta
 *   Bob
 * Sample output:
 *   Sorted names:
 *   Alice
 *   Bob
 *   Charlie
 *   delta
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q99_sort_names.c
 *
 * Note: implemented WITHOUT <string.h> — compare and copy done by hand.
 */

#include <stdio.h>

#define MAX 50   /* how many names we can hold */
#define LEN 50   /* longest name (49 letters + the '\0' stop sign) */

/*
 * my_strcmp — compare two strings by hand (no strcmp()).
 * Returns negative if a < b, 0 if equal, positive if a > b — like strcmp.
 */
static int my_strcmp(const char *a, const char *b)
{
    int i = 0;
    while (a[i] != '\0' && a[i] == b[i]) {
        i++;
    }
    /* Compare the first differing bytes; cast to unsigned char for a
     * well-defined ordering. */
    return (int) (unsigned char) a[i] - (int) (unsigned char) b[i];
}

/* my_strcpy — copy src into dst by hand (no strcpy()). */
static void my_strcpy(char *dst, const char *src)
{
    int i = 0;
    while (src[i] != '\0') {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

int main(void)
{
    char names[MAX][LEN];
    char temp[LEN];
    int n = 0;
    int i, j;

    printf("How many names? ");
    if (scanf("%d", &n) != 1 || n < 0 || n > MAX) {
        printf("Invalid count. Must be between 0 and %d.\n", MAX);
        return 0;
    }

    printf("Enter %d names:\n", n);
    for (i = 0; i < n; i++) {
        /* %s reads one word per line; width guard (49) keeps us in bounds. */
        if (scanf("%49s", names[i]) != 1) {
            printf("Invalid input.\n");
            return 0;
        }
    }

    /*
     * Bubble sort: repeatedly swap neighbours that are out of dictionary order.
     * Sorting strings is the same idea as sorting numbers — we just compare
     * with my_strcmp instead of the '<' operator.
     */
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (my_strcmp(names[j], names[j + 1]) > 0) {
                my_strcpy(temp, names[j]);
                my_strcpy(names[j], names[j + 1]);
                my_strcpy(names[j + 1], temp);
            }
        }
    }

    printf("Sorted names:\n");
    for (i = 0; i < n; i++) {
        printf("%s\n", names[i]);
    }

    return 0;
}
