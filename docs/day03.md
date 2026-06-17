# Day 3 — Divisibility, primes, GCD and LCM

Welcome to Day 3! 🎉 Today we play with numbers and the idea of "dividing evenly". You'll learn how to tell if a number is **prime**, how to list primes in a range, and how to find the **GCD** and **LCM** of two numbers. These four problems show up in almost every entry-level interview (TCS, Infosys, Wipro), so getting them rock-solid is super useful.

Don't worry if you've never written a single line of code — we'll explain *every* new word the first time we meet it. 🐣

## 🎯 What you'll learn today

- **Divisibility** — when one number divides another with nothing left over.
- The **modulo operator** `%` — the tool that gives us the "leftover" (remainder).
- **Prime numbers** — numbers that can only be divided evenly by 1 and themselves.
- **Loops** (`for` and `while`) — telling the computer to repeat steps.
- **Nested loops** — a loop inside another loop.
- A **flag variable** — a little yes/no marker we keep while checking.
- **GCD** (Greatest Common Divisor) and **LCM** (Least Common Multiple).
- The **Euclidean algorithm** — a clever, fast way to find GCD.

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q9 | Check whether a number is prime | TCS, Infosys, Wipro | *(code is inside this lesson)* |
| Q10 | Print prime numbers in a range | TCS, Infosys, Wipro | *(code is inside this lesson)* |
| Q11 | Find GCD of two numbers | TCS, Infosys, Wipro | *(code is inside this lesson)* |
| Q12 | Find LCM of two numbers | TCS, Infosys, Wipro | *(code is inside this lesson)* |

---

### Q9 — Check whether a number is prime

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
We are given one whole number and we must say whether it is **prime**. A prime number is a number bigger than 1 that can be divided evenly (no remainder) only by **1** and by **itself**. Example: input `7` → output `7 is prime` (nothing between 2 and 6 divides it). Input `9` → output `9 is not prime` (because 3 divides it evenly).

2. **Real-life analogy** 💡
Imagine you have some candies and you want to share them into equal groups with **no candy left over**. If the *only* ways to do that are "1 big group" or "each candy in its own group", then your candy count is prime. If you can also make, say, 3 equal groups, it is *not* prime. 🍬

3. **New ideas you'll meet here**
   - **Whole number / integer** — a number with no decimal point, like 7 or 42. We store it in a box called `int`.
   - **Remainder** — what's left over after dividing. 9 divided by 4 leaves 1.
   - **Modulo operator `%`** — `9 % 4` gives the remainder `1`. If `a % b` is `0`, then `b` divides `a` evenly.
   - **for-loop** — a way to repeat a step many times while counting, like "for i from 2 up to n minus 1, do this".
   - **flag variable** — a true/false marker (we use an `int` that is 1 for "yes" or 0 for "no") that remembers something while we loop.
   - **if-statement** — "if something is true, do this".

4. **The plan (in human words)**
   1. Read the number `n` from the user.
   2. If `n` is less than 2, it is **not** prime (1, 0 and negatives are never prime). Stop.
   3. Start a marker `isPrime` as 1 (meaning "assume prime until proven otherwise").
   4. Try every possible divisor `i` from 2 up to `n - 1`.
   5. If any `i` divides `n` evenly (`n % i == 0`), set `isPrime` to 0 and stop checking.
   6. After the loop, if `isPrime` is still 1, print "prime", otherwise print "not prime".

5. **Diagram**

```mermaid
flowchart TD
    A["Read n"] --> B{"n &lt; 2 ?"}
    B -- yes --> C["Not prime"]
    B -- no --> D["isPrime = 1, i = 2"]
    D --> E{"i &lt; n ?"}
    E -- no --> F{"isPrime is 1 ?"}
    E -- yes --> G{"n mod i is 0 ?"}
    G -- yes --> H["isPrime = 0, stop loop"]
    G -- no --> I["i = i + 1"]
    I --> E
    H --> F
    F -- yes --> J["Print prime"]
    F -- no --> C
```

