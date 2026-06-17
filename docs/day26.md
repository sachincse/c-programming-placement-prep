# Day 26 — Mini apps (part 1): menus, conditions & loops

Welcome to Day 26! 🎉 Today we stop learning tiny pieces and start gluing them together into **mini apps** — little programs that talk to the user, ask questions, make decisions, and repeat until the user is done. This is exactly the kind of thing interviewers at TCS, Accenture and Cognizant love, because it shows you can take all the small skills (loops, `if`, input) and build something that *behaves like a real program*.

## 🎯 What you'll learn today
- How to **read input** from a person while the program runs.
- How to use **loops** to keep asking again and again until something happens.
- How to use **`if` / `else if` / `else`** to make decisions.
- How to build a **menu** (a list of choices) using `switch`.
- How to keep a **running total** (like money in a bank, or a quiz score).
- How to compare a user's answer to the right answer.

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q101 | Create number guessing game | TCS, Accenture, Cognizant | [`src/day26/q101_number_guessing_game.c`](../src/day26/q101_number_guessing_game.c) |
| Q102 | Create voting eligibility system | TCS, Accenture, Cognizant | [`src/day26/q102_voting_eligibility.c`](../src/day26/q102_voting_eligibility.c) |
| Q103 | Create ATM simulation | TCS, Accenture, Cognizant | [`src/day26/q103_atm_simulation.c`](../src/day26/q103_atm_simulation.c) |
| Q104 | Create quiz application | TCS, Accenture, Cognizant | [`src/day26/q104_quiz_application.c`](../src/day26/q104_quiz_application.c) |

---

### Q101 — Create number guessing game

> Companies: TCS, Accenture, Cognizant

**1. What is it asking?**
The computer picks a secret number, and the player keeps guessing. After each guess the program says **"too high"** or **"too low"** until the player guesses right. Example: the secret is `42`. Player guesses `50` → "too high". Player guesses `40` → "too low". Player guesses `42` → "Correct in 3 tries!" 🎉

**2. Real-life analogy** 💡
It's like the "hot and cold" game with a friend who hid a toy. You walk around guessing where it is, and your friend keeps saying "warmer" or "colder" until you find it.

**3. New ideas you'll meet here**
- **`while` loop** — a way to repeat the same steps over and over until a condition becomes false.
- **`scanf`** — a command that reads a number the user types on the keyboard.
- **`rand`** — a built-in helper that gives a random (surprise) number.
- **`srand` with `time`** — a way to make `rand` give a *different* surprise number every time you run the program (otherwise it gives the same one each run).
- **counter variable** — a normal number we increase by one every time something happens (here, every guess).
- **modulo `%`** — the "remainder after division" operator; we use it to squeeze a big random number into a small range.

**4. The plan (in human words)**
1. Make the random helper fresh so the secret changes each run.
2. Pick a secret number between `1` and `100`.
3. Set a counter `tries` to `0`.
4. Repeat forever: ask the player for a guess, add `1` to `tries`.
5. If the guess is bigger than the secret, print "Too high".
6. If the guess is smaller, print "Too low".
7. If the guess equals the secret, print "Correct!" and the number of tries, then stop.

**5. Diagram**

```mermaid
flowchart TD
    A["Pick secret 1 to 100, tries = 0"] --> B["Ask player for a guess"]
    B --> C["tries = tries + 1"]
    C --> D{"guess equals secret ?"}
    D -- yes --> E["Print Correct and tries, stop"]
    D -- no --> F{"guess greater than secret ?"}
    F -- yes --> G["Print Too high"]
    F -- no --> H["Print Too low"]
    G --> B
    H --> B
```

How the secret is squeezed into 1..100:

```text
rand() gives a HUGE number, e.g. 1804289383
   value % 100   -> 0..99   (remainder after dividing by 100)
   + 1           -> 1..100  (shift so the smallest is 1)
Result secret = (1804289383 % 100) + 1 = 83 + 1 = 84
```

**6. Build it step by step**

Step A — pick a secret and show it works:

