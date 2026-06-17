/*
 * Q120 — Develop complete mini project using arrays, strings and functions
 * Companies: Amazon, Deloitte, Capgemini
 *
 * Problem: A complete "Contact Book" mini project that ties together arrays,
 *          strings and functions. It stores contacts (name, phone, email) in
 *          an array of structs and offers add, list, search-by-name (case
 *          handled by hand), delete, and a summary report. All string helpers
 *          (length, copy, lowercase, prefix-match) are written by hand to
 *          honour the "without library string funcs" learning constraint.
 *
 * Sample input:
 *   1                 (Add contact)
 *   Bob Marley        (name with spaces)
 *   9998887776        (phone, single word)
 *   bob@mail.com      (email, single word)
 *   3                 (Search by name prefix)
 *   bob               (prefix, case-insensitive)
 *   6                 (Exit)
 * Sample output:
 *   Match -> Name: Bob Marley | Phone: 9998887776 | Email: bob@mail.com
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q120_complete_mini_project.c
 */

#include <stdio.h>   /* printf, scanf, fgets, getchar */

#define MAX_CONTACTS 100   /* capacity of the contact array        */
#define NAME_LEN     50    /* max characters for a contact name    */
#define PHONE_LEN    20    /* max characters for a phone number    */
#define EMAIL_LEN    50    /* max characters for an email address  */

/*
 * One contact record. Name may have spaces; phone and email are single
 * "words" (no spaces), so we read those with %s but the name with fgets.
 */
struct Contact {
    char name[NAME_LEN];
    char phone[PHONE_LEN];
    char email[EMAIL_LEN];
};

/* ---------- hand-written string helpers (no <string.h>) ---------- */

/* my_strlen — count characters up to the '\0'. */
static int my_strlen(const char s[])
{
    int n = 0;
    while (s[n] != '\0') {
        n++;
    }
    return n;
}

/*
 * to_lower_char — fold one ASCII letter to lowercase by hand.
 * If 'A'..'Z', shift by the gap between 'a' and 'A'; else leave it.
 */
static char to_lower_char(char c)
{
    if (c >= 'A' && c <= 'Z') {
        return (char)(c + ('a' - 'A'));
    }
    return c;
}

/*
 * prefix_match_ci — does 'text' start with 'prefix', case-insensitively?
 * Returns 1 if yes, 0 otherwise. We compare lowercased characters until
 * the prefix ends; if every prefix char matched, it is a prefix.
 */
static int prefix_match_ci(const char text[], const char prefix[])
{
    int i = 0;
    while (prefix[i] != '\0') {
        /* if text ran out first, prefix cannot match */
        if (text[i] == '\0') {
            return 0;
        }
        if (to_lower_char(text[i]) != to_lower_char(prefix[i])) {
            return 0;
        }
        i++;
    }
    return 1;   /* reached end of prefix with all matches */
}

/*
 * my_strcpy — copy src into dst by hand, but never overflow dst.
 * 'size' is the total capacity of dst (including room for '\0').
 */
static void my_strcpy(char dst[], const char src[], int size)
{
    int i = 0;
    while (src[i] != '\0' && i < size - 1) {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';   /* always terminate */
}

/* ---------- input helpers ---------- */

/* Read a full line (spaces allowed) and strip the trailing newline. */
static void read_line(char buffer[], int size)
{
    if (fgets(buffer, size, stdin) != NULL) {
        int len = my_strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
    } else {
        buffer[0] = '\0';
    }
}

/* Discard leftover input (newline) after a scanf. */
static void clear_stdin(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* discard */
    }
}

/* ---------- feature functions ---------- */

