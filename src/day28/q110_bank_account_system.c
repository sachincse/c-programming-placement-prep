/*
 * Q110 — Create bank account system
 * Companies: TCS, Accenture, Cognizant
 *
 * Problem: Menu-driven app that keeps many accounts in an array of structs;
 *          open an account, deposit, withdraw, and check the balance.
 *
 * Sample input:
 *   1
 *   Sachin
 *   2
 *   1000
 *   500
 *   0
 * Sample output:
 *   Account opened. Your number is 1000.
 *   New balance: 500.00
 *   Goodbye!
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q110_bank_account_system.c
 */
#include <stdio.h>

#define MAX 100   /* most accounts the bank can hold */
#define LEN 50     /* most letters in a name */

/* One account = a number, an owner name, and how much money is inside. */
struct Account {
    int    accno;        /* account number */
    char   name[LEN];    /* owner's name */
    double balance;      /* money in the account (rupees) */
};

/* Helper: find the array index of an account number, or -1 if missing. */
int find_account(const struct Account *acc, int count, int accno)
{
    for (int i = 0; i < count; i++) {
        if (acc[i].accno == accno) return i;
    }
    return -1;
}

int main(void)
{
    struct Account acc[MAX]; /* all accounts live here */
    int count = 0;           /* how many accounts exist */
    int choice;

    do {
        printf("\n--- Bank Menu ---\n");
        printf("1. Open account\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Check balance\n");
        printf("0. Exit\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1) return 0;

        if (choice == 1) {
            if (count >= MAX) {
                printf("Bank is full!\n");
            } else {
                struct Account a;
                a.accno = 1000 + count;  /* account numbers start at 1000 */
                a.balance = 0.0;         /* new accounts start empty */
                printf("Enter holder name: ");
                scanf(" %49[^\n]", a.name);
                acc[count] = a;
                count++;
                printf("Account opened. Your number is %d.\n", a.accno);
            }
        } else if (choice == 2) {
            int accno;
            double amount;
            printf("Account number: ");
            scanf("%d", &accno);
            int idx = find_account(acc, count, accno);
            if (idx == -1) {
                printf("No such account.\n");
            } else {
                printf("Amount to deposit: ");
                scanf("%lf", &amount);
                if (amount <= 0) {
                    printf("Amount must be positive.\n");
                } else {
                    acc[idx].balance += amount;
                    printf("New balance: %.2f\n", acc[idx].balance);
                }
            }
        } else if (choice == 3) {
            int accno;
            double amount;
            printf("Account number: ");
            scanf("%d", &accno);
            int idx = find_account(acc, count, accno);
            if (idx == -1) {
                printf("No such account.\n");
            } else {
                printf("Amount to withdraw: ");
                scanf("%lf", &amount);
                if (amount <= 0) {
                    printf("Amount must be positive.\n");
                } else if (amount > acc[idx].balance) {
                    printf("Not enough money. Balance is %.2f\n", acc[idx].balance);
                } else {
                    acc[idx].balance -= amount;
                    printf("New balance: %.2f\n", acc[idx].balance);
                }
            }
        } else if (choice == 4) {
            int accno;
            printf("Account number: ");
            scanf("%d", &accno);
            int idx = find_account(acc, count, accno);
            if (idx == -1) {
                printf("No such account.\n");
            } else {
                printf("%s (#%d) has %.2f\n",
                       acc[idx].name, acc[idx].accno, acc[idx].balance);
            }
        } else if (choice == 0) {
            printf("Goodbye!\n");
        } else {
            printf("Unknown option.\n");
        }
    } while (choice != 0);

    return 0;
}
