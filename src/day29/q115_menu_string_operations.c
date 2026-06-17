/*
 * Q115 — Create menu-driven string operations system
 * Companies: Microsoft, Adobe, Paytm
 *
 * Problem: Build a menu-driven program that stores one string and lets the
 *          user find its length, reverse it, convert case, count vowels, and
 *          check if it is a palindrome — all WITHOUT using strlen() or other
 *          <string.h> helpers (we implement everything by hand).
 *
 * Sample input:
 *   6
 *   madam
 *   1
 *   5
 *   0
 * Sample output:
 *   Stored string: "madam"
 *   Length = 5
 *   "madam" is a palindrome.
 *   Goodbye!
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q115_menu_string_operations.c
 */

#include <stdio.h>

#define MAX 100  /* maximum characters (including the '\0' terminator) */

/*
 * Compute string length by hand (constraint: without strlen()).
 * We walk forward until we hit the null terminator '\0'.
 */
static int my_length(const char str[])
{
    int len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

/* Print the current stored string. */
static void show(const char str[])
{
    printf("Stored string: \"%s\"\n", str);
}

/* Reverse the string in place by swapping outer characters inward. */
static void reverse(char str[])
{
    int len = my_length(str);
    int left = 0;
    int right = len - 1;
    while (left < right) {
        char temp = str[left];
        str[left] = str[right];
        str[right] = temp;
        left++;
        right--;
    }
    printf("Reversed: \"%s\"\n", str);
}

/*
 * Convert lowercase letters to uppercase by hand.
 * WHY by hand: 'a'..'z' are contiguous in ASCII, and uppercase letters sit
 * exactly 32 positions earlier, so subtracting 32 converts the case.
 */
static void to_upper(char str[])
{
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] >= 'a' && str[i] <= 'z') {
            str[i] = (char)(str[i] - 32);
        }
    }
    printf("Uppercase: \"%s\"\n", str);
}

/* Convert uppercase letters to lowercase by adding 32 (reverse of above). */
static void to_lower(char str[])
{
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            str[i] = (char)(str[i] + 32);
        }
    }
    printf("Lowercase: \"%s\"\n", str);
}

/* Count vowels (a, e, i, o, u) in either case. */
static void count_vowels(const char str[])
{
    int count = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        char c = str[i];
        if (c >= 'A' && c <= 'Z') {
            c = (char)(c + 32); /* normalise to lowercase for the check */
        }
        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
            count++;
        }
    }
    printf("Vowel count = %d\n", count);
}

/* Check palindrome by comparing characters from both ends. */
static void check_palindrome(const char str[])
{
    int left = 0;
    int right = my_length(str) - 1;
    while (left < right) {
        if (str[left] != str[right]) {
            printf("\"%s\" is NOT a palindrome.\n", str);
            return;
        }
        left++;
        right--;
    }
    printf("\"%s\" is a palindrome.\n", str);
}

static void print_menu(void)
{
    printf("\n===== String Operations System =====\n");
    printf("1. Show length\n");
    printf("2. Reverse\n");
    printf("3. Convert to UPPERCASE\n");
    printf("4. Convert to lowercase\n");
    printf("5. Check palindrome\n");
    printf("6. Set / change the string\n");
    printf("7. Count vowels\n");
    printf("8. Show stored string\n");
    printf("0. Exit\n");
    printf("Enter your choice: ");
}

int main(void)
{
    char str[MAX] = "";  /* start with an empty string */
    int choice;

    while (1) {
        print_menu();

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        if (choice == 0) {
            printf("Goodbye!\n");
            break;
        }

        if (choice == 6) {
            /* Read a single word with %s (no spaces). We bound it to MAX-1
             * characters so there is always room for the '\0'. */
            printf("Enter a word (no spaces): ");
            if (scanf("%99s", str) != 1) {
                printf("Invalid input.\n");
                break;
            }
            show(str);
            continue;
        }

        switch (choice) {
            case 1:
                printf("Length = %d\n", my_length(str));
                break;
            case 2:
                reverse(str);
                break;
            case 3:
                to_upper(str);
                break;
            case 4:
                to_lower(str);
                break;
            case 5:
                check_palindrome(str);
                break;
            case 7:
                count_vowels(str);
                break;
            case 8:
                show(str);
                break;
            default:
                printf("Unknown choice. Please pick a number from the menu.\n");
                break;
        }
    }

    return 0;
}
