/*
 * Q108 — Create marksheet generation system
 * Companies: TCS, Accenture, Cognizant
 *
 * Problem: Menu-driven program that records students with marks in N
 *          subjects and generates a formatted marksheet showing total,
 *          percentage, grade and pass/fail. String length / compare are
 *          done WITHOUT strlen()/strcmp() (implemented by hand).
 *
 * Sample input:
 *   1                 (Add)
 *   Riya 80 75 90 60 88
 *   2                 (Generate marksheet)
 *   0                 (Exit)
 * Sample output:
 *   Name: Riya  Total: 393/500  Percent: 78.60%  Grade: B  Result: PASS
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q108_marksheet_generation.c
 */

#include <stdio.h>   /* printf, scanf, getchar, feof */

#define MAX 100      /* maximum students                     */
#define SUBJECTS 5   /* fixed number of subjects per student */
#define NAME_LEN 50  /* name capacity                        */
#define PASS_MARK 40 /* minimum mark to pass a subject       */

/* One student's marksheet record. */
struct Marksheet {
    char name[NAME_LEN];
    int  marks[SUBJECTS];
};

/*
 * my_strlen() counts characters up to the terminating '\0'.
 * We implement it by hand instead of using strlen() from <string.h>.
 */
static int my_strlen(const char *str)
{
    int len = 0;
    while (str[len] != '\0') { /* walk until the null terminator */
        len++;
    }
    return len;
}

/*
 * my_streq() returns 1 if two strings are equal, else 0.
 * Hand-written so we do not depend on strcmp().
 */
static int my_streq(const char *a, const char *b)
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return 0;
        }
        i++;
    }
    /* Equal only if BOTH ended at the same spot. */
    return a[i] == '\0' && b[i] == '\0';
}

/* Map a percentage to a letter grade in one place. */
static char grade_for(double percent)
{
    if (percent >= 90.0) return 'A';
    if (percent >= 75.0) return 'B';
    if (percent >= 60.0) return 'C';
    if (percent >= 40.0) return 'D';
    return 'F';
}

/* Generate and print the marksheet line for one student. */
static void print_marksheet(const struct Marksheet *m)
{
    int total  = 0;
    int passed = 1; /* assume pass; flip to 0 if any subject fails */

    for (int i = 0; i < SUBJECTS; i++) {
        total += m->marks[i];
        if (m->marks[i] < PASS_MARK) {
            passed = 0;
        }
    }

    int    max_total = SUBJECTS * 100;
    double percent   = (double)total / max_total * 100.0;

    printf("Name: %s  Total: %d/%d  Percent: %.2f%%  Grade: %c  Result: %s\n",
           m->name, total, max_total, percent,
           grade_for(percent), passed ? "PASS" : "FAIL");
}

int main(void)
{
    struct Marksheet students[MAX]; /* in-memory records */
    int count = 0;
    int choice;

    while (1) {
        printf("\n--- Marksheet Generation System ---\n");
        printf("1. Add student (%d subject marks)\n", SUBJECTS);
        printf("2. Generate all marksheets\n");
        printf("3. Search by name\n");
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
        case 1: { /* Add a student and their marks */
            if (count >= MAX) {
                printf("Store full (max %d).\n", MAX);
                break;
            }
            struct Marksheet m;
            int ok = 1;
            printf("Enter name and %d marks: ", SUBJECTS);
            if (scanf("%49s", m.name) != 1) {
                ok = 0;
            }
            for (int i = 0; ok && i < SUBJECTS; i++) {
                if (scanf("%d", &m.marks[i]) != 1) {
                    ok = 0;
                }
            }
            if (!ok) {
                printf("Bad record, not added.\n");
                while (getchar() != '\n' && !feof(stdin)) { }
                break;
            }
            students[count] = m;
            count++;
            printf("Added '%s' (name length %d). Total: %d\n",
                   m.name, my_strlen(m.name), count);
            break;
        }
        case 2: /* Generate marksheet for everyone */
            if (count == 0) {
                printf("No students yet.\n");
            }
            for (int i = 0; i < count; i++) {
                print_marksheet(&students[i]);
            }
            break;
        case 3: { /* Search by exact name (hand-written compare) */
            char target[NAME_LEN];
            int found = 0;
            printf("Enter name to search: ");
            if (scanf("%49s", target) != 1) {
                printf("Bad input.\n");
                break;
            }
            for (int i = 0; i < count; i++) {
                if (my_streq(students[i].name, target)) {
                    print_marksheet(&students[i]);
                    found = 1;
                    break;
                }
            }
            if (!found) {
                printf("Name '%s' not found.\n", target);
            }
            break;
        }
        default:
            printf("Unknown choice.\n");
            break;
        }
    }

    return 0;
}
