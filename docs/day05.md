# Day 5 — Special numbers and factors

Welcome to Day 5! 🎉 Today we play detective with numbers. We will learn how to check if a number is "special" in different ways, and how to break a number apart into the smaller numbers that build it (its *factors*). These four problems show up again and again in TCS, Infosys, and Wipro coding rounds, so getting them rock-solid pays off big.

## 🎯 What you'll learn today
- **Loops** — repeating a piece of work many times without copying it.
- **The remainder / modulo operator (`%`)** — finding what is left over after dividing.
- **Factors / divisors** — numbers that divide another number evenly with nothing left over.
- **Perfect numbers** — numbers that equal the sum of their own factors.
- **Strong numbers** — numbers that equal the sum of the *factorials* of their digits.
- **Factorial** — multiplying a number by every smaller counting number down to 1.
- **Digit extraction** — pulling out the ones digit, tens digit, etc. of a number.
- **Prime numbers and prime factors** — building-block numbers that only divide by 1 and themselves.

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q17 | Check perfect number | TCS, Infosys, Wipro | _(code is inside this lesson)_ |
| Q18 | Check strong number | TCS, Infosys, Wipro | _(code is inside this lesson)_ |
| Q19 | Print factors of a number | TCS, Infosys, Wipro | _(code is inside this lesson)_ |
| Q20 | Find largest prime factor | TCS, Infosys, Wipro | _(code is inside this lesson)_ |

---

### Q17 — Check perfect number
> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
A *perfect number* is a number whose factors (not counting the number itself) add up to exactly that same number. We must read a number and say whether it is perfect or not. Example: `6` has factors `1, 2, 3`, and `1 + 2 + 3 = 6`, so input `6` -> output `6 is a perfect number`.

2. **Real-life analogy** 💡
Imagine a piggy bank that holds ₹6. Its "smaller pieces" are coins of ₹1, ₹2, and ₹3 that fit into it evenly. If those coins add back up to exactly ₹6, the piggy bank is "perfectly balanced." That balance is what makes the number perfect.

3. **New ideas you'll meet here**
- **Variable** — a labelled box that stores one value, like `sum` or `num`. You can change what's inside it.
- **for-loop** — a way to repeat a block of code a set number of times, counting as it goes (like `1, 2, 3, ...`).
- **Modulo operator `%`** — gives the *remainder* after division. `7 % 3` is `1` because 7 divided by 3 leaves 1 left over. If `num % i` is `0`, then `i` divides `num` evenly (so `i` is a factor).
- **Accumulator** — a variable that keeps adding things up, like a running total on a calculator.
- **if statement** — a question the computer asks; it runs some code only when the answer is "yes" (true).

4. **The plan (in human words)**
   1. Read the number `num` from the user.
   2. Make a box `sum` and start it at `0` (no factors added yet).
   3. Walk `i` from `1` up to `num - 1` (every number smaller than `num`).
   4. For each `i`, check `num % i == 0`. If the remainder is `0`, then `i` is a factor, so add it into `sum`.
   5. After the loop, compare `sum` with `num`.
   6. If `sum` equals `num`, it is a perfect number; otherwise it is not.

5. **Diagram**

```mermaid
flowchart TD
    A["Start: read num"] --> B["sum = 0, i = 1"]
    B --> C{"i &lt; num ?"}
    C -- no --> F{"sum == num ?"}
    C -- yes --> D{"num mod i == 0 ?"}
    D -- yes --> E["sum = sum + i"]
    D -- no --> G["i = i + 1"]
    E --> G
    G --> C
    F -- yes --> H["Print perfect number"]
    F -- no --> I["Print not perfect"]
```

Here is how the factors stack up for `num = 6` (we only add the divisors that fit evenly):

```text
i:        1    2    3    4    5
6 % i:    0    0    0    2    1     <- 0 means "fits evenly" (a factor)
add?     yes  yes  yes   no   no
sum:      1    3    6    6    6     <- running total
```

6. **Build it step by step**

Step 1 — read the number and set up our boxes:

```c
#include <stdio.h>

int main(void) {
    int num;                 /* the number we want to test */
    printf("Enter a number: ");
    scanf("%d", &num);       /* &num means "store the typed value into num" */

    int sum = 0;             /* running total of factors, starts empty */
    return 0;
}
```

