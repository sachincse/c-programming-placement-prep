/*
 * Q118 — Create mini library system
 * Companies: TCS, Accenture, Cognizant
 *
 * Problem: Build a menu-driven library that stores books (id, title, author,
 *          availability) in an array of structs, and lets the user add books,
 *          list them, issue and return a book, and search by title.
 *
 * Sample input:
 *   1                 (Add book)
 *   The C Language    (title with spaces)
 *   Dennis Ritchie    (author with spaces)
 *   4                 (Issue book)
 *   1                 (book id to issue)
 *   2                 (List books)
 *   6                 (Exit)
 * Sample output:
 *   ID: 1 | Title: The C Language | Author: Dennis Ritchie | Status: Issued
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q118_mini_library_system.c
 */

#include <stdio.h>   /* printf, scanf, fgets, getchar */

#define MAX_BOOKS  100   /* maximum number of books the library can hold */
#define TITLE_LEN  60    /* max characters for a book title              */
#define AUTHOR_LEN 50    /* max characters for an author name            */

/*
 * One book record. "available" is a flag: 1 = on shelf, 0 = issued out.
 */
struct Book {
    int  id;                  /* auto-assigned unique id        */
    char title[TITLE_LEN];    /* title (can contain spaces)     */
    char author[AUTHOR_LEN];  /* author (can contain spaces)    */
    int  available;           /* 1 = available, 0 = issued      */
};

/*
 * my_strlen — string length by hand (constraint: do NOT call strlen()).
 * We simply count characters until the '\0' terminator.
 */
static int my_strlen(const char str[])
{
    int len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

/*
 * str_equal — compare two strings for exact equality WITHOUT strcmp().
 * Returns 1 if identical, 0 otherwise. Walk both until a mismatch or end.
 */
static int str_equal(const char a[], const char b[])
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return 0;          /* characters differ */
        }
        i++;
    }
    /* equal only if BOTH ended at the same spot */
    return a[i] == b[i];
}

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

/* Discard leftover input (the newline) after a scanf. */
static void clear_stdin(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* keep discarding */
    }
}

/* Add a new book; id is the array position + 1. Returns new count. */
static int add_book(struct Book lib[], int count)
{
    if (count >= MAX_BOOKS) {
        printf("Library is full. Cannot add more books.\n");
        return count;
    }
    lib[count].id = count + 1;         /* simple auto-increment id  */
    lib[count].available = 1;          /* new books start available */

    printf("Enter book title: ");
    read_line(lib[count].title, TITLE_LEN);

    printf("Enter author name: ");
    read_line(lib[count].author, AUTHOR_LEN);

    printf("Book added with ID %d.\n", lib[count].id);
    return count + 1;
}

/* List every book with its current availability status. */
static void list_books(const struct Book lib[], int count)
{
    if (count == 0) {
        printf("No books in the library yet.\n");
        return;
    }
    printf("\n--- Library Catalogue (%d) ---\n", count);
    for (int i = 0; i < count; i++) {
        printf("ID: %d | Title: %s | Author: %s | Status: %s\n",
               lib[i].id, lib[i].title, lib[i].author,
               lib[i].available ? "Available" : "Issued");
    }
}

/* Find the array index of a book by id, or -1 if not present. */
static int find_index_by_id(const struct Book lib[], int count, int id)
{
    for (int i = 0; i < count; i++) {
        if (lib[i].id == id) {
            return i;
        }
    }
    return -1;
}

/* Issue a book: mark it as not available if currently available. */
static void issue_book(struct Book lib[], int count)
{
    int id;
    printf("Enter book ID to issue: ");
    if (scanf("%d", &id) != 1) {
        clear_stdin();
        printf("Invalid input.\n");
        return;
    }
    clear_stdin();

    int idx = find_index_by_id(lib, count, id);
    if (idx == -1) {
        printf("No book with ID %d.\n", id);
    } else if (!lib[idx].available) {
        printf("Book '%s' is already issued.\n", lib[idx].title);
    } else {
        lib[idx].available = 0;
        printf("Book '%s' issued successfully.\n", lib[idx].title);
    }
}

/* Return a book: mark it available again if it was issued. */
static void return_book(struct Book lib[], int count)
{
    int id;
    printf("Enter book ID to return: ");
    if (scanf("%d", &id) != 1) {
        clear_stdin();
        printf("Invalid input.\n");
        return;
    }
    clear_stdin();

    int idx = find_index_by_id(lib, count, id);
    if (idx == -1) {
        printf("No book with ID %d.\n", id);
    } else if (lib[idx].available) {
        printf("Book '%s' was not issued.\n", lib[idx].title);
    } else {
        lib[idx].available = 1;
        printf("Book '%s' returned successfully.\n", lib[idx].title);
    }
}

/* Search for a book by exact title match (uses str_equal, not strcmp). */
static void search_by_title(const struct Book lib[], int count)
{
    char query[TITLE_LEN];
    printf("Enter exact title to search: ");
    read_line(query, TITLE_LEN);

    for (int i = 0; i < count; i++) {
        if (str_equal(lib[i].title, query)) {
            printf("Found -> ID: %d | Title: %s | Author: %s | Status: %s\n",
                   lib[i].id, lib[i].title, lib[i].author,
                   lib[i].available ? "Available" : "Issued");
            return;
        }
    }
    printf("No book titled '%s' found.\n", query);
}

int main(void)
{
    struct Book lib[MAX_BOOKS];  /* in-memory catalogue    */
    int count = 0;               /* number of books stored */
    int choice;

    printf("=== Mini Library System ===\n");

    while (1) {
        printf("\n1. Add book\n"
               "2. List books\n"
               "3. Search by title\n"
               "4. Issue book\n"
               "5. Return book\n"
               "6. Exit\n"
               "Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            clear_stdin();
            printf("Please enter a number.\n");
            continue;
        }
        clear_stdin();   /* clean newline before any fgets-based read */

        switch (choice) {
            case 1:
                count = add_book(lib, count);
                break;
            case 2:
                list_books(lib, count);
                break;
            case 3:
                search_by_title(lib, count);
                break;
            case 4:
                issue_book(lib, count);
                break;
            case 5:
                return_book(lib, count);
                break;
            case 6:
                printf("Closing library. Bye!\n");
                return 0;
            default:
                printf("Invalid choice. Try 1-6.\n");
                break;
        }
    }
}
