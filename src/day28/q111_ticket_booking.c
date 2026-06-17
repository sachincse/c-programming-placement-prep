/*
 * Q111 — Create ticket booking system
 * Companies: TCS, Accenture, Cognizant
 *
 * Problem: Menu-driven bus ticket booking; each seat is free (0) or taken (1).
 *          Show all seats, book a seat, and cancel a booking.
 *
 * Sample input:
 *   2
 *   3
 *   1
 *   0
 * Sample output:
 *   Seat 3 booked.
 *   Seats: [1 ] [2 ] [3X] [4 ] [5 ] [6 ] [7 ] [8 ] [9 ] [10 ]
 *   Goodbye!
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q111_ticket_booking.c
 */
#include <stdio.h>

#define SEATS 10  /* total seats on the bus */

/* Print every seat: [ ] means free, [X] means taken. */
void show_seats(const int *seat)
{
    printf("Seats: ");
    for (int i = 0; i < SEATS; i++) {
        if (seat[i] == 0) printf("[%d ] ", i + 1);  /* seat numbers start at 1 */
        else              printf("[%dX] ", i + 1);
    }
    printf("\n");
}

int main(void)
{
    int seat[SEATS] = {0}; /* all seats start free (0) */
    int choice;

    do {
        printf("\n--- Ticket Booking ---\n");
        printf("1. Show seats\n");
        printf("2. Book a seat\n");
        printf("3. Cancel a seat\n");
        printf("0. Exit\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1) return 0;

        if (choice == 1) {
            show_seats(seat);
        } else if (choice == 2) {
            int n;
            printf("Seat number to book (1-%d): ", SEATS);
            scanf("%d", &n);
            if (n < 1 || n > SEATS) {
                printf("Invalid seat number.\n");
            } else if (seat[n - 1] == 1) {  /* seat 1 lives at index 0 */
                printf("Seat %d is already taken.\n", n);
            } else {
                seat[n - 1] = 1;
                printf("Seat %d booked.\n", n);
            }
        } else if (choice == 3) {
            int n;
            printf("Seat number to cancel (1-%d): ", SEATS);
            scanf("%d", &n);
            if (n < 1 || n > SEATS) {
                printf("Invalid seat number.\n");
            } else if (seat[n - 1] == 0) {
                printf("Seat %d is not booked.\n", n);
            } else {
                seat[n - 1] = 0;
                printf("Seat %d cancelled.\n", n);
            }
        } else if (choice == 0) {
            printf("Goodbye!\n");
        } else {
            printf("Unknown option.\n");
        }
    } while (choice != 0);

    return 0;
}
