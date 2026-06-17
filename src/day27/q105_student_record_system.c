/*
 * Q105 — Create student record management system
 * Companies: TCS, Accenture, Cognizant
 *
 * Problem: Build a menu-driven program that stores student records
 *          (roll no, name, marks in 3 subjects) in an array of structs
 *          and lets the user add, display, search and compute averages.
 *
 * Sample input:
 *   1            (menu choice: Add student)
 *   101 Ravi 80 90 70
 *   2            (menu choice: Display all)
 *   0            (menu choice: Exit)
 * Sample output:
 *   Roll: 101  Name: Ravi  Total: 240  Avg: 80.00  Grade: A
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q105_student_record_system.c
 */

#include <stdio.h>   /* printf, scanf, getchar, feof */

#define MAX 100      /* maximum number of student records  */
#define NAME_LEN 50  /* maximum length of a student name   */

/*
 * A struct groups related data about ONE student into a single record.
 * Using an array of these structs lets us hold many students together.
 */
struct Student {
    int    roll;               /* unique roll number              */
    char   name[NAME_LEN];     /* student name (single word here) */
    int    marks[3];           /* marks in 3 subjects             */
    int    total;              /* sum of the 3 marks (cached)     */
    double average;            /* total / 3                       */
};

/*
 * grade_for() converts an average to a letter grade.
 * Kept in ONE place so the grading rule is easy to change.
 */
static char grade_for(double avg)
{
    if (avg >= 90.0) return 'A';
    if (avg >= 75.0) return 'B';
    if (avg >= 60.0) return 'C';
    if (avg >= 40.0) return 'D';
    return 'F';
}

/* Print one student record in a readable line. */
static void print_student(const struct Student *s)
{
    printf("Roll: %d  Name: %s  Total: %d  Avg: %.2f  Grade: %c\n",
           s->roll, s->name, s->total, s->average, grade_for(s->average));
}

int main(void)
{
    struct Student students[MAX]; /* in-memory store of records */
    int count = 0;                /* how many records exist now */
    int choice;                   /* user's menu selection      */

    while (1) {
        printf("\n--- Student Record System ---\n");
        printf("1. Add student\n");
        printf("2. Display all students\n");
        printf("3. Search by roll number\n");
        printf("4. Show class average\n");
        printf("0. Exit\n");
        printf("Enter choice: ");

        /* If scanf fails (e.g. end of input) stop the loop safely. */
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        if (choice == 0) {
            printf("Goodbye!\n");
            break;
        }

        switch (choice) {
        case 1: { /* Add a new student record */
            if (count >= MAX) {
                printf("Store is full (max %d).\n", MAX);
                break;
            }
            struct Student s;
            printf("Enter roll, name, and 3 marks: ");
            /* %s reads a single word; %d reads each mark. */
            if (scanf("%d %49s %d %d %d", &s.roll, s.name,
                      &s.marks[0], &s.marks[1], &s.marks[2]) != 5) {
                printf("Bad record, not added.\n");
                /* Discard the rest of the bad line so we recover. */
                while (getchar() != '\n' && !feof(stdin)) { }
                break;
            }
            /* Compute and cache derived fields once. */
            s.total   = s.marks[0] + s.marks[1] + s.marks[2];
            s.average = s.total / 3.0;
            students[count] = s; /* copy the whole struct into array */
            count++;
            printf("Added. Total students: %d\n", count);
            break;
        }
        case 2: /* Display every stored record */
            if (count == 0) {
                printf("No students yet.\n");
            }
            for (int i = 0; i < count; i++) {
                print_student(&students[i]);
            }
            break;
        case 3: { /* Linear search for a roll number */
            int roll;
            int found = 0;
            printf("Enter roll to search: ");
            if (scanf("%d", &roll) != 1) {
                printf("Bad input.\n");
                break;
            }
            for (int i = 0; i < count; i++) {
                if (students[i].roll == roll) {
                    print_student(&students[i]);
                    found = 1;
                    break;
                }
            }
            if (!found) {
                printf("Roll %d not found.\n", roll);
            }
            break;
        }
        case 4: { /* Average of all students' averages */
            if (count == 0) {
                printf("No students yet.\n");
                break;
            }
            double sum = 0.0;
            for (int i = 0; i < count; i++) {
                sum += students[i].average;
            }
            printf("Class average: %.2f\n", sum / count);
            break;
        }
        default:
            printf("Unknown choice.\n");
            break;
        }
    }

    return 0;
}
