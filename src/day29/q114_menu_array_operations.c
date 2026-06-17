/*
 * Q114 — Create menu-driven array operations system
 * Companies: Amazon, Deloitte, Capgemini
 *
 * Problem: Build a menu-driven program that stores integers in an array and
 *          lets the user insert, delete, search, sort, reverse, display them,
 *          and view simple statistics (sum / max / min), until they exit.
 *
 * Sample input:
 *   1
 *   5
 *   1
 *   3
 *   1
 *   2
 *   4
 *   6
 *   0
 * Sample output:
 *   Inserted 5 (size = 1)
 *   Inserted 3 (size = 2)
 *   Inserted 2 (size = 3)
 *   Array sorted in ascending order.
 *   Array: 2 3 5
 *   Goodbye!
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q114_menu_array_operations.c
 */

#include <stdio.h>

#define MAX 100  /* maximum number of integers the array can hold */

/* Print the array contents, or a message if it is empty. */
static void display(const int arr[], int size)
{
    if (size == 0) {
        printf("Array is empty.\n");
        return;
    }
    printf("Array:");
    for (int i = 0; i < size; i++) {
        printf(" %d", arr[i]);
    }
    printf("\n");
}

/* Append a value at the end. Returns the new size. */
static int insert_value(int arr[], int size, int value)
{
    if (size >= MAX) {
        printf("Array is full (max %d). Cannot insert.\n", MAX);
        return size;
    }
    arr[size] = value;
    size++;
    printf("Inserted %d (size = %d)\n", value, size);
    return size;
}

/* Delete the first occurrence of 'value'. Returns the new size.
 * We shift every later element one step left to fill the gap. */
static int delete_value(int arr[], int size, int value)
{
    int pos = -1;
    for (int i = 0; i < size; i++) {
        if (arr[i] == value) {
            pos = i;
            break;
        }
    }
    if (pos == -1) {
        printf("%d not found.\n", value);
        return size;
    }
    for (int i = pos; i < size - 1; i++) {
        arr[i] = arr[i + 1];
    }
    size--;
    printf("Deleted %d (size = %d)\n", value, size);
    return size;
}

/* Linear search; prints the index or a "not found" message. */
static void search_value(const int arr[], int size, int value)
{
    for (int i = 0; i < size; i++) {
        if (arr[i] == value) {
            printf("%d found at index %d.\n", value, i);
            return;
        }
    }
    printf("%d not found.\n", value);
}

/* Simple bubble sort in ascending order. Beginner-friendly and easy to read. */
static void sort_ascending(int arr[], int size)
{
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    printf("Array sorted in ascending order.\n");
}

/* Reverse the array in place by swapping ends toward the middle. */
static void reverse(int arr[], int size)
{
    int left = 0;
    int right = size - 1;
    while (left < right) {
        int temp = arr[left];
        arr[left] = arr[right];
        arr[right] = temp;
        left++;
        right--;
    }
    printf("Array reversed.\n");
}

/* Print sum, maximum and minimum of the stored values. */
static void statistics(const int arr[], int size)
{
    if (size == 0) {
        printf("No elements yet.\n");
        return;
    }
    int sum = 0;
    int max = arr[0];
    int min = arr[0];
    for (int i = 0; i < size; i++) {
        sum += arr[i];
        if (arr[i] > max) max = arr[i];
        if (arr[i] < min) min = arr[i];
    }
    printf("Sum = %d, Max = %d, Min = %d\n", sum, max, min);
}

static void print_menu(void)
{
    printf("\n===== Array Operations System =====\n");
    printf("1. Insert value\n");
    printf("2. Delete value\n");
    printf("3. Search value\n");
    printf("4. Sort ascending\n");
    printf("5. Reverse\n");
    printf("6. Display\n");
    printf("7. Statistics (sum/max/min)\n");
    printf("0. Exit\n");
    printf("Enter your choice: ");
}

int main(void)
{
    int arr[MAX];   /* the storage */
    int size = 0;   /* how many elements are currently used */
    int choice;

    while (1) {
        print_menu();

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        if (choice == 0) {
            printf("Goodbye!\n");
            break;
        }

        switch (choice) {
            case 1: {
                int value;
                printf("Enter value to insert: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid number.\n");
                    return 0;
                }
                size = insert_value(arr, size, value);
                break;
            }
            case 2: {
                int value;
                printf("Enter value to delete: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid number.\n");
                    return 0;
                }
                size = delete_value(arr, size, value);
                break;
            }
            case 3: {
                int value;
                printf("Enter value to search: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid number.\n");
                    return 0;
                }
                search_value(arr, size, value);
                break;
            }
            case 4:
                sort_ascending(arr, size);
                break;
            case 5:
                reverse(arr, size);
                break;
            case 6:
                display(arr, size);
                break;
            case 7:
                statistics(arr, size);
                break;
            default:
                printf("Unknown choice. Please pick a number from the menu.\n");
                break;
        }
    }

    return 0;
}
