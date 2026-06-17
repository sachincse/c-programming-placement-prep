/*
 * Q119 — Create mini employee management system
 * Companies: TCS, Accenture, Cognizant
 *
 * Problem: Build a menu-driven employee management system storing employees
 *          (id, name, department, salary) in an array of structs, with
 *          add, list, search-by-id, update-salary, and a highest-paid report.
 *
 * Sample input:
 *   1               (Add employee)
 *   John Doe        (name with spaces)
 *   Engineering     (department with spaces)
 *   75000           (salary)
 *   5               (Highest paid)
 *   6               (Exit)
 * Sample output:
 *   Highest paid -> ID: 1 | John Doe | Engineering | 75000.00
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q119_mini_employee_management.c
 */

#include <stdio.h>   /* printf, scanf, fgets, getchar */

#define MAX_EMP   100   /* maximum employees the system can hold */
#define NAME_LEN  50    /* max characters for an employee name   */
#define DEPT_LEN  40    /* max characters for a department name  */

/*
 * One employee record bundling all related fields together.
 */
struct Employee {
    int   id;                 /* auto-assigned unique id            */
    char  name[NAME_LEN];     /* full name (spaces allowed)         */
    char  dept[DEPT_LEN];     /* department (spaces allowed)        */
    float salary;             /* monthly/annual salary              */
};

/*
 * my_strlen — length of a string by hand (constraint: no strlen()).
 */
static int my_strlen(const char str[])
{
    int len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

/* Read a full line including spaces, strip the trailing newline. */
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

/* Discard the leftover newline after a numeric scanf. */
static void clear_stdin(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* discard */
    }
}

/* Add an employee; id = position + 1. Returns the updated count. */
static int add_employee(struct Employee emp[], int count)
{
    if (count >= MAX_EMP) {
        printf("Employee store is full.\n");
        return count;
    }
    emp[count].id = count + 1;   /* auto id */

    printf("Enter employee name: ");
    read_line(emp[count].name, NAME_LEN);

    printf("Enter department: ");
    read_line(emp[count].dept, DEPT_LEN);

    printf("Enter salary: ");
    if (scanf("%f", &emp[count].salary) != 1) {
        clear_stdin();
        printf("Invalid salary. Add cancelled.\n");
        return count;
    }
    clear_stdin();

    printf("Employee added with ID %d.\n", emp[count].id);
    return count + 1;
}

/* Print all employees in a table. */
static void list_employees(const struct Employee emp[], int count)
{
    if (count == 0) {
        printf("No employees stored yet.\n");
        return;
    }
    printf("\n--- Employee Records (%d) ---\n", count);
    for (int i = 0; i < count; i++) {
        printf("ID: %d | Name: %s | Dept: %s | Salary: %.2f\n",
               emp[i].id, emp[i].name, emp[i].dept, emp[i].salary);
    }
}

/* Return index of employee with given id, or -1 if not found. */
static int find_index_by_id(const struct Employee emp[], int count, int id)
{
    for (int i = 0; i < count; i++) {
        if (emp[i].id == id) {
            return i;
        }
    }
    return -1;
}

/* Search by id and print the matching record. */
static void search_by_id(const struct Employee emp[], int count)
{
    int id;
    printf("Enter employee ID to search: ");
    if (scanf("%d", &id) != 1) {
        clear_stdin();
        printf("Invalid input.\n");
        return;
    }
    clear_stdin();

    int idx = find_index_by_id(emp, count, id);
    if (idx == -1) {
        printf("No employee with ID %d.\n", id);
    } else {
        printf("Found -> ID: %d | Name: %s | Dept: %s | Salary: %.2f\n",
               emp[idx].id, emp[idx].name, emp[idx].dept, emp[idx].salary);
    }
}

/* Update the salary of a chosen employee. */
static void update_salary(struct Employee emp[], int count)
{
    int id;
    printf("Enter employee ID to update salary: ");
    if (scanf("%d", &id) != 1) {
        clear_stdin();
        printf("Invalid input.\n");
        return;
    }

    int idx = find_index_by_id(emp, count, id);
    if (idx == -1) {
        clear_stdin();
        printf("No employee with ID %d.\n", id);
        return;
    }

    printf("Enter new salary: ");
    if (scanf("%f", &emp[idx].salary) != 1) {
        clear_stdin();
        printf("Invalid salary. Update cancelled.\n");
        return;
    }
    clear_stdin();
    printf("Salary updated for %s -> %.2f\n", emp[idx].name, emp[idx].salary);
}

/* Find and print the highest-paid employee. */
static void highest_paid(const struct Employee emp[], int count)
{
    if (count == 0) {
        printf("No employees to compare.\n");
        return;
    }
    int top = 0;   /* index of current maximum salary */
    for (int i = 1; i < count; i++) {
        if (emp[i].salary > emp[top].salary) {
            top = i;
        }
    }
    printf("Highest paid -> ID: %d | %s | %s | %.2f\n",
           emp[top].id, emp[top].name, emp[top].dept, emp[top].salary);
}

int main(void)
{
    struct Employee emp[MAX_EMP];  /* in-memory employee array */
    int count = 0;                 /* number stored            */
    int choice;

    printf("=== Mini Employee Management System ===\n");

    while (1) {
        printf("\n1. Add employee\n"
               "2. List employees\n"
               "3. Search by ID\n"
               "4. Update salary\n"
               "5. Highest paid\n"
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
                count = add_employee(emp, count);
                break;
            case 2:
                list_employees(emp, count);
                break;
            case 3:
                search_by_id(emp, count);
                break;
            case 4:
                update_salary(emp, count);
                break;
            case 5:
                highest_paid(emp, count);
                break;
            case 6:
                printf("Exiting. Bye!\n");
                return 0;
            default:
                printf("Invalid choice. Try 1-6.\n");
                break;
        }
    }
}
