/*
 * Q109 — Create library management system
 * Companies: TCS, Accenture, Cognizant
 *
 * Problem: Menu-driven in-memory library that stores books in an array of
 *          structs; add a book, list all, borrow, return, and search by title.
 *
 * Sample input:
 *   1
 *   The C Programming Language
 *   Ritchie
 *   3
 *   1
 *   0
 * Sample output:
 *   Added book #1.
 *   You borrowed 'The C Programming Language'.
 *   Goodbye!
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q109_library_management.c
 */
#include <stdio.h>
#include <string.h>

#define MAX 100      /* most books our shelf can hold */
#define LEN 60       /* most letters in a title or author name */

/* A "struct" groups several pieces of info about ONE book together. */
struct Book {
    int  id;             /* a number that names this book */
    char title[LEN];     /* the book's name */
    char author[LEN];    /* who wrote it */
    int  available;      /* 1 = on the shelf, 0 = borrowed */
};

int main(void)
{
    struct Book shelf[MAX]; /* our whole library lives in this array */
    int count = 0;          /* how many books we have so far */
    int choice;             /* which menu option the user picked */

    do {
        /* Show the menu every time we loop back here. */
        printf("\n--- Library Menu ---\n");
        printf("1. Add book\n");
        printf("2. List books\n");
        printf("3. Borrow book\n");
        printf("4. Return book\n");
        printf("5. Search by title\n");
        printf("0. Exit\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1) return 0; /* stop on bad input */

        if (choice == 1) {
            if (count >= MAX) {
                printf("Shelf is full!\n");
            } else {
                struct Book b;
                b.id = count + 1;          /* simple auto id */
                b.available = 1;           /* new books start on the shelf */
                printf("Enter title: ");
                scanf(" %59[^\n]", b.title);   /* read a whole line of text */
                printf("Enter author: ");
                scanf(" %59[^\n]", b.author);
                shelf[count] = b;          /* drop the book into the array */
                count++;
                printf("Added book #%d.\n", b.id);
            }
        } else if (choice == 2) {
            if (count == 0) {
                printf("No books yet.\n");
            } else {
                printf("ID | Title | Author | Status\n");
                for (int i = 0; i < count; i++) {
                    printf("%d | %s | %s | %s\n",
                           shelf[i].id, shelf[i].title, shelf[i].author,
                           shelf[i].available ? "Available" : "Borrowed");
                }
            }
        } else if (choice == 3) {
            int id, found = 0;
            printf("Enter book id to borrow: ");
            scanf("%d", &id);
            for (int i = 0; i < count; i++) {
                if (shelf[i].id == id) {
                    found = 1;
                    if (shelf[i].available) {
                        shelf[i].available = 0;
                        printf("You borrowed '%s'.\n", shelf[i].title);
                    } else {
                        printf("Sorry, already borrowed.\n");
                    }
                }
            }
            if (!found) printf("No book with id %d.\n", id);
        } else if (choice == 4) {
            int id, found = 0;
            printf("Enter book id to return: ");
            scanf("%d", &id);
            for (int i = 0; i < count; i++) {
                if (shelf[i].id == id) {
                    found = 1;
                    shelf[i].available = 1;
                    printf("Returned '%s'.\n", shelf[i].title);
                }
            }
            if (!found) printf("No book with id %d.\n", id);
        } else if (choice == 5) {
            char key[LEN];
            int found = 0;
            printf("Enter title to search: ");
            scanf(" %59[^\n]", key);
            for (int i = 0; i < count; i++) {
                if (strcmp(shelf[i].title, key) == 0) {
                    printf("Found #%d by %s (%s).\n",
                           shelf[i].id, shelf[i].author,
                           shelf[i].available ? "Available" : "Borrowed");
                    found = 1;
                }
            }
            if (!found) printf("Title not found.\n");
        } else if (choice == 0) {
            printf("Goodbye!\n");
        } else {
            printf("Unknown option.\n");
        }
    } while (choice != 0);

    return 0;
}
