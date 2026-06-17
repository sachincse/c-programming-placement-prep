# Day 12 — Functions (part 2): wrapping earlier logic in functions

Welcome back! 👋 Today we take logic you already saw in earlier days (palindrome, Armstrong, Fibonacci, perfect number) and tuck each one inside its own little **function** — a named box of code you can call by name. Interviewers love this because clean, reusable functions show you can organize your thinking, not just make something work once.

## 🎯 What you'll learn today

- What a **function** is and why we put logic inside one (a reusable, named block of code).
- How to **return a value** from a function (hand an answer back to whoever called it).
- How to pass **parameters** (inputs you give the function to work on).
- Re-doing four classic problems the "tidy" way: palindrome, Armstrong, Fibonacci, perfect number.
- Loops, the **modulo** operator, and helper functions calling helper functions.

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q45 | Write function for palindrome | TCS, Infosys, Wipro | _(in this lesson)_ |
| Q46 | Write function for Armstrong | TCS, Infosys, Wipro | _(in this lesson)_ |
| Q47 | Write function for Fibonacci | TCS, Infosys, Wipro | _(in this lesson)_ |
| Q48 | Write function for perfect number | TCS, Infosys, Wipro | _(in this lesson)_ |

> 💡 This day has no separate `.c` file — the full programs inside this lesson are the complete code. Copy any "Full program" block into a file and compile it.

---

### Q45 — Write function for palindrome

> Companies: TCS, Infosys, Wipro

1. **What is it asking?** — A **palindrome** is a number (or word) that reads the same forwards and backwards. We must write a **function** (a named block of code) that answers "is this number a palindrome?" with yes or no. Example: input `121` -> output `Palindrome`. Input `123` -> output `Not palindrome`.

2. **Real-life analogy** 💡 — Think of the word "mom". Read it left-to-right or right-to-left — it's the same. A palindrome number is the same idea: flip it around and nothing changes.

3. **New ideas you'll meet here**
   - **Function** — a named recipe of steps; you "call" its name and it does its job.
   - **Parameter** — the input handed to the function (here, the number to check).
   - **Return value** — the answer the function hands back (here, 1 for yes, 0 for no).
   - **while-loop** — repeat steps while a condition is true (keep going while the number still has digits).
   - **modulo `%`** — gives the remainder after division; `125 % 10` is `5` (the last digit).
   - **integer division `/`** — for whole numbers, `125 / 10` is `12` (chops off the last digit).

4. **The plan (in human words)**
   1. Make a function `is_palindrome` that takes a number `n`.
   2. Remember the original number in a copy called `original`.
   3. Build the reversed number digit by digit: pull the last digit with `% 10`, glue it onto `reversed`, then drop that digit with `/ 10`.
   4. Repeat until the number becomes 0.
   5. If `reversed` equals `original`, return 1 (palindrome), else return 0.

5. **Diagram**

```mermaid
flowchart TD
    A["start with n, save original = n, reversed = 0"] --> B{"n greater than 0 ?"}
    B -- yes --> C["digit = n mod 10"]
    C --> D["reversed = reversed times 10 plus digit"]
    D --> E["n = n divide by 10"]
    E --> B
    B -- no --> F{"reversed equals original ?"}
    F -- yes --> G["return 1 palindrome"]
    F -- no --> H["return 0 not palindrome"]
```

Here is how `n = 121` shrinks while `reversed` grows:

```text
 step | n   | digit | reversed
 ---- | --- | ----- | --------
  0   | 121 |   -   |   0
  1   |  12 |   1   |   1
  2   |   1 |   2   |  12
  3   |   0 |   1   | 121   <- reversed == original (121)
```

6. **Build it step by step**

First, just grab the last digit and shrink the number:

```c
int n = 121;          // the number we want to check
int digit = n % 10;   // % 10 gives the LAST digit -> 1
n = n / 10;           // / 10 drops the last digit -> 12
```

```text
digit = 1
n     = 12
```

Now loop to build the reversed number fully:

```c
int n = 121;
int reversed = 0;          // start empty
while (n > 0) {            // keep going while digits remain
    int digit = n % 10;    // last digit
    reversed = reversed * 10 + digit; // shift left, add new digit
    n = n / 10;            // drop the digit we just used
}
// reversed is now 121
```

```text
reversed = 121
```

Finally, wrap it in a function that returns yes/no:

```c
int is_palindrome(int n) {
    int original = n;      // keep the starting value to compare later
    int reversed = 0;
    while (n > 0) {
        int digit = n % 10;
        reversed = reversed * 10 + digit;
        n = n / 10;
    }
    return reversed == original; // 1 if same, 0 if different
}
```

```text
is_palindrome(121) -> 1
is_palindrome(123) -> 0
```

7. **Full program**

```c
#include <stdio.h>

/* Returns 1 if n reads the same forwards and backwards, else 0.
   We reverse the number and compare it to the original. */
int is_palindrome(int n) {
    int original = n;   /* save the input so we can compare at the end */
    int reversed = 0;   /* we build the flipped number here */

    /* Pull digits off the back of n one at a time. */
    while (n > 0) {
        int digit = n % 10;                 /* last digit */
        reversed = reversed * 10 + digit;    /* push it onto reversed */
        n = n / 10;                          /* remove that digit */
    }

    return reversed == original;             /* 1 = yes, 0 = no */
}

int main(void) {
    int num;
    printf("Enter a number: ");
    if (scanf("%d", &num) != 1) {            /* make sure we read a number */
        printf("Invalid input.\n");
        return 0;
    }

    if (is_palindrome(num)) {
        printf("Palindrome\n");
    } else {
        printf("Not palindrome\n");
    }
    return 0;
}
```

8. **Dry run** (for input `121`)

| Step | n | digit | reversed | output |
|------|-----|-------|----------|--------|
| start | 121 | - | 0 | - |
| loop 1 | 12 | 1 | 1 | - |
| loop 2 | 1 | 2 | 12 | - |
| loop 3 | 0 | 1 | 121 | - |
| compare | - | - | 121 == 121 | Palindrome |

9. **Sample input / output**

```text
Enter a number: 121
Palindrome
```

```text
Enter a number: 123
Not palindrome
```

10. **Watch out!** ⚠️
    - You must **save the original** before the loop destroys `n`. Comparing `n` to `reversed` after the loop fails because `n` is now 0.
    - `reversed * 10 + digit` (not `+ digit * 10`) — order matters; shift first, then add.
    - Negative numbers like `-121` aren't palindromes in the usual sense; this code treats them as not-palindrome (loop body never runs).

11. **Speed (complexity)** — We touch each digit once. A number with `d` digits takes about `d` steps, so it's very fast — written as O(d) time. We use just a couple of variables, so O(1) extra space.

12. **Interview tip** 🎯 — Returning `reversed == original` directly (instead of an if/else) is a clean trick interviewers like: the comparison already gives 1 or 0.

---

### Q46 — Write function for Armstrong

> Companies: TCS, Infosys, Wipro

1. **What is it asking?** — An **Armstrong number** (for 3-digit numbers) is one where the sum of each digit raised to the power 3 equals the number itself. We write a function that returns yes/no. Example: input `153` -> `1*1*1 + 5*5*5 + 3*3*3 = 1 + 125 + 27 = 153` -> output `Armstrong`. Input `123` -> `1 + 8 + 27 = 36` -> output `Not Armstrong`.

2. **Real-life analogy** 💡 — Imagine each digit "pays a fee" equal to itself multiplied three times. If the total fees collected exactly equal the original number, it's a special Armstrong number — like a club where members' dues add up to the club's exact ID.

3. **New ideas you'll meet here**
   - **Power / cube** — multiplying a number by itself three times; `5*5*5 = 125`.
   - **Counting digits** — we first find how many digits the number has, so the rule works for any length.
   - **Helper logic inside a function** — the function does all the math and hands back one answer.
   - **`pow` from math.h** — a ready-made tool to raise a number to a power; needs `-lm` when compiling.
   - **`(int)` cast** — `pow` gives a decimal (double); we round it to a whole number with `(int)`.