```c
#include <stdio.h>
#include <stdlib.h>   /* for rand and srand */
#include <time.h>     /* for time, used to seed randomness */

int main(void) {
    srand((unsigned int)time(NULL)); /* fresh randomness each run */
    int secret = (rand() % 100) + 1; /* a number from 1 to 100  */
    printf("Secret (for testing): %d\n", secret);
    return 0;
}
```

```text
Secret (for testing): 84
```

Step B — add the guessing loop (we temporarily print the secret so we can test):

```c
int secret = (rand() % 100) + 1;
int guess = 0;
int tries = 0;
while (guess != secret) {     /* keep going until they match */
    printf("Enter your guess (1-100): ");
    scanf("%d", &guess);      /* &guess means store the typed number into guess */
    tries = tries + 1;        /* count this attempt */
    if (guess > secret)
        printf("Too high!\n");
    else if (guess < secret)
        printf("Too low!\n");
}
printf("Correct in %d tries!\n", tries);
```

```text
Enter your guess (1-100): 50
Too low!
Enter your guess (1-100): 75
Too low!
Enter your guess (1-100): 84
Correct in 3 tries!
```

**7. Full program**

> 📂 Also saved as [`src/day26/q101_number_guessing_game.c`](../src/day26/q101_number_guessing_game.c)

```c
#include <stdio.h>
#include <stdlib.h>   /* rand, srand */
#include <time.h>     /* time         */

int main(void) {
    /* Seed the random generator with the current time so the secret
       number is different every time we run the program. */
    srand((unsigned int)time(NULL));

    int secret = (rand() % 100) + 1; /* secret number from 1 to 100 */
    int guess = 0;                   /* what the player types       */
    int tries = 0;                   /* how many guesses they made  */

    printf("I am thinking of a number between 1 and 100.\n");

    /* Keep asking until the guess equals the secret. */
    while (guess != secret) {
        printf("Enter your guess: ");
        if (scanf("%d", &guess) != 1) { /* check we really got a number */
            printf("Please type a whole number.\n");
            return 0;
        }
        tries = tries + 1; /* one more attempt */

        if (guess > secret) {
            printf("Too high! Try a smaller number.\n");
        } else if (guess < secret) {
            printf("Too low! Try a bigger number.\n");
        }
    }

    printf("Correct! You got it in %d tries. Well done!\n", tries);
    return 0;
}
```

**8. Dry run** (secret = `42`)

| Step | guess | tries | output |
|------|-------|-------|--------|
| 1 | 60 | 1 | Too high! |
| 2 | 30 | 2 | Too low! |
| 3 | 45 | 3 | Too high! |
| 4 | 42 | 4 | Correct! You got it in 4 tries. |

**9. Sample input / output**

```text
I am thinking of a number between 1 and 100.
Enter your guess: 60
Too high! Try a smaller number.
Enter your guess: 30
Too low! Try a bigger number.
Enter your guess: 45
Too high! Try a smaller number.
Enter your guess: 42
Correct! You got it in 4 tries. Well done!
```

**10. Watch out!** ⚠️
- Forgetting the `&` in `scanf("%d", &guess)` — without it the program crashes. The `&` means "the place where guess lives".
- Forgetting `srand(...)` — then `rand()` gives the *same* secret every single run.
- Starting `guess` equal to the secret by accident (e.g. both `0`) would skip the loop. We start `guess` at `0` and the secret is at least `1`, so we are safe.

**11. Speed (complexity)**
We do a fixed tiny amount of work per guess, and the number of guesses depends on the player, not the data size. Memory is just a few variables, so space is constant — **O(1)** space, and effectively constant work per guess.

**12. Interview tip** 🎯
Mention that smart players use **binary search** (always guess the middle) to win in about 7 tries for 1–100 — interviewers love when you connect a game to an algorithm.

---

### Q102 — Create voting eligibility system

> Companies: TCS, Accenture, Cognizant

**1. What is it asking?**
Ask each person their age and citizenship, then say whether they are allowed to vote (in India you must be **18 or older** and a citizen). Keep checking people until the user chooses to stop. Example: age `20`, citizen `yes` → "Eligible to vote". Age `15` → "Not eligible (too young)".

