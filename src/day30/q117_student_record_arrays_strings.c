/*
 * Q117 — Create student record system using arrays and strings
 * Companies: Amazon, Deloitte, Capgemini
 *
 * Problem: Build a menu-driven student record system that stores each
 *          student's name (a string with spaces), roll number and marks
 *          in an array of structs, and lets the user add/list/search/
 *          compute-average on those records (all in memory).
 *
 * Sample input:
 *   1            (menu: Add student)
 *   Alice Smith  (name with spaces)
 *   101          (roll number)
 *   88.5         (marks)
 *   2            (menu: List all students)
 *   6            (menu: Exit)
 * Sample output:
 *   Roll: 101 | Name: Alice Smith | Marks: 88.50
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q117_student_record_arrays_strings.c
 */

#include <stdio.h>   /* printf, scanf, fgets, getchar */

#define MAX_STUDENTS 100   /* capacity of our record array            */
#define NAME_LEN     50    /* max characters for a student's name     */

/*
 * A single student record. We bundle related data (name + roll + marks)
 * into ONE struct so the whole record travels together as a unit.
 */
struct Student {
    char  name[NAME_LEN];  /* full name, may contain spaces */
    int   roll;            /* unique roll number            */
    float marks;           /* exam marks (0 - 100)          */
};

/*
 * my_strlen — compute string length WITHOUT using strlen() from <string.h>.
 * Constraint of the exercise: implement string length by hand so we
 * understand what the library does (walk until the '\0' terminator).
 */
static int my_strlen(const char str[])
{
    int len = 0;
    while (str[len] != '\0') {   /* stop at the null terminator */
        len++;
    }
    return len;
}

/*
 * read_line — read a whole line (allowing spaces) into buffer and strip the
 * trailing newline. We use fgets because %s would stop at the first space.
 */
static void read_line(char buffer[], int size)
{
    if (fgets(buffer, size, stdin) != NULL) {
        int len = my_strlen(buffer);
        /* fgets keeps the '\n'; replace it with '\0' to clean the string */
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
    } else {
        buffer[0] = '\0';   /* on read failure, leave an empty string */
    }
}

/*
 * clear_stdin — discard leftover characters (including the newline) left in
 * the input buffer after a scanf, so the next fgets does not read garbage.
 */
static void clear_stdin(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* keep discarding */
    }
}

/* Add a new student record. Returns the new count of students. */
static int add_student(struct Student list[], int count)
{
    if (count >= MAX_STUDENTS) {
        printf("Record store is full. Cannot add more students.\n");
        return count;
    }

    printf("Enter student name: ");
    read_line(list[count].name, NAME_LEN);

    printf("Enter roll number: ");
    if (scanf("%d", &list[count].roll) != 1) {
        clear_stdin();
        printf("Invalid roll number. Add cancelled.\n");
        return count;
    }

    printf("Enter marks: ");
    if (scanf("%f", &list[count].marks) != 1) {
        clear_stdin();
        printf("Invalid marks. Add cancelled.\n");
        return count;
    }
    clear_stdin();   /* eat the newline left by scanf */

    printf("Student added successfully.\n");
    return count + 1;   /* one more record now stored */
}

/* Print every stored student in a tidy table. */
static void list_students(const struct Student list[], int count)
{
    if (count == 0) {
        printf("No students stored yet.\n");
        return;
    }
    printf("\n--- Student Records (%d) ---\n", count);
    for (int i = 0; i < count; i++) {
        printf("Roll: %d | Name: %s | Marks: %.2f\n",
               list[i].roll, list[i].name, list[i].marks);
    }
}

/* Search by roll number; print the match or a not-found message. */
static void search_by_roll(const struct Student list[], int count)
{
    int target;
    printf("Enter roll number to search: ");
    if (scanf("%d", &target) != 1) {
        clear_stdin();
        printf("Invalid input.\n");
        return;
    }
    clear_stdin();

    for (int i = 0; i < count; i++) {
        if (list[i].roll == target) {
            printf("Found -> Roll: %d | Name: %s | Marks: %.2f\n",
                   list[i].roll, list[i].name, list[i].marks);
            return;
        }
    }
    printf("No student found with roll %d.\n", target);
}

/* Compute and print the average marks across all stored students. */
static void average_marks(const struct Student list[], int count)
{
    if (count == 0) {
        printf("No students to average.\n");
        return;
    }
    float sum = 0.0f;
    for (int i = 0; i < count; i++) {
        sum += list[i].marks;
    }
    /* divide by count (cast to float for accurate division) */
    printf("Average marks of %d students: %.2f\n",
           count, sum / (float)count);
}

int main(void)
{
    struct Student list[MAX_STUDENTS];  /* the in-memory record array */
    int count = 0;                      /* how many records used      */
    int choice;

    printf("=== Student Record System ===\n");

    while (1) {
        printf("\n1. Add student\n"
               "2. List all students\n"
               "3. Search by roll number\n"
               "4. Average marks\n"
               "5. Count students\n"
               "6. Exit\n"
               "Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            clear_stdin();
            printf("Please enter a number.\n");
            continue;
        }
        clear_stdin();   /* remove newline so add_student's fgets is clean */

        switch (choice) {
            case 1:
                count = add_student(list, count);
                break;
            case 2:
                list_students(list, count);
                break;
            case 3:
                search_by_roll(list, count);
                break;
            case 4:
                average_marks(list, count);
                break;
            case 5:
                printf("Total students stored: %d\n", count);
                break;
            case 6:
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice. Try 1-6.\n");
                break;
        }
    }
}