4. **The plan (in human words)**
   1. Make a function `is_armstrong` that takes `n`.
   2. Count how many digits `n` has (call it `digits`).
   3. Walk through each digit; raise it to the power `digits`; add all those up into `sum`.
   4. If `sum` equals the original `n`, return 1, else 0.

5. **Diagram**

```mermaid
flowchart TD
    A["save original = n, count digits into d"] --> B["sum = 0, temp = n"]
    B --> C{"temp greater than 0 ?"}
    C -- yes --> D["digit = temp mod 10"]
    D --> E["sum = sum plus digit to the power d"]
    E --> F["temp = temp divide by 10"]
    F --> C
    C -- no --> G{"sum equals original ?"}
    G -- yes --> H["return 1 Armstrong"]
    G -- no --> I["return 0 not Armstrong"]
```

For `n = 153` (3 digits, so power = 3):

```text
 digit | digit^3
 ----- | -------
   3   |    27
   5   |   125
   1   |     1
        -------
 total =   153   <- equals the number, so Armstrong
```

6. **Build it step by step**

First, count the digits:

```c
int n = 153;
int temp = n;
int digits = 0;
while (temp > 0) {   // each loop chops one digit
    digits++;        // count it
    temp /= 10;
}
// digits = 3
```

```text
digits = 3
```

Now add up each digit raised to that power:

```c
#include <math.h>   // for pow()
int n = 153;
int digits = 3;     // found above
int sum = 0;
int temp = n;
while (temp > 0) {
    int digit = temp % 10;
    sum += (int) pow(digit, digits); // digit^digits, rounded to int
    temp /= 10;
}
// sum = 153
```

```text
sum = 153
```

Wrap it into a function returning yes/no:

```c
int is_armstrong(int n) {
    int original = n, temp = n, digits = 0, sum = 0;
    while (temp > 0) { digits++; temp /= 10; } // step 1: count digits
    temp = n;
    while (temp > 0) {                          // step 2: add powers
        int digit = temp % 10;
        sum += (int) pow(digit, digits);
        temp /= 10;
    }
    return sum == original;
}
```

```text
is_armstrong(153) -> 1
is_armstrong(123) -> 0
```

7. **Full program**

```c
#include <stdio.h>
#include <math.h>   /* pow() lives here; remember to compile with -lm */

/* Returns 1 if n is an Armstrong number, else 0.
   Each digit is raised to the power = (number of digits). */
int is_armstrong(int n) {
    int original = n;   /* keep the input for the final compare */
    int temp = n;
    int digits = 0;     /* how many digits n has */
    int sum = 0;        /* running total of digit^digits */

    /* Step 1: count the digits. */
    while (temp > 0) {
        digits++;
        temp /= 10;
    }

    /* Step 2: add each digit raised to 'digits'. */
    temp = n;                       /* reset to scan again */
    while (temp > 0) {
        int digit = temp % 10;      /* last digit */
        sum += (int) pow(digit, digits); /* round double to int */
        temp /= 10;
    }

    return sum == original;         /* 1 = yes, 0 = no */
}

int main(void) {
    int num;
    printf("Enter a number: ");
    if (scanf("%d", &num) != 1) {
        printf("Invalid input.\n");
        return 0;
    }

    if (is_armstrong(num)) {
        printf("Armstrong\n");
    } else {
        printf("Not Armstrong\n");
    }
    return 0;
}
```

8. **Dry run** (for input `153`, digits = 3)

| Step | temp | digit | digit^3 | sum |
|------|------|-------|---------|-----|
| start | 153 | - | - | 0 |
| loop 1 | 15 | 3 | 27 | 27 |
| loop 2 | 1 | 5 | 125 | 152 |
| loop 3 | 0 | 1 | 1 | 153 |
| compare | - | - | - | 153 == 153 -> Armstrong |

