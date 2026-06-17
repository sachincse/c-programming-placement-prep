/*
 * Q112 — Create contact management system
 * Companies: TCS, Accenture, Cognizant
 *
 * Problem: Menu-driven phone book stored in an array of structs;
 *          add a contact, list all, search by name, and delete by name.
 *
 * Sample input:
 *   1
 *   Sachin
 *   9876543210
 *   2
 *   0
 * Sample output:
 *   Contact saved.
 *   1. Sachin - 9876543210
 *   Goodbye!
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q112_contact_management.c
 */
#include <stdio.h>
#include <string.h>

#define MAX 100   /* most contacts we can store */
#define LEN 50     /* most letters in a name or phone */

/* One contact = a name plus a phone number. */
struct Contact {
    char name[LEN];
    char phone[LEN];
};

int main(void)
{
    struct Contact book[MAX]; /* the phone book */
    int count = 0;            /* how many contacts we have */
    int choice;

    do {
        printf("\n--- Contact Menu ---\n");
        printf("1. Add contact\n");
        printf("2. List contacts\n");
        printf("3. Search by name\n");
        printf("4. Delete by name\n");
        printf("0. Exit\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1) return 0;

        if (choice == 1) {
            if (count >= MAX) {
                printf("Phone book is full!\n");
            } else {
                printf("Enter name: ");
                scanf(" %49[^\n]", book[count].name);
                printf("Enter phone: ");
                scanf(" %49[^\n]", book[count].phone);
                count++;
                printf("Contact saved.\n");
            }
        } else if (choice == 2) {
            if (count == 0) {
                printf("No contacts yet.\n");
            } else {
                for (int i = 0; i < count; i++) {
                    printf("%d. %s - %s\n", i + 1, book[i].name, book[i].phone);
                }
            }
        } else if (choice == 3) {
            char key[LEN];
            int found = 0;
            printf("Enter name to search: ");
            scanf(" %49[^\n]", key);
            for (int i = 0; i < count; i++) {
                if (strcmp(book[i].name, key) == 0) {
                    printf("%s - %s\n", book[i].name, book[i].phone);
                    found = 1;
                }
            }
            if (!found) printf("Not found.\n");
        } else if (choice == 4) {
            char key[LEN];
            int pos = -1;
            printf("Enter name to delete: ");
            scanf(" %49[^\n]", key);
            for (int i = 0; i < count; i++) {
                if (strcmp(book[i].name, key) == 0) { pos = i; break; }
            }
            if (pos == -1) {
                printf("Not found.\n");
            } else {
                /* slide everyone after pos one step left to fill the gap */
                for (int i = pos; i < count - 1; i++) {
                    book[i] = book[i + 1];
                }
                count--;
                printf("Deleted.\n");
            }
        } else if (choice == 0) {
            printf("Goodbye!\n");
        } else {
            printf("Unknown option.\n");
        }
    } while (choice != 0);

    return 0;
}