6. **Build it step by step**

First, read the number and handle the easy case (numbers below 2).

```c
#include <stdio.h>

int main(void) {
    int n;
    printf("Enter a number: ");
    scanf("%d", &n);          // read a whole number into the box n

    if (n < 2) {              // 1, 0 and negatives are never prime
        printf("%d is not prime\n", n);
        return 0;
    }
    return 0;
}
```

For input `1`, this prints:

```text
1 is not prime
```

Now add the loop that hunts for a divisor. We use a **flag** `isPrime`.

```c
    int isPrime = 1;          // 1 means "still looks prime"
    for (int i = 2; i < n; i++) {   // try divisors 2, 3, ... up to n-1
        if (n % i == 0) {     // i divides n evenly -> n has a factor
            isPrime = 0;      // so n is NOT prime
            break;            // no need to keep checking, stop the loop
        }
    }
```

For input `9`: when `i` reaches 3, `9 % 3` is 0, so `isPrime` becomes 0 and we `break`.

Finally, decide what to print based on the flag.

```c
    if (isPrime)
        printf("%d is prime\n", n);
    else
        printf("%d is not prime\n", n);
```

For input `9`, this prints:

```text
9 is not prime
```

7. **Full program**

```c
#include <stdio.h>

/* Check if a single number is prime.
   A prime is a whole number > 1 whose only even divisors are 1 and itself. */
int main(void) {
    int n;
    printf("Enter a number: ");
    scanf("%d", &n);

    /* Numbers below 2 are not prime by definition. */
    if (n < 2) {
        printf("%d is not prime\n", n);
        return 0;
    }

    int isPrime = 1;            /* assume prime until we find a divisor */

    /* Try every possible divisor from 2 up to n-1. */
    for (int i = 2; i < n; i++) {
        if (n % i == 0) {       /* found a factor -> not prime */
            isPrime = 0;
            break;              /* stop early; we already know the answer */
        }
    }

    if (isPrime)
        printf("%d is prime\n", n);
    else
        printf("%d is not prime\n", n);

    return 0;
}
```

8. **Dry run** (tracing `n = 9`)

| Step | i | n % i | isPrime | Note |
|------|---|-------|---------|------|
| 1 | — | — | 1 | n = 9, not < 2, start loop |
| 2 | 2 | 1 | 1 | 9 % 2 = 1, not a factor |
| 3 | 3 | 0 | 0 | 9 % 3 = 0 → set flag 0, break |
| 4 | — | — | 0 | loop ended, print result |
| 5 | — | — | 0 | output: `9 is not prime` |

9. **Sample input / output**

```text
Enter a number: 7
7 is prime
```

10. **Watch out!** ⚠️
    - Forgetting that **1, 0 and negative numbers are NOT prime**. Many beginners print "1 is prime" by mistake.
    - Writing `if (n % i = 0)` with a single `=`. That **assigns** instead of **compares**. Use `==`.
    - Letting the loop run to `i <= n`: then `n % n` is 0 and *every* number looks "not prime". Stop at `i < n`.

11. **Speed (complexity)**
    We try every number from 2 up to `n - 1`, so we do about `n` checks. In plain words: the bigger the number, the more work — this is **O(n)** time and **O(1)** (tiny, fixed) space. Tip: you only really need to check up to the **square root of n**, which makes it much faster — a great thing to mention in an interview!

12. **Interview tip** 🎯
    Say out loud: "I can stop at √n because factors come in pairs, so it becomes O(√n)." That one line impresses interviewers.

---

### Q10 — Print prime numbers in a range

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
Given two numbers — a **start** and an **end** — print *all* the prime numbers between them (including the ends). Example: input `start = 10, end = 20` → output `11 13 17 19`.

2. **Real-life analogy** 💡
It's like walking down a street checking every house from number 10 to number 20, knocking on each door, and writing down only the addresses where a "prime family" lives. 🏠