State for example `num = 6`:

```text
num = 6
sum = 0   (nothing added yet)
```

Step 2 — loop through every smaller number and add the factors:

```c
    /* check every number from 1 up to (but not including) num */
    for (int i = 1; i < num; i++) {
        if (num % i == 0) {  /* remainder 0 => i divides num evenly */
            sum = sum + i;   /* so i is a factor; add it to the total */
        }
    }
```

State after the loop finishes for `num = 6`:

```text
factors found: 1, 2, 3
sum = 6
```

Step 3 — decide and print the answer:

```c
    if (sum == num) {
        printf("%d is a perfect number\n", num);
    } else {
        printf("%d is not a perfect number\n", num);
    }
```

Output for `num = 6`:

```text
6 is a perfect number
```

7. **Full program**

```c
#include <stdio.h>

int main(void) {
    int num;                 /* the number we want to test */

    printf("Enter a number: ");
    scanf("%d", &num);       /* read the number from the user */

    int sum = 0;             /* running total of all proper factors */

    /* A proper factor is any number smaller than num that divides it evenly.
       So we test every i from 1 up to num - 1. */
    for (int i = 1; i < num; i++) {
        if (num % i == 0) {  /* no remainder means i is a factor */
            sum = sum + i;   /* add this factor into our total */
        }
    }

    /* A perfect number equals the sum of its proper factors. */
    if (sum == num) {
        printf("%d is a perfect number\n", num);
    } else {
        printf("%d is not a perfect number\n", num);
    }

    return 0;
}
```

8. **Dry run** (example `num = 6`)

| Step | i | num % i | factor? | sum |
|------|---|---------|---------|-----|
| start | - | - | - | 0 |
| 1 | 1 | 0 | yes | 1 |
| 2 | 2 | 0 | yes | 3 |
| 3 | 3 | 0 | yes | 6 |
| 4 | 4 | 2 | no | 6 |
| 5 | 5 | 1 | no | 6 |
| end | - | - | - | sum(6) == num(6) -> perfect |

9. **Sample input / output**

```text
Enter a number: 28
28 is a perfect number
```

10. **Watch out!** ⚠️
- Loop must stop *before* `num` (use `i < num`). If you include `num` itself, the sum will always be too big.
- Start `sum` at `0`, not at some leftover value.
- `%` only works with integers (`int`), not with decimals (`float`).
- The smallest perfect number is `6`. Numbers like `1` are not perfect, so don't expect every number to qualify.

11. **Speed (complexity)**
We look at every number from `1` to `num` once, so the time is **O(num)** — it grows in step with the size of the number. We use only a few boxes (`num`, `sum`, `i`), so space is **O(1)** — tiny and constant. 🚀

12. **Interview tip** 🎯
Memorise that `6, 28, 496, 8128` are perfect numbers — if asked for an example you can answer instantly.

---

### Q18 — Check strong number
> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
A *strong number* is a number where, if you take each digit, find its *factorial*, and add all those factorials together, you get back the original number. Example: `145` -> `1! + 4! + 5! = 1 + 24 + 120 = 145`, so input `145` -> output `145 is a strong number`.

2. **Real-life analogy** 💡
Think of a number as a small team of digit-players. Each player does push-ups equal to their own *factorial*. If the *total* push-ups done by the whole team equals the team's jersey number, the team is "strong." 💪

3. **New ideas you'll meet here**
- **Factorial (`n!`)** — multiply a number by every smaller counting number down to 1. So `4! = 4 × 3 × 2 × 1 = 24`. Special rule: `0! = 1`.
- **Helper function** — a small named recipe (like `factorial`) we can call whenever we need it, instead of rewriting the steps.
- **Digit extraction with `% 10`** — `number % 10` gives the *last* digit (the ones place), because dividing by 10 leaves the ones digit as the remainder.
- **Dropping a digit with `/ 10`** — integer division by 10 chops off the last digit (`145 / 10 = 14`).
- **while-loop** — repeat a block of code *as long as* a condition stays true (here: while there are still digits left).
- **long long** — a bigger number box, because factorials grow huge very fast and an ordinary `int` can overflow (run out of room).