**2. Real-life analogy** 💡
It's like a guard at a gate checking IDs: "Are you old enough? Do you belong here?" If both answers are yes, you may enter.

**3. New ideas you'll meet here**
- **`if` / `else if` / `else`** — a way to choose between several outcomes based on conditions.
- **logical AND `&&`** — joins two conditions; both must be true for the whole thing to be true.
- **char input** — reading a single letter (like `y` or `n`) the user types.
- **`do...while` loop** — a loop that always runs *at least once*, then repeats while a condition holds (perfect for "keep going until they say stop").
- **space in `scanf(" %c")`** — a tiny trick: the space tells `scanf` to skip leftover Enter-key characters before reading a letter.

**4. The plan (in human words)**
1. Start a loop that runs at least once.
2. Ask for the person's age.
3. Ask if they are a citizen (`y` or `n`).
4. If age is `18` or more **and** they are a citizen, print "Eligible".
5. Otherwise print why they are *not* eligible.
6. Ask "Check another person? (y/n)". If yes, repeat; if no, stop.

**5. Diagram**

```mermaid
flowchart TD
    A["Ask age and citizenship"] --> B{"age greater than or equal to 18 AND citizen ?"}
    B -- yes --> C["Print Eligible to vote"]
    B -- no --> D["Print Not eligible and the reason"]
    C --> E{"Check another person ?"}
    D --> E
    E -- yes --> A
    E -- no --> F["Stop"]
```

A small table of decisions:

```text
age   citizen   result
 20      y       Eligible
 17      y       Not eligible (too young)
 25      n       Not eligible (not a citizen)
 16      n       Not eligible (too young AND not a citizen)
```

**6. Build it step by step**

Step A — one check for one person:

```c
#include <stdio.h>

int main(void) {
    int age;
    char citizen;
    printf("Enter age: ");
    scanf("%d", &age);
    printf("Citizen? (y/n): ");
    scanf(" %c", &citizen);   /* the space skips the leftover Enter */

    if (age >= 18 && citizen == 'y')
        printf("Eligible to vote.\n");
    else
        printf("Not eligible.\n");
    return 0;
}
```

```text
Enter age: 20
Citizen? (y/n): y
Eligible to vote.
```

Step B — explain *why* not eligible, with clearer messages:

```c
if (age >= 18 && citizen == 'y') {
    printf("Eligible to vote!\n");
} else if (age < 18) {
    printf("Not eligible: you must be at least 18.\n");
} else {
    printf("Not eligible: only citizens can vote.\n");
}
```

```text
Enter age: 16
Citizen? (y/n): y
Not eligible: you must be at least 18.
```

Step C — wrap it in a `do...while` so we can check many people:

```c
char again;
do {
    /* ... ask age + citizen + print result (from above) ... */
    printf("Check another person? (y/n): ");
    scanf(" %c", &again);
} while (again == 'y' || again == 'Y');
```

**7. Full program**

> 📂 Also saved as [`src/day26/q102_voting_eligibility.c`](../src/day26/q102_voting_eligibility.c)

```c
#include <stdio.h>

int main(void) {
    char again; /* used to decide whether to check another person */

    do {
        int age;        /* person's age in years          */
        char citizen;   /* 'y' if they are a citizen       */

        printf("Enter age: ");
        if (scanf("%d", &age) != 1) {        /* make sure a number came in */
            printf("Invalid age. Stopping.\n");
            return 0;
        }

        printf("Are you a citizen? (y/n): ");
        scanf(" %c", &citizen); /* leading space skips the leftover newline */

        /* Both rules must hold: old enough AND a citizen. */
        if (age >= 18 && (citizen == 'y' || citizen == 'Y')) {
            printf("Result: Eligible to vote!\n");
        } else if (age < 18) {
            printf("Result: Not eligible - you must be at least 18.\n");
        } else {
            printf("Result: Not eligible - only citizens can vote.\n");
        }

        printf("Check another person? (y/n): ");
        scanf(" %c", &again);
        printf("\n");
    } while (again == 'y' || again == 'Y'); /* repeat while user says yes */

    printf("Goodbye!\n");
    return 0;
}
```

**8. Dry run** (two people)