9. **Sample input / output**

```text
Enter a number: 153
Armstrong
```

```text
Enter a number: 123
Not Armstrong
```

10. **Watch out!** ⚠️
    - `pow` returns a `double` (a decimal). Always wrap it with `(int)` so a tiny rounding like `124.99999` doesn't break the compare.
    - You must **compile with `-lm`** (link the math library), e.g. `gcc -std=c11 -Wall -Wextra day12.c -lm`.
    - Don't hardcode power 3 — count the digits, so `9474` (4 digits) also works correctly.

11. **Speed (complexity)** — We scan the digits twice (once to count, once to sum). With `d` digits that's about `2*d` steps — still very fast, O(d) time and O(1) extra space.

12. **Interview tip** 🎯 — Mention you generalized it to any digit-count using "power = number of digits" — that shows depth beyond the textbook 3-digit version.

---

### Q47 — Write function for Fibonacci

> Companies: TCS, Infosys, Wipro

1. **What is it asking?** — The **Fibonacci series** starts `0, 1`, and every next number is the sum of the previous two. We write a function that prints the first `n` Fibonacci numbers. Example: input `7` -> output `0 1 1 2 3 5 8`.

2. **Real-life analogy** 💡 — Imagine rabbits 🐇: each month the new babies equal the total from the two months before. The count grows by adding the last two months together — that's Fibonacci.

3. **New ideas you'll meet here**
   - **Series / sequence** — a list of numbers following a rule.
   - **Two "memory" variables** — `a` and `b` hold the last two numbers so we can add them.
   - **for-loop** — repeat a block a fixed number of times (here, `n` times).
   - **void function** — a function that *does* something (prints) but hands back no value; its return type is `void`.
   - **swap / shuffle forward** — after printing, slide the values along: the new pair becomes (old b, a+b).

4. **The plan (in human words)**
   1. Make a function `print_fibonacci` that takes `n` (how many terms to print).
   2. Start with `a = 0` and `b = 1`.
   3. Loop `n` times: print `a`, then compute `next = a + b`, then shift: `a = b`, `b = next`.
   4. That's it — each print shows the next Fibonacci number.

5. **Diagram**

```mermaid
flowchart TD
    A["a = 0, b = 1, i = 0"] --> B{"i less than n ?"}
    B -- yes --> C["print a"]
    C --> D["next = a plus b"]
    D --> E["a = b, b = next"]
    E --> F["i = i plus 1"]
    F --> B
    B -- no --> G["done"]
```

How the pair `(a, b)` rolls forward:

```text
 i | print a | next = a+b | new a | new b
 - | ------- | ---------- | ----- | -----
 0 |    0    |     1      |   1   |   1
 1 |    1    |     2      |   1   |   2
 2 |    1    |     3      |   2   |   3
 3 |    2    |     5      |   3   |   5
 4 |    3    |     8      |   5   |   8
```

6. **Build it step by step**

First, set up the two starting values and print one number:

```c
int a = 0, b = 1;
printf("%d ", a);   // prints 0
```

```text
0
```

Now compute the next and shift forward once:

```c
int a = 0, b = 1;
int next = a + b;   // 0 + 1 = 1
a = b;              // a becomes 1
b = next;           // b becomes 1
```

```text
a = 1, b = 1
```

Put it in a loop inside a function:

```c
void print_fibonacci(int n) {
    int a = 0, b = 1;
    for (int i = 0; i < n; i++) { // repeat n times
        printf("%d ", a);         // show current term
        int next = a + b;         // the upcoming term
        a = b;                    // shuffle forward
        b = next;
    }
    printf("\n");
}
```

```text
print_fibonacci(7) prints: 0 1 1 2 3 5 8
```

7. **Full program**