4. **The plan (in human words)**
   1. Read the number `num` and keep a safe copy `original` (we will chop the working copy apart).
   2. Make a box `sum = 0`.
   3. While the working number is greater than `0`:
      a. Take its last digit with `% 10`.
      b. Compute that digit's factorial and add it to `sum`.
      c. Remove the last digit with `/ 10`.
   4. After the loop, compare `sum` with `original`.
   5. Equal -> strong number; otherwise -> not strong.

5. **Diagram**

```mermaid
flowchart TD
    A["Start: read num, original = num"] --> B["sum = 0"]
    B --> C{"num &gt; 0 ?"}
    C -- no --> H{"sum == original ?"}
    C -- yes --> D["digit = num mod 10"]
    D --> E["sum = sum + factorial of digit"]
    E --> F["num = num divide by 10"]
    F --> C
    H -- yes --> I["Print strong number"]
    H -- no --> J["Print not strong"]
```

How we peel the digits off `145` one at a time:

```text
working number:   145    14     1     0   <- stops when it reaches 0
digit (mod 10):     5      4     1
factorial:        120     24     1
sum so far:       120    144   145
```

6. **Build it step by step**

Step 1 — a small helper recipe to compute a factorial:

```c
#include <stdio.h>

/* Returns d! (d factorial). We use long long because factorials get big. */
long long factorial(int d) {
    long long result = 1;          /* 0! and 1! are both 1, so start at 1 */
    for (int k = 2; k <= d; k++) {
        result = result * k;       /* multiply by 2, then 3, ... up to d */
    }
    return result;
}
```

Quick check of the helper:

```text
factorial(5) = 1 * 2 * 3 * 4 * 5 = 120
factorial(0) = 1   (loop never runs, result stays 1)
```

Step 2 — read the number and keep a copy:

```c
int main(void) {
    int num;
    printf("Enter a number: ");
    scanf("%d", &num);

    int original = num;        /* save the real number; we destroy 'num' below */
    long long sum = 0;         /* sum of digit factorials */
```

State for `num = 145`:

```text
num = 145, original = 145, sum = 0
```

Step 3 — peel digits, add their factorials, then decide:

```c
    while (num > 0) {
        int digit = num % 10;          /* last digit */
        sum = sum + factorial(digit);  /* add its factorial */
        num = num / 10;                /* chop off that last digit */
    }

    if (sum == original) {
        printf("%d is a strong number\n", original);
    } else {
        printf("%d is not a strong number\n", original);
    }
    return 0;
}
```

Output for `original = 145`:

```text
145 is a strong number
```

7. **Full program**

```c
#include <stdio.h>

/* Helper: returns d! (the factorial of one digit).
   long long is used because even 9! = 362880 and sums can grow large. */
long long factorial(int d) {
    long long result = 1;          /* 0! = 1 and 1! = 1, so we start at 1 */
    for (int k = 2; k <= d; k++) {
        result = result * k;       /* multiply by each value up to d */
    }
    return result;
}

int main(void) {
    int num;

    printf("Enter a number: ");
    scanf("%d", &num);

    int original = num;            /* keep the original; 'num' gets chopped up */
    long long sum = 0;             /* running sum of each digit's factorial */

    /* Peel off digits from the right, one at a time. */
    while (num > 0) {
        int digit = num % 10;          /* % 10 gives the last (ones) digit */
        sum = sum + factorial(digit);  /* add that digit's factorial */
        num = num / 10;                /* / 10 removes the last digit */
    }

    /* Strong number: sum of digit factorials equals the original number. */
    if (sum == original) {
        printf("%d is a strong number\n", original);
    } else {
        printf("%d is not a strong number\n", original);
    }

    return 0;
}
```

8. **Dry run** (example `num = 145`)

| Step | num | digit | factorial(digit) | sum |
|------|-----|-------|------------------|-----|
| start | 145 | - | - | 0 |
| 1 | 145 | 5 | 120 | 120 |
| 2 | 14 | 4 | 24 | 144 |
| 3 | 1 | 1 | 1 | 145 |
| end | 0 | - | - | sum(145) == original(145) -> strong |

9. **Sample input / output**

```text
Enter a number: 123
123 is not a strong number
```