/* Add a new contact. Returns the updated count. */
static int add_contact(struct Contact book[], int count)
{
    if (count >= MAX_CONTACTS) {
        printf("Contact book is full.\n");
        return count;
    }

    printf("Enter name: ");
    read_line(book[count].name, NAME_LEN);   /* name can have spaces */

    printf("Enter phone (no spaces): ");
    if (scanf("%19s", book[count].phone) != 1) {  /* %s = single word */
        clear_stdin();
        printf("Invalid phone. Add cancelled.\n");
        return count;
    }

    printf("Enter email (no spaces): ");
    if (scanf("%49s", book[count].email) != 1) {
        clear_stdin();
        printf("Invalid email. Add cancelled.\n");
        return count;
    }
    clear_stdin();   /* eat newline left by the last %s */

    printf("Contact added.\n");
    return count + 1;
}

/* List all contacts. */
static void list_contacts(const struct Contact book[], int count)
{
    if (count == 0) {
        printf("No contacts stored yet.\n");
        return;
    }
    printf("\n--- Contacts (%d) ---\n", count);
    for (int i = 0; i < count; i++) {
        printf("%d) Name: %s | Phone: %s | Email: %s\n",
               i + 1, book[i].name, book[i].phone, book[i].email);
    }
}

/* Search by case-insensitive name prefix; print all matches. */
static void search_by_name(const struct Contact book[], int count)
{
    char prefix[NAME_LEN];
    printf("Enter name prefix to search: ");
    read_line(prefix, NAME_LEN);

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (prefix_match_ci(book[i].name, prefix)) {
            printf("Match -> Name: %s | Phone: %s | Email: %s\n",
                   book[i].name, book[i].phone, book[i].email);
            found++;
        }
    }
    if (found == 0) {
        printf("No contacts match '%s'.\n", prefix);
    } else {
        printf("(%d match(es) found.)\n", found);
    }
}

/*
 * delete_contact — remove the contact at a 1-based position chosen by the
 * user, shifting later contacts left so the array stays contiguous.
 * Returns the updated count.
 */
static int delete_contact(struct Contact book[], int count)
{
    if (count == 0) {
        printf("Nothing to delete.\n");
        return count;
    }
    int pos;
    printf("Enter contact number to delete (1-%d): ", count);
    if (scanf("%d", &pos) != 1) {
        clear_stdin();
        printf("Invalid input.\n");
        return count;
    }
    clear_stdin();

    if (pos < 1 || pos > count) {
        printf("Out of range.\n");
        return count;
    }

    /* shift every element after the deleted one back by one slot */
    for (int i = pos - 1; i < count - 1; i++) {
        my_strcpy(book[i].name,  book[i + 1].name,  NAME_LEN);
        my_strcpy(book[i].phone, book[i + 1].phone, PHONE_LEN);
        my_strcpy(book[i].email, book[i + 1].email, EMAIL_LEN);
    }
    printf("Contact deleted.\n");
    return count - 1;
}

/* Print a small summary report. */
static void summary(const struct Contact book[], int count)
{
    int total_name_chars = 0;
    for (int i = 0; i < count; i++) {
        total_name_chars += my_strlen(book[i].name);
    }
    printf("Summary: %d contact(s), %d total name characters", count,
           total_name_chars);
    if (count > 0) {
        /* integer average is fine for a beginner summary */
        printf(", avg name length %d", total_name_chars / count);
    }
    printf(".\n");
}

int main(void)
{
    struct Contact book[MAX_CONTACTS];  /* in-memory contact array */
    int count = 0;
    int choice;

    printf("=== Contact Book (Complete Mini Project) ===\n");

    while (1) {
        printf("\n1. Add contact\n"
               "2. List contacts\n"
               "3. Search by name prefix\n"
               "4. Delete contact\n"
               "5. Summary report\n"
               "6. Exit\n"
               "Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            clear_stdin();
            printf("Please enter a number.\n");
            continue;
        }
        clear_stdin();

        switch (choice) {
            case 1:
                count = add_contact(book, count);
                break;
            case 2:
                list_contacts(book, count);
                break;
            case 3:
                search_by_name(book, count);
                break;
            case 4:
                count = delete_contact(book, count);
                break;
            case 5:
                summary(book, count);
                break;
            case 6:
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice. Try 1-6.\n");
                break;
        }
    }
}
