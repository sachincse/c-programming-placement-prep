/*
 * Q103 — Create ATM simulation
 * Companies: TCS, Accenture, Cognizant
 *
 * Problem: A menu-driven ATM simulation guarded by a PIN. After login the
 *          user can check balance, deposit, withdraw (with sufficient-funds
 *          checks), and view a simple in-memory transaction history.
 *
 * Sample input:
 *   1234     (PIN)
 *   1        (Check balance)
 *   2 500    (Deposit 500)
 *   3 2000   (Withdraw 2000)
 *   5        (Exit)
 * Sample output:
 *   Current balance: 5000.00
 *   Deposited 500.00. New balance: 5500.00
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q103_atm_simulation.c
 */

#include <stdio.h>  /* printf, scanf */

#define CORRECT_PIN     1234   /* hard-coded demo PIN (in-memory only)   */
#define MAX_PIN_TRIES   3      /* lockout after this many wrong attempts */
#define MAX_TXNS        100    /* history capacity                        */
#define START_BALANCE   5000.0 /* opening balance for the demo account    */

/* Each transaction stores a short label and the signed amount.
 * A positive amount is money in; a negative amount is money out. */
struct Txn {
    char  type[16];  /* "Deposit" or "Withdraw" */
    double amount;   /* signed: +deposit, -withdrawal */
};

/*
 * record_txn: append one transaction to the history if there is room.
 * We pass the count BY POINTER so the function can update it for the caller.
 * We copy the label by hand (no strcpy) to keep dependencies minimal and
 * to show explicit, bounded copying.
 */
static void record_txn(struct Txn history[], int *count,
                       const char *type, double amount)
{
    if (*count >= MAX_TXNS) {
        return;  /* history full: silently skip (balance is unaffected) */
    }

    /* Manual bounded copy of the label (stop at NUL or buffer end). */
    int i = 0;
    while (type[i] != '\0' && i < (int) sizeof history[*count].type - 1) {
        history[*count].type[i] = type[i];
        i++;
    }
    history[*count].type[i] = '\0';  /* always NUL-terminate */

    history[*count].amount = amount;
    (*count)++;
}

int main(void)
{
    double balance = START_BALANCE;
    struct Txn history[MAX_TXNS];
    int txn_count = 0;
    int choice;

    /* ---- PIN gate: must authenticate before reaching the menu. ---- */
    int authenticated = 0;
    for (int attempt = 0; attempt < MAX_PIN_TRIES; attempt++) {
        int pin;
        printf("Enter PIN (attempt %d/%d): ", attempt + 1, MAX_PIN_TRIES);
        if (scanf("%d", &pin) != 1) {
            printf("Invalid input. Card retained.\n");
            return 0;
        }
        if (pin == CORRECT_PIN) {
            authenticated = 1;
            break;
        }
        printf("Wrong PIN.\n");
    }

    if (!authenticated) {
        printf("Too many wrong attempts. Account locked.\n");
        return 0;
    }

    printf("Login successful. Welcome!\n");

    while (1) {
        printf("\n===== ATM MENU =====\n");
        printf("1. Check balance\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Transaction history\n");
        printf("5. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Current balance: %.2f\n", balance);
                break;
            case 2: {
                double amount;
                printf("Enter deposit amount: ");
                if (scanf("%lf", &amount) != 1 || amount <= 0.0) {
                    printf("Invalid amount. Deposit cancelled.\n");
                    break;
                }
                balance += amount;
                record_txn(history, &txn_count, "Deposit", amount);
                printf("Deposited %.2f. New balance: %.2f\n", amount, balance);
                break;
            }
            case 3: {
                double amount;
                printf("Enter withdrawal amount: ");
                if (scanf("%lf", &amount) != 1 || amount <= 0.0) {
                    printf("Invalid amount. Withdrawal cancelled.\n");
                    break;
                }
                /* Core ATM rule: never allow the balance to go negative. */
                if (amount > balance) {
                    printf("Insufficient funds. Balance is %.2f\n", balance);
                    break;
                }
                balance -= amount;
                record_txn(history, &txn_count, "Withdraw", -amount);
                printf("Dispensed %.2f. New balance: %.2f\n", amount, balance);
                break;
            }
            case 4:
                if (txn_count == 0) {
                    printf("No transactions yet.\n");
                    break;
                }
                printf("\n-- Transaction History --\n");
                for (int i = 0; i < txn_count; i++) {
                    /* Print the magnitude; sign is implied by the label. */
                    double shown = history[i].amount < 0.0
                                 ? -history[i].amount
                                 : history[i].amount;
                    printf("%d. %-9s %.2f\n", i + 1, history[i].type, shown);
                }
                break;
            case 5:
                printf("Thank you for using the ATM. Goodbye!\n");
                return 0;
            default:
                printf("Unknown option. Please choose 1-5.\n");
                break;
        }
    }

    return 0;
}
