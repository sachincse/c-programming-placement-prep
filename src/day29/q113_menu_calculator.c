/*
 * Q113 — Create menu-driven calculator
 * Companies: TCS, Accenture, Cognizant
 *
 * Problem: Build a menu-driven calculator that repeatedly asks the user to
 *          pick an operation (add, subtract, multiply, divide, power, modulus)
 *          on two numbers until they choose to exit.
 *
 * Sample input:
 *   1
 *   10 5
 *   5
 *   2 8
 *   0
 * Sample output:
 *   10.00 + 5.00 = 15.00
 *   2.00 ^ 8 = 256.00
 *   Goodbye!
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q113_menu_calculator.c
 */

#include <stdio.h>

/*
 * We implement power by hand instead of using pow() from <math.h>.
 * WHY: the task constraint says "without pow()". We support an integer
 * exponent here, which is the common placement-question version. A negative
 * exponent gives the reciprocal of the positive power.
 */
static double my_power(double base, int exponent)
{
    int positive_exp = exponent < 0 ? -exponent : exponent; /* absolute value */
    double result = 1.0;

    /* Multiply base by itself 'positive_exp' times. */
    for (int i = 0; i < positive_exp; i++) {
        result *= base;
    }

    /* If the exponent was negative, the answer is 1 / result. */
    if (exponent < 0) {
        if (result == 0.0) {
            return 0.0; /* avoid divide-by-zero; base was 0 */
        }
        return 1.0 / result;
    }
    return result;
}

/* Print the menu of choices so the user knows what to type. */
static void print_menu(void)
{
    printf("\n===== Menu-Driven Calculator =====\n");
    printf("1. Add\n");
    printf("2. Subtract\n");
    printf("3. Multiply\n");
    printf("4. Divide\n");
    printf("5. Power (base ^ integer exponent)\n");
    printf("6. Modulus (integer remainder)\n");
    printf("0. Exit\n");
    printf("Enter your choice: ");
}

int main(void)
{
    int choice;

    /* Loop forever; the only way out is choice 0, which 'break's the loop. */
    while (1) {
        print_menu();

        /* scanf returns the count of items it read. If it isn't 1, the
         * user typed something that is not a number, so we stop safely. */
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        if (choice == 0) {
            printf("Goodbye!\n");
            break;
        }

        if (choice == 6) {
            /* Modulus only makes sense on integers, so read ints here. */
            int a, b;
            printf("Enter two integers: ");
            if (scanf("%d %d", &a, &b) != 2) {
                printf("Invalid numbers.\n");
                break;
            }
            if (b == 0) {
                printf("Error: modulus by zero is undefined.\n");
            } else {
                printf("%d %% %d = %d\n", a, b, a % b);
            }
            continue; /* go back to the top of the loop */
        }

        if (choice == 5) {
            /* Power: base is a double, exponent is an integer. */
            double base;
            int exponent;
            printf("Enter base and integer exponent: ");
            if (scanf("%lf %d", &base, &exponent) != 2) {
                printf("Invalid numbers.\n");
                break;
            }
            printf("%.2f ^ %d = %.2f\n", base, exponent, my_power(base, exponent));
            continue;
        }

        /* Choices 1-4 all work on two real numbers. */
        if (choice >= 1 && choice <= 4) {
            double x, y;
            printf("Enter two numbers: ");
            if (scanf("%lf %lf", &x, &y) != 2) {
                printf("Invalid numbers.\n");
                break;
            }

            switch (choice) {
                case 1:
                    printf("%.2f + %.2f = %.2f\n", x, y, x + y);
                    break;
                case 2:
                    printf("%.2f - %.2f = %.2f\n", x, y, x - y);
                    break;
                case 3:
                    printf("%.2f * %.2f = %.2f\n", x, y, x * y);
                    break;
                case 4:
                    if (y == 0.0) {
                        printf("Error: division by zero.\n");
                    } else {
                        printf("%.2f / %.2f = %.2f\n", x, y, x / y);
                    }
                    break;
                default:
                    /* unreachable, but keeps the compiler happy */
                    break;
            }
        } else {
            printf("Unknown choice. Please pick a number from the menu.\n");
        }
    }

    return 0;
}