3. **New ideas you'll meet here**
   - **Range** — a stretch of numbers from a low value to a high value.
   - **Nested loop** — a loop inside another loop. The **outer** loop walks through each number in the range; the **inner** loop checks if *that* number is prime.
   - **Reusing logic** — the prime check from Q9 becomes the inner part here.
   - **break** — a command that jumps out of the current loop immediately.

4. **The plan (in human words)**
   1. Read `start` and `end` from the user.
   2. Walk through every number `num` from `start` to `end` (this is the outer loop).
   3. For each `num`, run the prime test (the inner loop), exactly like Q9.
   4. If `num` turns out prime, print it.
   5. Move to the next number and repeat.

5. **Diagram**

```mermaid
flowchart TD
    A["Read start and end"] --> B["num = start"]
    B --> C{"num &lt;= end ?"}
    C -- no --> Z["Done"]
    C -- yes --> D{"num &lt; 2 ?"}
    D -- yes --> H["num = num + 1"]
    D -- no --> E["isPrime = 1, i = 2"]
    E --> F{"i times i &lt;= num ?"}
    F -- yes --> G{"num mod i is 0 ?"}
    G -- yes --> K["isPrime = 0, stop inner loop"]
    G -- no --> L["i = i + 1"]
    L --> F
    F -- no --> M{"isPrime is 1 ?"}
    K --> M
    M -- yes --> N["Print num"]
    M -- no --> H
    N --> H
    H --> C
```

Here is a small picture of which numbers in the range 10 to 20 survive the prime test:

```text
 number:  10  11  12  13  14  15  16  17  18  19  20
 prime?:   X   P   X   P   X   X   X   P   X   P   X
 printed:      11      13              17      19
```

6. **Build it step by step**

Start with the outer loop that visits each number in the range.

```c
#include <stdio.h>

int main(void) {
    int start, end;
    printf("Enter start and end: ");
    scanf("%d %d", &start, &end);

    for (int num = start; num <= end; num++) {
        /* we will test each num for primeness here */
    }
    return 0;
}
```

For `start = 10, end = 20`, the outer loop simply visits 10, 11, 12, ... 20.

Now put the prime test inside, using the faster `i * i <= num` stop condition.

```c
    for (int num = start; num <= end; num++) {
        if (num < 2) continue;     // skip 0, 1, negatives quickly

        int isPrime = 1;
        for (int i = 2; i * i <= num; i++) {  // check up to sqrt(num)
            if (num % i == 0) { isPrime = 0; break; }
        }

        if (isPrime) printf("%d ", num);  // print primes on one line
    }
```

For `num = 12`: `i = 2`, `12 % 2 == 0`, so flag becomes 0 and we skip it.
For `num = 13`: `i = 2,3` none divide it (and `4*4 > 13` stops the loop), so it stays prime and prints.

Running output so far for the range 10–20:

```text
11 13 17 19
```

7. **Full program**

```c
#include <stdio.h>

/* Print every prime number in the range [start, end]. */
int main(void) {
    int start, end;
    printf("Enter start and end: ");
    scanf("%d %d", &start, &end);

    printf("Primes from %d to %d:\n", start, end);

    /* Outer loop: visit each number in the range. */
    for (int num = start; num <= end; num++) {
        if (num < 2)
            continue;               /* 0, 1 and negatives are never prime */

        int isPrime = 1;            /* assume prime */

        /* Inner loop: test divisors up to the square root of num.
           i * i <= num is the same as i <= sqrt(num) but uses only ints. */
        for (int i = 2; i * i <= num; i++) {
            if (num % i == 0) {     /* found a factor */
                isPrime = 0;
                break;
            }
        }

        if (isPrime)
            printf("%d ", num);     /* print primes separated by a space */
    }

    printf("\n");                   /* tidy newline at the end */
    return 0;
}
```

8. **Dry run** (range `start = 10, end = 13`)