10. **Watch out!** ⚠️
- You **must** save `original` before the `while` loop, because the loop destroys `num` by dividing it down to `0`.
- Use `% 10` to get the last digit and `/ 10` to remove it — mixing these up is a classic bug.
- Remember `0! = 1` and `1! = 1`; starting the factorial `result` at `1` handles both for free.
- Factorials explode fast, so prefer `long long` for the sum to avoid overflow.

11. **Speed (complexity)**
We process one digit at a time, and a number with `d` digits has about `log10` of `num` digits. Each digit needs a tiny factorial loop. In plain words: very fast, roughly **O(d)** where `d` is the number of digits. Space is **O(1)** — just a few boxes. ⚡

12. **Interview tip** 🎯
The famous strong numbers are `1, 2, 145, 40585` — quote `145` as your go-to example.

---

### Q19 — Print factors of a number
> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
A *factor* (also called a *divisor*) is a number that divides another number with no remainder. We must read a number and print **all** of its factors, including `1` and the number itself. Example: input `12` -> output `1 2 3 4 6 12`.

2. **Real-life analogy** 💡
Imagine 12 chocolates. The factors are all the equal group-sizes you can split them into with none left over: 1 group of 12, 2 groups of 6, 3 groups of 4, and so on. Those group counts are exactly the factors. 🍫

3. **New ideas you'll meet here**
- **Divisor / factor** — a number that divides evenly (remainder `0`).
- **for-loop with a range** — counting `i` from `1` up to `num` to test each candidate.
- **Condition inside a loop** — using `if` each time around to decide whether to print.
- **printf with a space** — printing values on one line separated by spaces so the output looks tidy.

4. **The plan (in human words)**
   1. Read the number `num`.
   2. Walk `i` from `1` all the way up to and including `num`.
   3. For each `i`, check `num % i == 0`.
   4. If the remainder is `0`, `i` is a factor — print it.
   5. After the loop, print a newline so the prompt ends neatly.

5. **Diagram**

```mermaid
flowchart TD
    A["Start: read num"] --> B["i = 1"]
    B --> C{"i &lt;= num ?"}
    C -- no --> F["Print newline, done"]
    C -- yes --> D{"num mod i == 0 ?"}
    D -- yes --> E["Print i"]
    D -- no --> G["i = i + 1"]
    E --> G
    G --> C
```

Which `i` values get printed for `num = 12`:

```text
i:        1   2   3   4   5   6   7   8   9  10  11  12
12 % i:   0   0   0   0   2   0   5   4   3   2   1   0
print?    Y   Y   Y   Y   .   Y   .   .   .   .   .   Y
```

6. **Build it step by step**

Step 1 — read the number:

```c
#include <stdio.h>

int main(void) {
    int num;
    printf("Enter a number: ");
    scanf("%d", &num);
    return 0;
}
```

State for `num = 12`:

```text
num = 12
```

Step 2 — loop and print every factor:

```c
    printf("Factors of %d: ", num);
    for (int i = 1; i <= num; i++) {   /* note: <= so num itself is tested */
        if (num % i == 0) {            /* remainder 0 => i is a factor */
            printf("%d ", i);          /* print it followed by a space */
        }
    }
    printf("\n");                      /* finish the line neatly */
```

Output so far for `num = 12`:

```text
Factors of 12: 1 2 3 4 6 12 
```

7. **Full program**

```c
#include <stdio.h>

int main(void) {
    int num;

    printf("Enter a number: ");
    scanf("%d", &num);

    printf("Factors of %d: ", num);

    /* Test every number from 1 up to and including num.
       We use <= because a number is always a factor of itself. */
    for (int i = 1; i <= num; i++) {
        if (num % i == 0) {     /* no remainder means i divides num evenly */
            printf("%d ", i);   /* print the factor, then a space */
        }
    }

    printf("\n");               /* end the line so output looks clean */
    return 0;
}
```

8. **Dry run** (example `num = 12`)

