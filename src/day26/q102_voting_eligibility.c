/*
 * Q102 — Create voting eligibility system
 * Companies: TCS, Accenture, Cognizant
 *
 * Problem: A menu-driven system that registers voters, checks whether each
 *          is eligible to vote (age >= 18 and citizen), and reports stats.
 *          Records are stored in memory in an array of structs.
 *
 * Sample input:
 *   1            (Register voter)
 *   Ravi 20 1    (name age citizen-flag)
 *   2            (List voters)
 *   4            (Exit)
 * Sample output:
 *   Ravi (age 20) -> ELIGIBLE to vote.
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q102_voting_eligibility.c
 */

#include <stdio.h>  /* printf, scanf */

#define MAX       100  /* maximum voters we can store     */
#define NAME_LEN  50   /* maximum characters in a name     */
#define VOTE_AGE  18   /* minimum legal age to vote        */

/* One record per person. Keeping related data together in a struct is
 * cleaner than parallel arrays and is the standard "mini app" pattern. */
struct Voter {
    char name[NAME_LEN];
    int  age;
    int  citizen;  /* 1 = citizen, 0 = not a citizen */
};

/*
 * is_eligible: pure helper that decides eligibility.
 * Separating the rule into its own function makes the policy obvious and
 * easy to change later (one source of truth for the voting rule).
 */
static int is_eligible(const struct Voter *v)
{
    /* Both conditions must hold: old enough AND a citizen. */
    return (v->age >= VOTE_AGE) && (v->citizen == 1);
}

int main(void)
{
    struct Voter voters[MAX];  /* in-memory store of all voters */
    int count = 0;             /* how many slots are filled      */
    int choice;

    while (1) {
        printf("\n===== VOTING ELIGIBILITY SYSTEM =====\n");
        printf("1. Register voter\n");
        printf("2. List all voters\n");
        printf("3. Show eligible count\n");
        printf("4. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1: {
                /* Guard the array bound before writing a new record. */
                if (count >= MAX) {
                    printf("Storage full (%d voters). Cannot add more.\n", MAX);
                    break;
                }

                struct Voter *v = &voters[count];

                /* %s reads a SINGLE word (no spaces) and stops at whitespace.
                 * The width %49s prevents writing past the 50-char buffer. */
                printf("Enter name (one word), age, citizen(1/0): ");
                if (scanf("%49s %d %d", v->name, &v->age, &v->citizen) != 3) {
                    printf("Invalid voter data. Not added.\n");
                    break;
                }

                count++;  /* commit the record only after a clean read */
                printf("Registered '%s'. %s\n", v->name,
                       is_eligible(v) ? "ELIGIBLE" : "NOT eligible");
                break;
            }
            case 2:
                if (count == 0) {
                    printf("No voters registered yet.\n");
                    break;
                }
                printf("\n-- Registered Voters --\n");
                for (int i = 0; i < count; i++) {
                    printf("%d. %s (age %d, %s) -> %s\n",
                           i + 1,
                           voters[i].name,
                           voters[i].age,
                           voters[i].citizen ? "citizen" : "non-citizen",
                           is_eligible(&voters[i]) ? "ELIGIBLE" : "NOT eligible");
                }
                break;
            case 3: {
                int eligible = 0;
                for (int i = 0; i < count; i++) {
                    if (is_eligible(&voters[i])) {
                        eligible++;
                    }
                }
                printf("%d of %d voter(s) are eligible.\n", eligible, count);
                break;
            }
            case 4:
                printf("Exiting. Goodbye!\n");
                return 0;
            default:
                printf("Unknown option. Please choose 1-4.\n");
                break;
        }
    }

    return 0;
}