| Step | num | inner check | isPrime | output so far |
|------|-----|-------------|---------|---------------|
| 1 | 10 | 10 % 2 = 0 | 0 | (nothing) |
| 2 | 11 | 2,3 no factor | 1 | `11 ` |
| 3 | 12 | 12 % 2 = 0 | 0 | `11 ` |
| 4 | 13 | 2,3 no factor (4*4>13) | 1 | `11 13 ` |

9. **Sample input / output**

```text
Enter start and end: 10 20
Primes from 10 to 20:
11 13 17 19 
```

10. **Watch out!** ⚠️
    - Re-create the `isPrime` flag **inside** the outer loop. If you set it once outside, it stays "dirty" from the previous number.
    - Don't forget to `continue` (skip) numbers below 2, or `num = 0` may behave oddly.
    - If `start > end`, nothing prints — that's fine, but make sure you read them in the right order.

11. **Speed (complexity)**
    For each of the numbers in the range (about `end - start + 1` of them) we do up to √num work. In plain words: it's "range size times a small amount each", roughly **O(range × √end)** time and **O(1)** space.

12. **Interview tip** 🎯
    If asked for *all* primes up to a big N, mention the **Sieve of Eratosthenes** — it's faster than testing each number one by one.

---

### Q11 — Find GCD of two numbers

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
Find the **GCD** (Greatest Common Divisor) of two numbers — the **biggest** number that divides *both* of them evenly. Example: input `12` and `18` → output `6` (because 6 divides both 12 and 18, and nothing bigger does).

2. **Real-life analogy** 💡
You have 12 red marbles and 18 blue marbles. You want to make identical gift bags using all marbles, with the **largest possible** number of bags. The biggest number of equal bags you can make is the GCD — here, 6 bags. 🎁