| Step | i | num % i | factor? | output so far |
|------|---|---------|---------|---------------|
| 1 | 1 | 0 | yes | 1 |
| 2 | 2 | 0 | yes | 1 2 |
| 3 | 3 | 0 | yes | 1 2 3 |
| 4 | 4 | 0 | yes | 1 2 3 4 |
| 5 | 5 | 2 | no | 1 2 3 4 |
| 6 | 6 | 0 | yes | 1 2 3 4 6 |
| 7-11 | 7..11 | not 0 | no | 1 2 3 4 6 |
| 12 | 12 | 0 | yes | 1 2 3 4 6 12 |

9. **Sample input / output**

```text
Enter a number: 12
Factors of 12: 1 2 3 4 6 12 
```

10. **Watch out!** ⚠️
- Use `i <= num` (not `i < num`) or you will miss the number itself as a factor.
- Don't start the loop at `0` — dividing by `0` (`num % 0`) crashes the program.
- Put a space *after* each printed factor so numbers don't smash together (`1234` instead of `1 2 3 4`).
- Negative inputs and `0` behave oddly; for placement problems assume the number is a positive integer.

11. **Speed (complexity)**
We test every value from `1` to `num`, so the time is **O(num)** — fast for small numbers. (A pro trick is to loop only up to the square root, but the simple version is what interviewers usually expect first.) Space is **O(1)**. 🚀

12. **Interview tip** 🎯
If asked to make it faster, mention you can loop only to `sqrt(num)` and print both `i` and `num / i` for each divisor.

---

### Q20 — Find largest prime factor
> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
A *prime factor* is a factor that is also a *prime number* (a number bigger than 1 whose only divisors are 1 and itself, like 2, 3, 5, 7). We must find the **biggest** prime factor of a number. Example: `60 = 2 × 2 × 3 × 5`, so its prime factors are `2, 3, 5`, and input `60` -> output `5`.

2. **Real-life analogy** 💡
Think of a number as a Lego tower built only from special "prime" bricks. We keep pulling out the smallest prime brick we can, over and over, until only one brick is left standing. That last, biggest brick is the answer. 🧱

3. **New ideas you'll meet here**
- **Prime number** — a number greater than 1 that has exactly two divisors: 1 and itself.
- **Prime factorization** — breaking a number into a product of prime numbers only.
- **Repeated division** — dividing the number by a prime as many times as it fits, before moving to the next prime.
- **while-loop with two layers** — an outer loop walking the divisor `i` upward, and an inner loop dividing out every copy of that `i`.
- **long long** — a bigger integer box, since inputs for "largest prime factor" can be large.
- **Tracking the best so far** — keeping a variable `largest` that remembers the biggest prime we have removed.

4. **The plan (in human words)**
   1. Read the number `n` and make a box `largest = 1`.
   2. Start with the smallest possible prime, `i = 2`.
   3. While `i * i <= n` (i is small enough to still matter):
      a. While `n` is divisible by `i`: record `largest = i`, then divide `n` by `i`.
      b. Move `i` up by 1.
   4. After the loop, if `n` is still greater than `1`, then what remains is itself a prime — it is the largest, so set `largest = n`.
   5. Print `largest`.

5. **Diagram**

```mermaid
flowchart TD
    A["Start: read n, largest = 1, i = 2"] --> B{"i times i &lt;= n ?"}
    B -- no --> F{"n &gt; 1 ?"}
    B -- yes --> C{"n mod i == 0 ?"}
    C -- yes --> D["largest = i, n = n divide by i"]
    C -- no --> E["i = i + 1"]
    D --> C
    E --> B
    F -- yes --> G["largest = n"]
    F -- no --> H["Print largest"]
    G --> H
```

How `n = 60` shrinks as we divide out primes:

```text
i:        2     2     3     5
n:       60 -> 30 -> 15 -> 5  -> 1   (each arrow = divide by i)
largest:  2     2     3     5
                                   answer = 5
```

6. **Build it step by step**

Step 1 — read the number and set the starting values:

```c
#include <stdio.h>

int main(void) {
    long long n;                /* the number; long long allows big inputs */
    printf("Enter a number: ");
    scanf("%lld", &n);          /* %lld is the format for long long */

    long long largest = 1;      /* best prime factor found so far */
    return 0;
}
```

State for `n = 60`:

```text
n = 60, largest = 1
```

Step 2 — divide out all the small prime factors:

```c
    /* Try each candidate divisor i, but only up to sqrt(n) (i*i <= n). */
    for (long long i = 2; i * i <= n; i++) {
        while (n % i == 0) {    /* peel out every copy of this prime */
            largest = i;        /* remember it as the biggest so far */
            n = n / i;          /* shrink n by dividing it out */
        }
    }
```

State after the loop for the starting value `60`:

```text
i went 2,3,4,5,...; we divided out 2, 2, 3, 5
n is now 1, largest = 5
```

Step 3 — handle a leftover prime and print:

```c
    /* If n didn't shrink to 1, what's left is a prime bigger than any i. */
    if (n > 1) {
        largest = n;
    }
    printf("Largest prime factor: %lld\n", largest);
```

Output for the starting value `60`:

```text
Largest prime factor: 5
```

7. **Full program**

```c
#include <stdio.h>

int main(void) {
    long long n;                /* use long long so big numbers fit */

    printf("Enter a number: ");
    scanf("%lld", &n);          /* %lld reads a long long */

    long long largest = 1;      /* biggest prime factor seen so far */

    /* Walk i upward. We only need to go while i*i <= n, because if no
       divisor is found below sqrt(n), whatever remains in n is prime. */
    for (long long i = 2; i * i <= n; i++) {
        /* Divide out EVERY copy of the prime i before moving on. */
        while (n % i == 0) {
            largest = i;        /* i is a prime factor; remember it */
            n = n / i;          /* remove this factor from n */
        }
    }

    /* If anything bigger than 1 is left, it is itself a prime factor
       and it is larger than every i we tried, so it wins. */
    if (n > 1) {
        largest = n;
    }

    printf("Largest prime factor: %lld\n", largest);
    return 0;
}
```

8. **Dry run** (example `n = 60`)

| Step | i | n (before) | n % i == 0? | action | n (after) | largest |
|------|---|------------|-------------|--------|-----------|---------|
| 1 | 2 | 60 | yes | divide | 30 | 2 |
| 2 | 2 | 30 | yes | divide | 15 | 2 |
| 3 | 2 | 15 | no | i++ | 15 | 2 |
| 4 | 3 | 15 | yes | divide | 5 | 3 |
| 5 | 3 | 5 | no | i++ | 5 | 3 |
| 6 | 4 | 5 | 4*4>5 stop | exit loop | 5 | 3 |
| 7 | - | 5 | n>1 | largest = n | 5 | 5 |
| end | - | - | - | print | - | 5 |

9. **Sample input / output**

```text
Enter a number: 13195
Largest prime factor: 29
```

10. **Watch out!** ⚠️
- The final `if (n > 1)` is essential — without it, a prime input (like `13`) or a leftover large prime would never be recorded.
- Use `long long` and `%lld`. Mixing `%d` with a `long long` is undefined behaviour and gives wrong answers.
- Divide out *all* copies of a prime (the inner `while`) before increasing `i`, or composite factors sneak in.
- The loop condition `i * i <= n` keeps it fast; using `i <= n` still works but is much slower for big numbers.

11. **Speed (complexity)**
Because we stop the outer loop at the square root of `n`, the time is about **O(sqrt(n))** — far faster than checking every number up to `n`. In plain words: even big numbers finish quickly. Space is **O(1)** — just a handful of boxes. ⚡

12. **Interview tip** 🎯
Stress two things: the `i * i <= n` cutoff (the speed trick) and the leftover-prime `if (n > 1)` (the correctness trick). Mentioning both shows you really understand it.

---

## ✅ Recap
- **Perfect number** (Q17): sum of proper factors (below the number) equals the number itself — built with one loop and `%`.
- **Strong number** (Q18): sum of the factorials of its digits equals the number — built by peeling digits with `% 10` and `/ 10`, plus a `factorial` helper.
- **Factors** (Q19): loop `i` from `1` to `num` and print every `i` where `num % i == 0`.
- **Largest prime factor** (Q20): repeatedly divide out the smallest primes up to `sqrt(n)`, and whatever is left (if greater than 1) is the biggest prime.
- The star tools of the day were the **modulo operator `%`**, **loops** (for and while), and **digit math** (`% 10`, `/ 10`). Master these and a huge slice of placement problems become easy. 💪

Next: [Day 6](../docs/day06.md)