```c
#include <stdio.h>

/* Prints the first n numbers of the Fibonacci series.
   Returns nothing (void) because its job is to print, not to compute one value. */
void print_fibonacci(int n) {
    int a = 0;   /* current term */
    int b = 1;   /* next term */

    for (int i = 0; i < n; i++) {
        printf("%d ", a);     /* show the current term */
        int next = a + b;     /* the term after b */
        a = b;                /* slide the window forward */
        b = next;
    }
    printf("\n");
}

int main(void) {
    int n;
    printf("How many terms? ");
    if (scanf("%d", &n) != 1 || n <= 0) { /* guard bad or zero input */
        printf("Please enter a positive number.\n");
        return 0;
    }

    print_fibonacci(n);
    return 0;
}
```

8. **Dry run** (for input `7`)

| Step (i) | printed a | next = a+b | new a | new b |
|----------|-----------|------------|-------|-------|
| 0 | 0 | 1 | 1 | 1 |
| 1 | 1 | 2 | 1 | 2 |
| 2 | 1 | 3 | 2 | 3 |
| 3 | 2 | 5 | 3 | 5 |
| 4 | 3 | 8 | 5 | 8 |
| 5 | 5 | 13 | 8 | 13 |
| 6 | 8 | 21 | 13 | 21 |

Output so far: `0 1 1 2 3 5 8`

9. **Sample input / output**

```text
How many terms? 7
0 1 1 2 3 5 8
```

10. **Watch out!** ⚠️
    - The function is `void` — don't try to `return` a number from it; it just prints.
    - Don't overwrite `a` before saving `next`; compute `next = a + b` first, then shift.
    - For large `n` the numbers grow fast and can overflow `int`; for big counts use `long long`.

11. **Speed (complexity)** — We loop exactly `n` times doing constant work each, so it's O(n) time. We keep only a few variables, so O(1) extra space (this loop version is much better than the slow recursive version).

12. **Interview tip** 🎯 — If asked, say the loop (iterative) approach is O(n); naive recursion is O(2^n) and far slower — knowing that contrast scores points.

---

### Q48 — Write function for perfect number

> Companies: TCS, Infosys, Wipro

1. **What is it asking?** — A **perfect number** equals the sum of its **proper divisors** (the numbers that divide it evenly, not counting itself). We write a function returning yes/no. Example: input `6` -> divisors `1, 2, 3` -> `1 + 2 + 3 = 6` -> output `Perfect`. Input `8` -> divisors `1, 2, 4` -> `7` -> output `Not perfect`.

2. **Real-life analogy** 💡 — Imagine 6 cookies 🍪 you can split evenly into groups of 1, 2, or 3. Add up those group sizes (1 + 2 + 3) and you get back 6 — the number "balances" perfectly with its own parts.

3. **New ideas you'll meet here**
   - **Divisor / factor** — a number that divides another with no remainder; `3` divides `6` because `6 % 3 == 0`.
   - **Proper divisor** — all divisors except the number itself.
   - **Accumulator** — a `sum` variable we keep adding into.
   - **for-loop with a condition** — try each candidate `i` from 1 up to `n-1`.
   - **modulo `%` test** — `n % i == 0` checks "does `i` divide `n` evenly?".

4. **The plan (in human words)**
   1. Make a function `is_perfect` that takes `n`.
   2. Start `sum = 0`.
   3. For each `i` from 1 to `n - 1`: if `n % i == 0` (i is a divisor), add `i` to `sum`.
   4. If `sum` equals `n`, return 1 (perfect), else 0.

5. **Diagram**

```mermaid
flowchart TD
    A["sum = 0, i = 1"] --> B{"i less than n ?"}
    B -- yes --> C{"n mod i equals 0 ?"}
    C -- yes --> D["sum = sum plus i"]
    C -- no --> E["i = i plus 1"]
    D --> E
    E --> B
    B -- no --> F{"sum equals n ?"}
    F -- yes --> G["return 1 perfect"]
    F -- no --> H["return 0 not perfect"]
```

Checking divisors of `6`:

```text
 i | n mod i | divisor? | sum
 - | ------- | -------- | ---
 1 |    0    |   yes    |  1
 2 |    0    |   yes    |  3
 3 |    0    |   yes    |  6
 4 |    2    |   no     |  6
 5 |    1    |   no     |  6
       sum = 6 == n -> Perfect
```

6. **Build it step by step**

First, test whether one number divides another:

```c
int n = 6, i = 3;
if (n % i == 0) {        // remainder 0 means i divides n
    // 3 IS a divisor of 6
}
```

```text
6 % 3 == 0  ->  3 is a divisor
```

Now add up all proper divisors:

```c
int n = 6;
int sum = 0;
for (int i = 1; i < n; i++) { // 1 up to n-1
    if (n % i == 0) {
        sum += i;             // collect the divisor
    }
}
// sum = 1 + 2 + 3 = 6
```

```text
sum = 6
```

Wrap into a function returning yes/no:

```c
int is_perfect(int n) {
    int sum = 0;
    for (int i = 1; i < n; i++) {
        if (n % i == 0) {
            sum += i;
        }
    }
    return sum == n;   // 1 if perfect, 0 otherwise
}
```

```text
is_perfect(6) -> 1
is_perfect(8) -> 0
```

7. **Full program**

```c
#include <stdio.h>

/* Returns 1 if n is a perfect number, else 0.
   A perfect number equals the sum of its proper divisors (excluding itself). */
int is_perfect(int n) {
    int sum = 0;   /* running total of divisors found */

    /* Try every candidate from 1 up to n-1. */
    for (int i = 1; i < n; i++) {
        if (n % i == 0) {   /* i divides n with no remainder */
            sum += i;       /* so add it to the total */
        }
    }

    return sum == n;        /* balances perfectly? */
}

int main(void) {
    int num;
    printf("Enter a number: ");
    if (scanf("%d", &num) != 1 || num <= 0) {  /* guard bad input */
        printf("Please enter a positive number.\n");
        return 0;
    }

    if (is_perfect(num)) {
        printf("Perfect\n");
    } else {
        printf("Not perfect\n");
    }
    return 0;
}
```

8. **Dry run** (for input `6`)

| Step (i) | n % i | divisor? | sum | output |
|----------|-------|----------|-----|--------|
| 1 | 0 | yes | 1 | - |
| 2 | 0 | yes | 3 | - |
| 3 | 0 | yes | 6 | - |
| 4 | 2 | no | 6 | - |
| 5 | 1 | no | 6 | - |
| compare | - | - | 6 == 6 | Perfect |

9. **Sample input / output**

```text
Enter a number: 6
Perfect
```

```text
Enter a number: 8
Not perfect
```

10. **Watch out!** ⚠️
    - Loop must stop at `n - 1` (use `i < n`). If you include `n` itself, every number would look "perfect-plus".
    - Start `i` at 1, not 0 — dividing by 0 is illegal and would crash.
    - 1 is **not** perfect (its only proper divisor is nothing below it summing to itself); the code naturally returns 0 for it.

11. **Speed (complexity)** — We test every number from 1 to `n-1`, so it's about `n` steps — O(n) time. (A faster trick checks only up to the square root, but the simple loop is fine for interviews.) Space is O(1).

12. **Interview tip** 🎯 — If they want it faster, mention you can loop only up to `sqrt(n)` and add divisors in pairs (`i` and `n/i`) to cut work dramatically.

---

## ✅ Recap

- A **function** is a named, reusable block of code; you call its name to run it. 🧩
- Functions can **return a value** (like `is_palindrome` returning 1 or 0) or be **void** (like `print_fibonacci` that just prints).
- We reused old logic — reverse-and-compare (palindrome), digit-power-sum (Armstrong), add-the-last-two (Fibonacci), sum-of-divisors (perfect) — but now each lives in its own tidy function.
- The same building blocks keep returning: the **modulo `%`** operator, **integer division `/`**, and simple **loops**.
- Remember to compile with `-lm` whenever you use `pow` from `<math.h>`.

Next: [Day 13](../docs/day13.md) 🚀
