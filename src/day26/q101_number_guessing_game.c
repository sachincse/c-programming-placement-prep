/*
 * Q101 — Create number guessing game
 * Companies: TCS, Accenture, Cognizant
 *
 * Problem: A menu-driven number guessing game where the player tries to
 *          guess a secret number within a range, with hints (too high / too
 *          low) and a limited number of attempts.
 *
 * Sample input:
 *   1        (menu: Play game)
 *   50       (guess)
 *   25       (guess)
 *   ...
 *   3        (menu: Exit)
 * Sample output:
 *   Too high! Try a lower number.
 *   Too low! Try a higher number.
 *   Correct! You guessed it in 4 attempts.
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q101_number_guessing_game.c
 */

#include <stdio.h>   /* printf, scanf */
#include <stdlib.h>  /* rand, srand   */
#include <time.h>    /* time (seed)   */

/* Range of the secret number and the maximum guesses allowed.
 * Using #define keeps "magic numbers" out of the logic and makes the
 * difficulty easy to tune in one place. */
#define LOW_BOUND   1
#define HIGH_BOUND  100
#define MAX_TRIES   7

/*
 * play_game: runs one full round of the guessing game.
 * We pass nothing because the round is self-contained; it reads guesses
 * from the user and prints hints until the player wins or runs out of tries.
 */
static void play_game(void)
{
    /* rand() % range gives 0..range-1, so add LOW_BOUND to shift it into
     * the [LOW_BOUND, HIGH_BOUND] window. */
    int range  = HIGH_BOUND - LOW_BOUND + 1;
    int secret = LOW_BOUND + (rand() % range);

    int guess = 0;     /* the player's current guess  */
    int tries = 0;     /* how many guesses used so far */
    int won   = 0;     /* flag: 1 once the player wins */

    printf("\nI'm thinking of a number between %d and %d.\n",
           LOW_BOUND, HIGH_BOUND);
    printf("You have %d attempts. Good luck!\n", MAX_TRIES);

    /* Loop until the player wins OR uses up all attempts. */
    while (tries < MAX_TRIES) {
        printf("Attempt %d/%d - enter your guess: ", tries + 1, MAX_TRIES);

        /* Always check scanf's return value: it returns the count of
         * successfully read items. If it isn't 1, the input was not a
         * number, so we stop to avoid an infinite loop on bad input. */
        if (scanf("%d", &guess) != 1) {
            printf("Invalid input. Ending this round.\n");
            return;
        }

        tries++;  /* count this attempt */

        if (guess < secret) {
            printf("Too low! Try a higher number.\n");
        } else if (guess > secret) {
            printf("Too high! Try a lower number.\n");
        } else {
            printf("Correct! You guessed it in %d attempt(s).\n", tries);
            won = 1;
            break;  /* no need to keep looping after a win */
        }
    }

    /* If the loop ended without a win, the player ran out of attempts. */
    if (!won) {
        printf("Out of attempts! The number was %d.\n", secret);
    }
}

int main(void)
{
    int choice;  /* the menu option the user selects */

    /* Seed the random generator ONCE with the current time so the secret
     * number differs each run. Seeding inside play_game would re-seed every
     * round and could repeat numbers. */
    srand((unsigned int) time(NULL));

    /* Classic menu-driven loop: show options, read a choice, act on it. */
    while (1) {
        printf("\n===== NUMBER GUESSING GAME =====\n");
        printf("1. Play game\n");
        printf("2. Show rules\n");
        printf("3. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            /* Non-numeric input would otherwise loop forever, so bail out. */
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1:
                play_game();
                break;
            case 2:
                printf("\nGuess the secret number between %d and %d.\n",
                       LOW_BOUND, HIGH_BOUND);
                printf("You get %d attempts and hints after each guess.\n",
                       MAX_TRIES);
                break;
            case 3:
                printf("Thanks for playing. Goodbye!\n");
                return 0;  /* clean exit straight from main */
            default:
                printf("Unknown option. Please choose 1-3.\n");
                break;
        }
    }

    return 0;
}
