/*
 * Q107 — Create salary management system
 * Companies: TCS, Accenture, Cognizant
 *
 * Problem: Menu-driven program storing employee salary slips (id, name,
 *          basic) and computing gross/net pay using HRA, DA and tax
 *          percentages. Percentage-of-basic is computed WITHOUT pow().
 *
 * Sample input:
 *   1               (Add)
 *   1 Meena 40000
 *   2               (Show payslip for id)
 *   1
 *   0               (Exit)
 * Sample output:
 *   Payslip id=1 Meena: Basic=40000.00 HRA=8000.00 DA=20000.00
 *   Gross=68000.00 Tax=6800.00 Net=61200.00
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q107_salary_management.c
 */

#include <stdio.h>   /* printf, scanf, getchar, feof */

#define MAX 100      /* maximum salary slips */
#define STR_LEN 50   /* name capacity        */

/* Salary rule constants, expressed as percentages of basic / gross pay. */
#define HRA_PCT 20.0 /* House Rent Allowance = 20% of basic */
#define DA_PCT  50.0 /* Dearness Allowance   = 50% of basic */
#define TAX_PCT 10.0 /* Income tax           = 10% of gross */

/* One employee's salary record. */
struct Salary {
    int    id;
    char   name[STR_LEN];
    double basic;
};

/*
 * percent_of() returns p percent of value.
 * We deliberately AVOID pow(): a percentage is just value * p / 100,
 * which is plain multiplication and division -- no library needed.
 */
static double percent_of(double value, double p)
{
    return value * p / 100.0;
}

/* Compute and print a full payslip for one record. */
static void print_payslip(const struct Salary *s)
{
    double hra   = percent_of(s->basic, HRA_PCT);
    double da    = percent_of(s->basic, DA_PCT);
    double gross = s->basic + hra + da;
    double tax   = percent_of(gross, TAX_PCT);
    double net   = gross - tax;

    printf("Payslip id=%d %s: Basic=%.2f HRA=%.2f DA=%.2f\n",
           s->id, s->name, s->basic, hra, da);
    printf("Gross=%.2f Tax=%.2f Net=%.2f\n", gross, tax, net);
}

/* Return index of record with given id, or -1 if absent. */
static int find_index(const struct Salary arr[], int n, int id)
{
    for (int i = 0; i < n; i++) {
        if (arr[i].id == id) {
            return i;
        }
    }
    return -1;
}

int main(void)
{
    struct Salary slips[MAX]; /* in-memory salary records */
    int count = 0;
    int choice;

    while (1) {
        printf("\n--- Salary Management System ---\n");
        printf("1. Add employee\n");
        printf("2. Show payslip by id\n");
        printf("3. Show all payslips\n");
        printf("4. Total net payout\n");
        printf("0. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        if (choice == 0) {
            printf("Goodbye!\n");
            break;
        }

        switch (choice) {
        case 1: { /* Add an employee salary record */
            if (count >= MAX) {
                printf("Store full (max %d).\n", MAX);
                break;
            }
            struct Salary s;
            printf("Enter id, name, basic: ");
            if (scanf("%d %49s %lf", &s.id, s.name, &s.basic) != 3) {
                printf("Bad record, not added.\n");
                while (getchar() != '\n' && !feof(stdin)) { }
                break;
            }
            if (find_index(slips, count, s.id) != -1) {
                printf("Id %d already exists.\n", s.id);
                break;
            }
            slips[count] = s;
            count++;
            printf("Added. Total: %d\n", count);
            break;
        }
        case 2: { /* Payslip for a single id */
            int id;
            printf("Enter id: ");
            if (scanf("%d", &id) != 1) {
                printf("Bad input.\n");
                break;
            }
            int idx = find_index(slips, count, id);
            if (idx == -1) {
                printf("Id %d not found.\n", id);
            } else {
                print_payslip(&slips[idx]);
            }
            break;
        }
        case 3: /* All payslips */
            if (count == 0) {
                printf("No records yet.\n");
            }
            for (int i = 0; i < count; i++) {
                print_payslip(&slips[i]);
            }
            break;
        case 4: { /* Sum of net pay across everyone */
            double total_net = 0.0;
            for (int i = 0; i < count; i++) {
                double gross = slips[i].basic
                             + percent_of(slips[i].basic, HRA_PCT)
                             + percent_of(slips[i].basic, DA_PCT);
                total_net += gross - percent_of(gross, TAX_PCT);
            }
            printf("Total net payout: %.2f\n", total_net);
            break;
        }
        default:
            printf("Unknown choice.\n");
            break;
        }
    }

    return 0;
}
