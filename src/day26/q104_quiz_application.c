/*
 * Q104 — Create quiz application
 * Companies: TCS, Accenture, Cognizant
 *
 * Problem: A menu-driven multiple-choice quiz. Questions are stored in an
 *          array of structs. The user answers each question, the app scores
 *          the attempt, and reports a percentage grade. No file I/O.
 *
 * Sample input:
 *   1        (Start quiz)
 *   2        (answer to Q1)
 *   1        (answer to Q2)
 *   ...
 *   3        (Exit)
 * Sample output:
 *   Correct!
 *   Your score: 3/4 (75.00%)
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q104_quiz_application.c
 */

#include <stdio.h>  /* printf, scanf */

#define NUM_OPTIONS 4   /* every question has exactly 4 choices */

/* One quiz question: the text, its four options, and the index (0..3)
 * of the correct option. Bundling them in a struct keeps each question
 * as a single, easy-to-extend unit. */
struct Question {
    char text[120];
    char options[NUM_OPTIONS][60];
    int  correct;  /* 0-based index of the right option */
};

int main(void)
{
    /* The quiz bank is fixed/in-memory. Marking it const documents that we
     * only ever read these questions, never modify them. */
    const struct Question quiz[] = {
        {
            "Which keyword defines a constant macro in C?",
            { "const", "#define", "static", "final" },
            1
        },
        {
            "What is the size of 'char' in C (in bytes)?",
            { "1", "2", "4", "8" },
            0
        },
        {
            "Which symbol gets the address of a variable?",
            { "*", "&", "%", "#" },
            1
        },
        {
            "Which function reads a whole line including spaces?",
            { "scanf", "getchar", "fgets", "gets" },
            2
        }
    };

    /* Compute the number of questions from the array itself so adding a new
     * question never requires touching this count. */
    const int total = (int) (sizeof quiz / sizeof quiz[0]);

    int choice;

    while (1) {
        printf("\n===== QUIZ APPLICATION =====\n");
        printf("1. Start quiz\n");
        printf("2. Show number of questions\n");
        printf("3. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1: {
                int score = 0;

                for (int q = 0; q < total; q++) {
                    printf("\nQ%d. %s\n", q + 1, quiz[q].text);
                    for (int o = 0; o < NUM_OPTIONS; o++) {
                        /* Show options as 1..4 for the user (friendlier),
                         * but store/compare as 0-based internally. */
                        printf("  %d) %s\n", o + 1, quiz[q].options[o]);
                    }

                    int answer;
                    printf("Your answer (1-%d): ", NUM_OPTIONS);
                    if (scanf("%d", &answer) != 1) {
                        printf("Invalid input. Quiz aborted.\n");
                        score = -1;  /* sentinel: abort, skip the summary */
                        break;
                    }

                    /* Convert the 1-based user input to a 0-based index and
                     * validate the range before comparing. */
                    if (answer - 1 == quiz[q].correct) {
                        printf("Correct!\n");
                        score++;
                    } else {
                        printf("Wrong. Correct answer: %d) %s\n",
                               quiz[q].correct + 1,
                               quiz[q].options[quiz[q].correct]);
                    }
                }

                if (score >= 0) {
                    /* Multiply by 100.0 (a double) so the division is done
                     * in floating point, not truncating integer division. */
                    double percent = (score * 100.0) / total;
                    printf("\nYour score: %d/%d (%.2f%%)\n",
                           score, total, percent);
                }
                break;
            }
            case 2:
                printf("This quiz has %d question(s).\n", total);
                break;
            case 3:
                printf("Thanks for taking the quiz. Goodbye!\n");
                return 0;
            default:
                printf("Unknown option. Please choose 1-3.\n");
                break;
        }
    }

    return 0;
}