3. **New ideas you'll meet here**
   - **Divisor / factor** — a number that divides another with no remainder. 3 is a divisor of 12.
   - **Common divisor** — a number that divides *both* values.
   - **while-loop** — repeat steps *as long as* a condition stays true (we don't always know the count in advance).
   - **Euclidean algorithm** — a clever rule: keep replacing the bigger number with "bigger mod smaller" until one becomes 0; the other is the GCD.
   - **Temporary variable (swap helper)** — a spare box to hold a value while we shuffle two values around.

4. **The plan (in human words)** — Euclidean algorithm
   1. Read two numbers `a` and `b`.
   2. While `b` is not 0, do this:
      - Remember `b` in a temporary box `t`.
      - Set `b` to `a % b` (the remainder of `a` divided by `b`).
      - Set `a` to the old `b` (which we saved in `t`).
   3. When `b` becomes 0, the answer (GCD) is whatever is left in `a`.

5. **Diagram**

```mermaid
flowchart TD
    A["Read a and b"] --> B{"b is not 0 ?"}
    B -- no --> F["GCD is a"]
    B -- yes --> C["t = b"]
    C --> D["b = a mod b"]
    D --> E["a = t"]
    E --> B
    F --> G["Print a"]
```

Here is the algorithm shown as a small table of how `a` and `b` change for 12 and 18:

```text
 step:    a    b      a mod b
   0:    12   18         12
   1:    18   12          6
   2:    12    6          0
   3:     6    0   <- b is 0, GCD = a = 6
```

6. **Build it step by step**

Read the two numbers first.

```c
#include <stdio.h>

int main(void) {
    int a, b;
    printf("Enter two numbers: ");
    scanf("%d %d", &a, &b);
    return 0;
}
```

For input `12 18`, the boxes hold `a = 12`, `b = 18`.

Now add the Euclidean loop with a temporary helper `t`.

```c
    while (b != 0) {     // keep going until b is 0
        int t = b;       // save b
        b = a % b;       // b becomes the remainder
        a = t;           // a becomes the old b
    }
    // now a holds the GCD
```

Trace for `12, 18`: pairs (12,18) → (18,12) → (12,6) → (6,0). When `b = 0`, `a = 6`.

Finally, print the result.

```c
    printf("GCD = %d\n", a);
```

Output:

```text
GCD = 6
```

7. **Full program**

```c
#include <stdio.h>
#include <stdlib.h>   /* for abs(), in case of negative input */

/* Find the Greatest Common Divisor using the Euclidean algorithm. */
int main(void) {
    int a, b;
    printf("Enter two numbers: ");
    scanf("%d %d", &a, &b);

    /* Work with positive values so the math behaves nicely. */
    a = abs(a);
    b = abs(b);

    /* Euclidean algorithm: replace (a, b) with (b, a % b) until b is 0. */
    while (b != 0) {
        int t = b;        /* save the current b */
        b = a % b;        /* remainder of a divided by b */
        a = t;            /* old b moves into a */
    }

    /* When b reaches 0, a holds the GCD. */
    printf("GCD = %d\n", a);
    return 0;
}
```

8. **Dry run** (tracing `a = 12, b = 18`)

| Step | a | b | t = b | new b = a % b | new a = t |
|------|---|---|-------|---------------|-----------|
| 1 | 12 | 18 | 18 | 12 % 18 = 12 | 18 |
| 2 | 18 | 12 | 12 | 18 % 12 = 6 | 12 |
| 3 | 12 | 6 | 6 | 12 % 6 = 0 | 6 |
| 4 | 6 | 0 | — | loop ends | — |
| 5 | 6 | 0 | — | print GCD = 6 | — |

9. **Sample input / output**

```text
Enter two numbers: 12 18
GCD = 6
```

10. **Watch out!** ⚠️
    - The condition is `while (b != 0)`, **not** `while (b > 0)` — though for positive numbers both work, `!= 0` is the safe habit.
    - Don't forget the **temporary** `t`. If you write `b = a % b;` first and then `a = b;`, you've already lost the old `b`.
    - GCD of a number and 0 is the number itself (e.g. GCD(7, 0) = 7) — the loop handles this automatically.

11. **Speed (complexity)**
    The Euclidean algorithm shrinks the numbers really fast, so it finishes in about **O(log(min(a, b)))** steps — in plain words, *very* few steps even for huge numbers. Space is **O(1)**.

12. **Interview tip** 🎯
    Always prefer the Euclidean algorithm over checking every number from 1 upward — it's the expected, efficient answer.

---

### Q12 — Find LCM of two numbers

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
Find the **LCM** (Least Common Multiple) of two numbers — the **smallest** number that *both* numbers divide into evenly. Example: input `4` and `6` → output `12` (12 is the smallest number that both 4 and 6 fit into evenly).

2. **Real-life analogy** 💡
Two bells ring on different timers: one every 4 minutes, the other every 6 minutes. The LCM (12) tells you after how many minutes they ring **together** again. 🔔

3. **New ideas you'll meet here**
   - **Multiple** — the result of multiplying a number by 1, 2, 3, ... (multiples of 4 are 4, 8, 12, ...).
   - **The GCD–LCM relationship** — a neat formula: `LCM(a, b) = (a * b) / GCD(a, b)`. We reuse Q11's GCD!
   - **long long** — a bigger number box, used so that `a * b` doesn't overflow (run out of room) for larger inputs.
   - **Order of operations** — divide by the GCD *first* (or multiply then divide) carefully to keep numbers small and avoid overflow.

4. **The plan (in human words)**
   1. Read two numbers `a` and `b`.
   2. Find their GCD using the Euclidean algorithm (same as Q11).
   3. Compute `LCM = (a / GCD) * b`. (Dividing first keeps the number smaller and safer.)
   4. Print the LCM.

5. **Diagram**

```mermaid
flowchart TD
    A["Read a and b"] --> B["Find g = GCD of a and b"]
    B --> C["lcm = a divided by g, then times b"]
    C --> D["Print lcm"]
```

A quick picture of multiples shows why LCM(4, 6) is 12:

```text
 multiples of 4:  4   8  [12]  16  20  24 ...
 multiples of 6:  6     [12]      18    24 ...
 first shared one:        12   <- this is the LCM
```

6. **Build it step by step**

First read the numbers and find the GCD (reusing our Q11 loop).

```c
#include <stdio.h>

int main(void) {
    int a, b;
    printf("Enter two numbers: ");
    scanf("%d %d", &a, &b);

    int x = a, y = b;          // copies, so we keep a and b for later
    while (y != 0) {           // Euclidean GCD on the copies
        int t = y;
        y = x % y;
        x = t;
    }
    int g = x;                 // g now holds GCD(a, b)
    return 0;
}
```

For input `4 6`, the GCD loop gives `g = 2`.

Now use the formula with a big-enough box to avoid overflow.

```c
    long long lcm = (long long)(a / g) * b;  // divide first, then multiply
    printf("LCM = %lld\n", lcm);
```

For `4 6`: `a / g = 4 / 2 = 2`, then `2 * 6 = 12`.

Output:

```text
LCM = 12
```

7. **Full program**

```c
#include <stdio.h>
#include <stdlib.h>   /* for abs() */

/* Find the Least Common Multiple of two numbers.
   We use LCM(a, b) = (a / GCD) * b, reusing the Euclidean GCD. */
int main(void) {
    int a, b;
    printf("Enter two numbers: ");
    scanf("%d %d", &a, &b);

    int pa = abs(a);          /* work with positive copies */
    int pb = abs(b);

    /* Find GCD of pa and pb using temporary copies x and y. */
    int x = pa, y = pb;
    while (y != 0) {
        int t = y;
        y = x % y;
        x = t;
    }
    int g = x;                /* g = GCD */

    /* Guard against divide-by-zero: LCM with 0 is defined as 0. */
    long long lcm = 0;
    if (g != 0)
        lcm = (long long)(pa / g) * pb;   /* divide first to avoid overflow */

    printf("LCM = %lld\n", lcm);
    return 0;
}
```

8. **Dry run** (tracing `a = 4, b = 6`)

| Step | x | y | action | result |
|------|---|---|--------|--------|
| 1 | 4 | 6 | t=6, y=4%6=4, x=6 | (6,4) |
| 2 | 6 | 4 | t=4, y=6%4=2, x=4 | (4,2) |
| 3 | 4 | 2 | t=2, y=4%2=0, x=2 | (2,0) |
| 4 | 2 | 0 | loop ends, g = 2 | g=2 |
| 5 | — | — | lcm = (4/2)*6 = 12 | print LCM = 12 |

9. **Sample input / output**

```text
Enter two numbers: 4 6
LCM = 12
```

10. **Watch out!** ⚠️
    - Don't compute `a * b` first into a plain `int` for big inputs — it can **overflow** (silently give a wrong negative or huge number). Divide by the GCD first, and use `long long`.
    - If either number is 0, the LCM is conventionally 0 — guard against dividing by a GCD of 0.
    - Remember to print a `long long` with `%lld`, not `%d`.

11. **Speed (complexity)**
    Almost all the work is the GCD step, so it's **O(log(min(a, b)))** time — very fast — plus a single multiply/divide. Space is **O(1)**.

12. **Interview tip** 🎯
    State the golden formula `LCM × GCD = a × b`. Computing LCM *via* GCD is far cleaner than looping through multiples.

---

## ✅ Recap

- The **modulo `%`** operator gives the remainder — your main tool for "does this divide evenly?".
- A number is **prime** if it's > 1 and has no divisor between 2 and √n; check up to √n for speed.
- To print primes in a **range**, loop over the range (outer loop) and prime-test each number (inner loop) — that's a **nested loop**.
- **GCD** = biggest number dividing both; the **Euclidean algorithm** (`a, b → b, a % b`) finds it in very few steps.
- **LCM** reuses GCD: `LCM = (a / GCD) * b`; divide first and use `long long` to stay safe from overflow.

Great work today — you now own four of the most-asked number problems! 💪

Next: [Day 4](../docs/day04.md)
