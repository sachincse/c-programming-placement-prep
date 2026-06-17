/*
 * Q106 — Create employee management system
 * Companies: TCS, Accenture, Cognizant
 *
 * Problem: Menu-driven program that stores employee records (id, name,
 *          department, basic salary) in an array of structs and supports
 *          add, list, search-by-id and delete-by-id operations.
 *
 * Sample input:
 *   1                 (Add)
 *   10 Asha Sales 50000
 *   2                 (List)
 *   0                 (Exit)
 * Sample output:
 *   ID:10  Name:Asha  Dept:Sales  Basic:50000.00
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q106_employee_management.c
 */

#include <stdio.h>   /* printf, scanf, getchar, feof */

#define MAX 100      /* maximum employees we can store */
#define STR_LEN 50   /* capacity for name / department */

/* One employee record. */
struct Employee {
    int    id;                 /* unique employee id          */
    char   name[STR_LEN];      /* employee name (single word) */
    char   dept[STR_LEN];      /* department name (one word)  */
    double basic;              /* basic monthly salary        */
};

/* Print a single employee record. */
static void print_emp(const struct Employee *e)
{
    printf("ID:%d  Name:%s  Dept:%s  Basic:%.2f\n",
           e->id, e->name, e->dept, e->basic);
}

/*
 * find_index() returns the array position of the employee with the
 * given id, or -1 if no such employee exists. Searching by index keeps
 * add / search / delete all using the SAME lookup logic.
 */
static int find_index(const struct Employee arr[], int n, int id)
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
    struct Employee emps[MAX]; /* in-memory list of employees */
    int count = 0;             /* current number of employees */
    int choice;                /* menu selection              */

    while (1) {
        printf("\n--- Employee Management System ---\n");
        printf("1. Add employee\n");
        printf("2. List employees\n");
        printf("3. Search by id\n");
        printf("4. Delete by id\n");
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
        case 1: { /* Add a new employee */
            if (count >= MAX) {
                printf("Cannot add: store full (max %d).\n", MAX);
                break;
            }
            struct Employee e;
            printf("Enter id, name, dept, basic salary: ");
            if (scanf("%d %49s %49s %lf",
                      &e.id, e.name, e.dept, &e.basic) != 4) {
                printf("Bad record, not added.\n");
                while (getchar() != '\n' && !feof(stdin)) { }
                break;
            }
            /* Reject duplicate ids to keep ids unique. */
            if (find_index(emps, count, e.id) != -1) {
                printf("Id %d already exists.\n", e.id);
                break;
            }
            emps[count] = e;
            count++;
            printf("Added. Total employees: %d\n", count);
            break;
        }
        case 2: /* List all employees */
            if (count == 0) {
                printf("No employees yet.\n");
            }
            for (int i = 0; i < count; i++) {
                print_emp(&emps[i]);
            }
            break;
        case 3: { /* Search by id */
            int id;
            printf("Enter id to search: ");
            if (scanf("%d", &id) != 1) {
                printf("Bad input.\n");
                break;
            }
            int idx = find_index(emps, count, id);
            if (idx == -1) {
                printf("Id %d not found.\n", id);
            } else {
                print_emp(&emps[idx]);
            }
            break;
        }
        case 4: { /* Delete by id */
            int id;
            printf("Enter id to delete: ");
            if (scanf("%d", &id) != 1) {
                printf("Bad input.\n");
                break;
            }
            int idx = find_index(emps, count, id);
            if (idx == -1) {
                printf("Id %d not found.\n", id);
                break;
            }
            /* Shift the remaining records left to fill the gap. */
            for (int i = idx; i < count - 1; i++) {
                emps[i] = emps[i + 1];
            }
            count--;
            printf("Deleted id %d. Remaining: %d\n", id, count);
            break;
        }
        default:
            printf("Unknown choice.\n");
            break;
        }
    }

    return 0;
}