| Step | age | citizen | result | again |
|------|-----|---------|--------|-------|
| 1 | 20 | y | Eligible to vote! | y |
| 2 | 15 | y | Not eligible - must be at least 18 | n |
| 3 | — | — | Goodbye! | — |

**9. Sample input / output**

```text
Enter age: 20
Are you a citizen? (y/n): y
Result: Eligible to vote!
Check another person? (y/n): y

Enter age: 15
Are you a citizen? (y/n): y
Result: Not eligible - you must be at least 18.
Check another person? (y/n): n

Goodbye!
```

**10. Watch out!** ⚠️
- Forgetting the leading **space** in `scanf(" %c", ...)` — without it the program reads the old Enter key instead of the letter.
- Using `=` (assign) instead of `==` (compare) inside the `if` — a classic bug.
- Only checking the lowercase `y`. We also allow `Y` so capital letters work too.

**11. Speed (complexity)**
Each person takes a fixed handful of comparisons, so the work per person is constant — **O(1)** per person, **O(1)** space (just a few variables).

**12. Interview tip** 🎯
Say the magic word: *validation*. Real systems reject bad input (negative ages, wrong letters) instead of trusting the user blindly.

---

### Q103 — Create ATM simulation

> Companies: TCS, Accenture, Cognizant

**1. What is it asking?**
Pretend to be a cash machine. Show a **menu**: Check balance, Deposit (add money), Withdraw (take money), Exit. The machine keeps a running balance and updates it after each action. Example: balance starts at `1000`, deposit `500` → balance `1500`, withdraw `2000` → "Not enough money".

**2. Real-life analogy** 💡
It's exactly a real ATM at the bank: a screen with buttons, a number that goes up when you put money in and down when you take money out, and it refuses if your account is too empty.

**3. New ideas you'll meet here**
- **menu** — a printed list of numbered choices the user picks from.
- **`switch` statement** — a clean way to do different things for each choice (case 1, case 2, ...).
- **`double`** — a number type that can hold *decimals*, good for money like `1500.50`.
- **running balance** — one variable we keep updating instead of starting over.
- **guard condition** — an `if` that protects against bad actions (you can't withdraw more than you have).
- **infinite loop with break** — `while (1)` runs forever, and `break` jumps out when the user picks Exit.

**4. The plan (in human words)**
1. Start with some balance, say `1000`.
2. Repeat forever:
3. Print the menu (1 Balance, 2 Deposit, 3 Withdraw, 4 Exit).
4. Read the choice.
5. If `1`, show the balance.
6. If `2`, ask an amount and add it to the balance.
7. If `3`, ask an amount; if there is enough, subtract it, else say "insufficient funds".
8. If `4`, say goodbye and break out of the loop.
9. Anything else: "invalid choice".

**5. Diagram**

```mermaid
flowchart TD
    A["balance = 1000"] --> B["Show menu, read choice"]
    B --> C{"choice ?"}
    C -- 1 --> D["Print balance"]
    C -- 2 --> E["Read amount, balance = balance + amount"]
    C -- 3 --> F{"amount less than or equal to balance ?"}
    C -- 4 --> G["Print Goodbye, stop"]
    C -- other --> H["Print Invalid choice"]
    F -- yes --> I["balance = balance - amount"]
    F -- no --> J["Print Insufficient funds"]
    D --> B
    E --> B
    I --> B
    J --> B
    H --> B
```

The balance as one box that changes over time:

```text
 start    +500 deposit   -300 withdraw
[1000] --> [1500]      --> [1200]
```

**6. Build it step by step**

Step A — show a menu and read a choice:

```c
#include <stdio.h>

int main(void) {
    int choice;
    printf("1. Balance  2. Deposit  3. Withdraw  4. Exit\n");
    printf("Choose: ");
    scanf("%d", &choice);
    printf("You chose %d\n", choice);
    return 0;
}
```

```text
1. Balance  2. Deposit  3. Withdraw  4. Exit
Choose: 2
You chose 2
```

Step B — react to the choice with `switch`:

```c
double balance = 1000.0;
double amount;
switch (choice) {
    case 1:
        printf("Balance: %.2f\n", balance);
        break;
    case 2:
        printf("Amount to deposit: ");
        scanf("%lf", &amount);  /* %lf reads a double */
        balance += amount;      /* same as balance = balance + amount */
        printf("New balance: %.2f\n", balance);
        break;
    /* case 3 and 4 added in the full program */
}
```

```text
Amount to deposit: 500
New balance: 1500.00
```

Step C — protect the withdraw with a guard:

```c
case 3:
    printf("Amount to withdraw: ");
    scanf("%lf", &amount);
    if (amount <= balance) {     /* only if there is enough money */
        balance -= amount;
        printf("Please take your cash. Balance: %.2f\n", balance);
    } else {
        printf("Insufficient funds! Balance: %.2f\n", balance);
    }
    break;
```

**7. Full program**

> 📂 Also saved as [`src/day26/q103_atm_simulation.c`](../src/day26/q103_atm_simulation.c)

```c
#include <stdio.h>

int main(void) {
    double balance = 1000.0; /* money in the account; double holds decimals */
    int choice;              /* the menu option the user picks              */
    double amount;           /* deposit or withdraw amount                  */

    /* while (1) means "loop forever"; we leave it with break on Exit. */
    while (1) {
        printf("\n===== ATM MENU =====\n");
        printf("1. Check balance\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Exit\n");
        printf("Choose an option: ");

        if (scanf("%d", &choice) != 1) { /* bad input ends the session safely */
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Your balance is %.2f\n", balance);
                break;

            case 2:
                printf("Enter amount to deposit: ");
                scanf("%lf", &amount);
                if (amount <= 0) {
                    printf("Amount must be positive.\n");
                } else {
                    balance += amount;
                    printf("Deposited. New balance: %.2f\n", balance);
                }
                break;

            case 3:
                printf("Enter amount to withdraw: ");
                scanf("%lf", &amount);
                if (amount <= 0) {
                    printf("Amount must be positive.\n");
                } else if (amount > balance) {
                    printf("Insufficient funds! Balance: %.2f\n", balance);
                } else {
                    balance -= amount;
                    printf("Please collect cash. New balance: %.2f\n", balance);
                }
                break;

            case 4:
                printf("Thank you for banking with us. Goodbye!\n");
                return 0; /* leaves main, ending the program */

            default:
                printf("Invalid choice. Please pick 1-4.\n");
                break;
        }
    }

    return 0;
}
```

**8. Dry run** (start balance `1000`)

| Step | choice | amount | balance | output |
|------|--------|--------|---------|--------|
| 1 | 1 | — | 1000.00 | Your balance is 1000.00 |
| 2 | 2 | 500 | 1500.00 | Deposited. New balance: 1500.00 |
| 3 | 3 | 2000 | 1500.00 | Insufficient funds! Balance: 1500.00 |
| 4 | 3 | 300 | 1200.00 | Please collect cash. New balance: 1200.00 |
| 5 | 4 | — | 1200.00 | Goodbye! |

**9. Sample input / output**

```text
===== ATM MENU =====
1. Check balance
2. Deposit
3. Withdraw
4. Exit
Choose an option: 2
Enter amount to deposit: 500
Deposited. New balance: 1500.00

===== ATM MENU =====
1. Check balance
2. Deposit
3. Withdraw
4. Exit
Choose an option: 3
Enter amount to withdraw: 2000
Insufficient funds! Balance: 1500.00

===== ATM MENU =====
1. Check balance
2. Deposit
3. Withdraw
4. Exit
Choose an option: 4
Thank you for banking with us. Goodbye!
```

**10. Watch out!** ⚠️
- Forgetting `break;` after each `case` — without it the program "falls through" and runs the next case too. (Exit uses `return 0;` which also stops things.)
- Using `%d` to read money — money has decimals, so use `%lf` with a `double`.
- Letting someone withdraw more than the balance — always guard with the `if (amount > balance)` check.
- Allowing negative deposits/withdrawals — we reject `amount <= 0`.

**11. Speed (complexity)**
Each menu action is a fixed amount of work no matter how big the balance is — **O(1)** time per action and **O(1)** space (just a few variables).

**12. Interview tip** 🎯
Say you'd add a **PIN check** before the menu and log every transaction — interviewers like seeing security and record-keeping in a "bank" question.

---

### Q104 — Create quiz application

> Companies: TCS, Accenture, Cognizant

**1. What is it asking?**
Ask the user a series of multiple-choice questions. For each, read their answer, check if it's correct, and keep a **score**. At the end, show how many they got right and a friendly message. Example: 3 questions, user gets 2 right → "You scored 2 out of 3".

**2. Real-life analogy** 💡
It's like a teacher giving a short pop quiz: she reads a question, you answer, she ticks a tally for each correct answer, then tells you your total at the end.

**3. New ideas you'll meet here**
- **arrays** — a row of boxes holding many values under one name (here: the questions and the correct answers).
- **array index** — the box number, starting at `0`, used to pick one item out of the array.
- **`for` loop** — a loop that counts from a start to an end, perfect for going through every question.
- **string array `char *[]`** — a list of text lines (each question is a sentence).
- **parallel arrays** — two arrays lined up so position `i` in one matches position `i` in the other (question `i` and answer `i`).
- **score counter** — a number we add `1` to each time the answer is correct.

**4. The plan (in human words)**
1. Make a list of questions and a matching list of correct answers (letters `a`/`b`/`c`/`d`).
2. Set `score` to `0`.
3. For each question (index `0` up to the last):
4. Print the question.
5. Read the user's answer letter.
6. If it matches the correct answer for that index, add `1` to `score`.
7. After all questions, print the final score and a message.

**5. Diagram**

```mermaid
flowchart TD
    A["score = 0, i = 0"] --> B{"i less than number of questions ?"}
    B -- no --> F["Print final score, stop"]
    B -- yes --> C["Print question at index i, read answer"]
    C --> D{"answer equals correct at index i ?"}
    D -- yes --> E["score = score + 1"]
    D -- no --> G["Move on"]
    E --> H["i = i + 1"]
    G --> H
    H --> B
```

How the two parallel arrays line up (index `i` matches across both):

```text
 index:        0          1          2
 questions: ["2+2=?"]  ["Cap of"] ["Color"]
 answers:   [ 'b'   ]  [ 'a'   ]  [ 'c'   ]
                ^ at index 1, question[1] pairs with answer[1]
```

**6. Build it step by step**

Step A — store questions and answers in parallel arrays:

```c
#include <stdio.h>

int main(void) {
    /* char * means "a piece of text". This is a list of 3 questions. */
    const char *questions[3] = {
        "2 + 2 = ?  (a)3 (b)4 (c)5",
        "Capital of France?  (a)Paris (b)Rome (c)Berlin",
        "Sky color on a clear day?  (a)Green (b)Red (c)Blue"
    };
    const char answers[3] = { 'b', 'a', 'c' }; /* correct letters */
    printf("First question: %s (answer %c)\n", questions[0], answers[0]);
    return 0;
}
```

```text
First question: 2 + 2 = ?  (a)3 (b)4 (c)5 (answer b)
```

Step B — loop through all questions and read answers:

```c
int score = 0;
char reply;
for (int i = 0; i < 3; i++) {      /* i goes 0, 1, 2 */
    printf("Q%d: %s\n", i + 1, questions[i]);
    printf("Your answer: ");
    scanf(" %c", &reply);          /* read one letter */
    if (reply == answers[i]) {     /* compare to the matching answer */
        printf("Correct!\n");
        score++;                   /* same as score = score + 1 */
    } else {
        printf("Wrong. Correct was %c\n", answers[i]);
    }
}
printf("Score: %d/3\n", score);
```

```text
Q1: 2 + 2 = ?  (a)3 (b)4 (c)5
Your answer: b
Correct!
Score so far builds up...
```

**7. Full program**

> 📂 Also saved as [`src/day26/q104_quiz_application.c`](../src/day26/q104_quiz_application.c)

```c
#include <stdio.h>

#define NUM_QUESTIONS 4 /* one place to change how many questions there are */

int main(void) {
    /* Parallel arrays: questions[i] goes with answers[i]. */
    const char *questions[NUM_QUESTIONS] = {
        "1) 2 + 2 = ?            (a) 3   (b) 4    (c) 5",
        "2) Capital of France?   (a) Rome (b) Paris (c) Berlin",
        "3) Sky on a clear day?  (a) Green (b) Red  (c) Blue",
        "4) Largest planet?      (a) Earth (b) Mars (c) Jupiter"
    };
    const char answers[NUM_QUESTIONS] = { 'b', 'b', 'c', 'c' };

    int score = 0;   /* counts correct answers */
    char reply;      /* the letter the user types */

    printf("===== QUIZ TIME =====\n");
    printf("Type a, b, or c for each question.\n\n");

    /* Walk through every question using its index i. */
    for (int i = 0; i < NUM_QUESTIONS; i++) {
        printf("%s\n", questions[i]);
        printf("Your answer: ");
        scanf(" %c", &reply); /* leading space skips the leftover newline */

        if (reply == answers[i]) {
            printf("Correct! \n\n");
            score++;          /* add one to the score */
        } else {
            printf("Wrong. The correct answer was %c.\n\n", answers[i]);
        }
    }

    /* Show the final result. */
    printf("===== RESULT =====\n");
    printf("You scored %d out of %d.\n", score, NUM_QUESTIONS);

    if (score == NUM_QUESTIONS) {
        printf("Perfect score! Amazing!\n");
    } else if (score >= NUM_QUESTIONS / 2) {
        printf("Good job, keep practising!\n");
    } else {
        printf("Keep studying, you will get there!\n");
    }

    return 0;
}
```

**8. Dry run** (answers typed: `b`, `a`, `c`, `c`)

| Step (i) | question | reply | correct | score |
|----------|----------|-------|---------|-------|
| 0 | Q1 | b | b ✔ | 1 |
| 1 | Q2 | a | b - wrong | 1 |
| 2 | Q3 | c | c ✔ | 2 |
| 3 | Q4 | c | c ✔ | 3 |
| end | — | — | — | 3 out of 4 |

**9. Sample input / output**

```text
===== QUIZ TIME =====
Type a, b, or c for each question.

1) 2 + 2 = ?            (a) 3   (b) 4    (c) 5
Your answer: b
Correct! 

2) Capital of France?   (a) Rome (b) Paris (c) Berlin
Your answer: a
Wrong. The correct answer was b.

3) Sky on a clear day?  (a) Green (b) Red  (c) Blue
Your answer: c
Correct! 

4) Largest planet?      (a) Earth (b) Mars (c) Jupiter
Your answer: c
Correct! 

===== RESULT =====
You scored 3 out of 4.
Good job, keep practising!
```

**10. Watch out!** ⚠️
- Mixing up the two parallel arrays — question `i` must always pair with answer `i`. Keep them in the same order.
- Going past the last index (writing `i <= NUM_QUESTIONS`) reads a box that doesn't exist. Use `i < NUM_QUESTIONS`.
- Forgetting the leading space in `scanf(" %c", ...)`, so it reads the old Enter instead of a letter.
- Comparing letters case-sensitively — typing `B` would count as wrong here. (You could fix this with `tolower` from `<ctype.h>`.)

**11. Speed (complexity)**
We look at each question exactly once, so the time grows in step with the number of questions — **O(n)** time where `n` is the question count. We store `n` questions, so space is **O(n)**.

**12. Interview tip** 🎯
Mention **`tolower`** so `A` and `a` both count, and loading questions from a file so the quiz is easy to update without changing code.

---

## ✅ Recap
- A **`while` / `do...while`** loop keeps a program running until the user is done — the heart of every mini app. 🔁
- **`if` / `else if` / `else`** and **`&&`** let your program make smart decisions (eligibility, enough balance, right answer).
- A **`switch`** statement is the clean way to build a numbered **menu**.
- A **counter** (tries, score) and a **running total** (balance) are just one variable you keep updating.
- **Arrays** with a **`for` loop** let you handle many items (quiz questions) with very little code.
- Always **validate input** and **guard** against bad actions (withdrawing too much, wrong letters) — that's what turns toy code into real software.

Next: [Day 27](../docs/day27.md) ➡️
