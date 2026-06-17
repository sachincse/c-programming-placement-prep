# Day 7 — Recursion — a function that calls itself

Welcome to Day 7! 🎉 Today we learn one of the most magical ideas in programming: **recursion** — a function that *calls itself* to solve a smaller piece of the same problem, again and again, until the problem is tiny enough to answer instantly. Interviewers at TCS, Infosys, Wipro and the big product companies *love* recursion because it shows whether you really understand how a program "remembers" where it was. Don't worry — we'll go slowly and use lots of everyday pictures. 🧸

## 🎯 What you'll learn today

- **What a function is** — a named block of code you can run by calling its name.
- **What recursion means** — a function that calls *itself*.
- **Base case** — the simple "stop here" answer so the function doesn't loop forever.
- **Recursive case** — the step that calls itself with a *smaller* input.
- **The call stack** — how the computer remembers all the half-finished calls.
- Applying all of this to: **factorial**, **Fibonacci**, **sum of digits**, and **reversing a number**.

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q25 | Recursive factorial | TCS, Infosys, Wipro | (full code below) |
| Q26 | Recursive Fibonacci | TCS, Infosys, Wipro | (full code below) |
| Q27 | Recursive sum of digits | TCS, Infosys, Wipro | (full code below) |
| Q28 | Recursive reverse number | TCS, Infosys, Wipro | (full code below) |

---

### Q25 — Recursive factorial

> Companies: TCS, Infosys, Wipro

**1. What is it asking?**
Find the **factorial** of a number `n`. Factorial means: multiply every whole number from `1` up to `n`. We write it as `n!`.
Example: `5! = 5 × 4 × 3 × 2 × 1 = 120`. So input `5` → output `120`.

**2. Real-life analogy** 💡
Imagine a stack of plates. To wash the whole stack, you wash the top plate, then hand the *rest of the stack* to "yourself" to wash. You keep handing the smaller stack down until there are zero plates left — then there's nothing to do, and you start handing clean answers back up.

**3. New ideas you'll meet here**
- **Function** — a named recipe of code; you "call" it by writing its name with input in brackets.
- **Return value** — the answer a function hands back to whoever called it.
- **Recursion** — a function calling itself with a smaller input.
- **Base case** — the smallest input that has a direct answer, so we stop calling (here: `0! = 1`).
- **Recursive case** — the rule `n! = n × (n minus 1)!` that shrinks the problem.
- **long long** — a number type that can hold very big values, because factorials grow fast.

**4. The plan (in human words)**
1. Make a function `factorial(n)`.
2. **Base case:** if `n` is `0` or `1`, the answer is `1` — hand it back.
3. **Recursive case:** otherwise the answer is `n` multiplied by `factorial(n minus 1)`.
4. In `main`, read `n` from the user.
5. Call `factorial(n)` and print the answer.

**5. Diagram**

```mermaid
flowchart TD
    A["Start factorial with n"] --> B{"n is 0 or 1 ?"}
    B -- yes --> C["return 1"]
    B -- no --> D["return n times factorial of n minus 1"]
    D --> A
```

Here is how the calls stack up for `factorial(3)` (each box waits for the one below it):

```text
factorial(3)  -> needs 3 * factorial(2)
  factorial(2)  -> needs 2 * factorial(1)
    factorial(1)  -> base case, returns 1
  factorial(2)  = 2 * 1 = 2
factorial(3)  = 3 * 2 = 6
```

**6. Build it step by step**

First, just the base case and the recursive rule:

```c
long long factorial(int n) {
    if (n <= 1) {        // base case: 0! and 1! are both 1
        return 1;
    }
    return n * factorial(n - 1); // recursive case: shrink n by 1
}
```

For `factorial(3)` the function asks itself smaller questions until it hits the base case:

```text
factorial(3) calls factorial(2) calls factorial(1) -> 1
then multiplies back up: 1 -> 2 -> 6
```

Now wrap it in `main` so a person can type a number:

```c
int main(void) {
    int n;
    printf("Enter a number: ");
    if (scanf("%d", &n) != 1 || n < 0) {  // guard: must be a whole number, not negative
        printf("Please enter a non-negative whole number.\n");
        return 0;
    }
    printf("%d! = %lld\n", n, factorial(n)); // %lld prints a long long
    return 0;
}
```

Typing `5` gives:

```text
Enter a number: 5
5! = 120
```

**7. Full program**

```c
#include <stdio.h>

// factorial: multiply n, n-1, n-2, ... down to 1.
// We use long long because factorials get big very fast.
long long factorial(int n) {
    if (n <= 1) {              // base case: stops the recursion
        return 1;              // 0! and 1! are both 1
    }
    return n * factorial(n - 1); // recursive case: n * (n-1)!
}

int main(void) {
    int n;
    printf("Enter a number: ");
    // Guard the input: it must be a single whole number and not negative.
    if (scanf("%d", &n) != 1 || n < 0) {
        printf("Please enter a non-negative whole number.\n");
        return 0;
    }
    printf("%d! = %lld\n", n, factorial(n));
    return 0;
}
```

**8. Dry run** (tracing `factorial(4)`)

| Step | Call | What it does | Returns |
|------|------|--------------|---------|
| 1 | factorial(4) | n not &le; 1, needs 4 * factorial(3) | waiting |
| 2 | factorial(3) | needs 3 * factorial(2) | waiting |
| 3 | factorial(2) | needs 2 * factorial(1) | waiting |
| 4 | factorial(1) | base case | 1 |
| 5 | factorial(2) | 2 * 1 | 2 |
| 6 | factorial(3) | 3 * 2 | 6 |
| 7 | factorial(4) | 4 * 6 | 24 |

**9. Sample input / output**

```text
Enter a number: 6
6! = 720
```

**10. Watch out!** ⚠️
- **Forgetting the base case** — without `if (n <= 1)` the function calls itself forever and crashes (a "stack overflow").
- **Using `int` for the answer** — `13!` already overflows a normal `int`. Use `long long`.
- **Negative input** — factorial is not defined for negatives; we guard against it.
- **Calling `factorial(n)` instead of `factorial(n - 1)`** — if you forget to shrink `n`, it never reaches the base case.

**11. Speed (complexity)**
We make one call for each number from `n` down to `1`, so it's `O(n)` time (roughly `n` steps). Each waiting call uses a little memory on the stack, so space is also `O(n)`.

**12. Interview tip** 🎯
Always say the two parts out loud: "Base case `0! = 1`, recursive case `n! = n × (n-1)!`." Naming them shows you understand recursion, not just memorised it.

---

### Q26 — Recursive Fibonacci

> Companies: TCS, Infosys, Wipro

**1. What is it asking?**
The **Fibonacci** sequence starts `0, 1`, and every next number is the **sum of the two before it**: `0, 1, 1, 2, 3, 5, 8, 13, ...`. We want the `n`-th Fibonacci number (counting from 0).
Example: input `7` → output `13` (the 7th number, starting count at 0).

**2. Real-life analogy** 💡
Think of rabbits: this month's new baby rabbits equal the number of rabbit pairs from the last two months added together. To know today's total, you ask "how many last month?" and "how many the month before?" — two smaller copies of the same question.

**3. New ideas you'll meet here**
- **Sequence** — an ordered list of numbers following a rule.
- **Two base cases** — sometimes recursion needs more than one stopping point (here `fib(0) = 0` and `fib(1) = 1`).
- **Two recursive calls** — this function calls itself *twice* and adds the results.
- **Branching calls** — one call splits into two, then those split again, forming a tree shape.

**4. The plan (in human words)**
1. Make a function `fib(n)`.
2. **Base case 1:** if `n` is `0`, return `0`.
3. **Base case 2:** if `n` is `1`, return `1`.
4. **Recursive case:** otherwise return `fib(n minus 1) + fib(n minus 2)`.
5. In `main`, read `n` and print `fib(n)`.

**5. Diagram**

```mermaid
flowchart TD
    A["Start fib with n"] --> B{"n is 0 ?"}
    B -- yes --> C["return 0"]
    B -- no --> D{"n is 1 ?"}
    D -- yes --> E["return 1"]
    D -- no --> F["return fib of n minus 1 plus fib of n minus 2"]
```

Here is the tree of calls for `fib(4)` — notice it branches into two each time:

```text
                fib(4)
              /        \
          fib(3)        fib(2)
         /     \        /    \
     fib(2)  fib(1)  fib(1) fib(0)
     /    \
  fib(1) fib(0)
```

**6. Build it step by step**

Start with the two base cases:

```c
int fib(int n) {
    if (n == 0) return 0;   // base case 1
    if (n == 1) return 1;   // base case 2
    return -1;              // placeholder for now
}
```

For `n = 0` it returns `0`; for `n = 1` it returns `1`. Good — the stops work.

Now add the recursive part (the real work):

```c
int fib(int n) {
    if (n == 0) return 0;
    if (n == 1) return 1;
    return fib(n - 1) + fib(n - 2); // add the two previous numbers
}
```

For `fib(4)`:

```text
fib(4) = fib(3) + fib(2)
       = (fib(2)+fib(1)) + (fib(1)+fib(0))
       = ((1+0)+1) + (1+0)
       = 2 + 1
       = 3
```

**7. Full program**

```c
#include <stdio.h>

// fib: the n-th Fibonacci number, counting from 0.
// It calls itself TWICE and adds the answers together.
int fib(int n) {
    if (n == 0) return 0;          // base case 1
    if (n == 1) return 1;          // base case 2
    return fib(n - 1) + fib(n - 2); // recursive case
}

int main(void) {
    int n;
    printf("Enter position n: ");
    // Guard: must be a single whole number and not negative.
    if (scanf("%d", &n) != 1 || n < 0) {
        printf("Please enter a non-negative whole number.\n");
        return 0;
    }
    printf("Fibonacci number at position %d is %d\n", n, fib(n));
    return 0;
}
```

**8. Dry run** (tracing `fib(3)`)

| Step | Call | What it does | Returns |
|------|------|--------------|---------|
| 1 | fib(3) | needs fib(2) + fib(1) | waiting |
| 2 | fib(2) | needs fib(1) + fib(0) | waiting |
| 3 | fib(1) | base case | 1 |
| 4 | fib(0) | base case | 0 |
| 5 | fib(2) | 1 + 0 | 1 |
| 6 | fib(1) | base case | 1 |
| 7 | fib(3) | 1 + 1 | 2 |

**9. Sample input / output**

```text
Enter position n: 7
Fibonacci number at position 7 is 13
```

**10. Watch out!** ⚠️
- **Missing one base case** — you need *both* `n == 0` and `n == 1`, or it dives below zero and never stops.
- **Off-by-one counting** — be clear whether you count from 0 or 1. Here `fib(0) = 0`.
- **Slow for big `n`** — this simple version recalculates the same values many times (you can see `fib(2)` appears twice in the tree). For `n` around 40+ it gets noticeably slow.
- **Overflow** — large Fibonacci numbers exceed `int`; use `long long` if you need big positions.

**11. Speed (complexity)**
Because each call splits into two, the number of calls roughly *doubles* each level: that's about `O(2^n)` time — quite slow for big `n`. Space is `O(n)` for the deepest chain of waiting calls.

**12. Interview tip** 🎯
Mention that recursive Fibonacci is "exponential and repeats work" — then offer the smarter fix: store answers in an array (memoization) or use a simple loop, both `O(n)`.

---

### Q27 — Recursive sum of digits

> Companies: TCS, Infosys, Wipro

**1. What is it asking?**
Add up all the **digits** of a number.
Example: `1234` → `1 + 2 + 3 + 4 = 10`. So input `1234` → output `10`.

**2. Real-life analogy** 💡
Like peeling a banana one layer at a time: you take off the **last digit**, add it to your running total, then hand the **shorter number** back to yourself to peel again — until nothing is left.

**3. New ideas you'll meet here**
- **Modulo operator (mod, written %)** — gives the remainder after division; `1234 % 10` is `4`, the last digit.
- **Integer division (/)** — for whole numbers, `1234 / 10` is `123` (it drops the last digit).
- **Accumulating an answer through recursion** — each call adds its digit and passes the rest down.
- **Base case at zero** — when the number becomes `0`, there are no digits left, so we return `0`.

**4. The plan (in human words)**
1. Make a function `sumDigits(n)`.
2. **Base case:** if `n` is `0`, return `0` (nothing left to add).
3. **Recursive case:** take the last digit with `n mod 10`, add it to `sumDigits(n divide by 10)`.
4. In `main`, read `n` and print the digit sum.

**5. Diagram**

```mermaid
flowchart TD
    A["Start sumDigits with n"] --> B{"n is 0 ?"}
    B -- yes --> C["return 0"]
    B -- no --> D["last = n mod 10"]
    D --> E["return last plus sumDigits of n divide by 10"]
```

How `1234` shrinks each call:

```text
n = 1234   last digit = 4   rest = 123
n = 123    last digit = 3   rest = 12
n = 12     last digit = 2   rest = 1
n = 1      last digit = 1   rest = 0
n = 0      stop, return 0
```

**6. Build it step by step**

First, grab the last digit and the rest:

```c
int sumDigits(int n) {
    if (n == 0) return 0;        // base case: no digits left
    int last = n % 10;           // % 10 gives the last digit
    int rest = n / 10;           // / 10 removes the last digit
    return last + sumDigits(rest); // add this digit to the rest's sum
}
```

For `n = 1234` the calls add: `4 + (3 + (2 + (1 + 0)))` which is `10`.

Now the `main` to read input:

```c
int main(void) {
    int n;
    printf("Enter a number: ");
    if (scanf("%d", &n) != 1) {
        printf("Please enter a whole number.\n");
        return 0;
    }
    if (n < 0) n = -n;           // ignore the sign; digits are the same
    printf("Sum of digits = %d\n", sumDigits(n));
    return 0;
}
```

Typing `1234`:

```text
Enter a number: 1234
Sum of digits = 10
```

**7. Full program**

```c
#include <stdio.h>

// sumDigits: add up every digit of n.
// Each call peels off the last digit and recurses on the rest.
int sumDigits(int n) {
    if (n == 0) {                  // base case: nothing left to add
        return 0;
    }
    int last = n % 10;             // % 10 = last digit (e.g. 1234 % 10 = 4)
    int rest = n / 10;             // / 10 = drop last digit (1234 / 10 = 123)
    return last + sumDigits(rest); // add this digit to the rest
}

int main(void) {
    int n;
    printf("Enter a number: ");
    if (scanf("%d", &n) != 1) {    // guard: must read one whole number
        printf("Please enter a whole number.\n");
        return 0;
    }
    if (n < 0) {
        n = -n;                    // make it positive; digits are the same
    }
    printf("Sum of digits = %d\n", sumDigits(n));
    return 0;
}
```

**8. Dry run** (tracing `sumDigits(123)`)

| Step | n | last = n mod 10 | rest = n divide 10 | Returns |
|------|---|-----------------|--------------------|---------|
| 1 | 123 | 3 | 12 | 3 + sumDigits(12) |
| 2 | 12 | 2 | 1 | 2 + sumDigits(1) |
| 3 | 1 | 1 | 0 | 1 + sumDigits(0) |
| 4 | 0 | — | — | 0 |
| 5 | back up | — | — | 1+0=1, 2+1=3, 3+3=6 |

Final answer: `6`.

**9. Sample input / output**

```text
Enter a number: 9085
Sum of digits = 22
```

**10. Watch out!** ⚠️
- **Base case `n == 0`** — if you forget it, dividing keeps giving `0` and the function never returns.
- **Confusing `%` and `/`** — `%` (mod) gives the last digit, `/` (divide) removes it. Mixing them breaks everything.
- **Negative numbers** — `-123 % 10` can be negative in C, so we flip the sign first.
- **Typing the special case `0`** — input `0` correctly returns `0` because of the base case. Good.

**11. Speed (complexity)**
We make one call per digit. A number with `d` digits takes `d` steps, so it's `O(d)` time and `O(d)` space — very fast (even a billion has only 10 digits).

**12. Interview tip** 🎯
Say it cleanly: "`n % 10` reads the last digit, `n / 10` chops it off, recurse until `n` is 0." That one sentence is the whole solution.

---

### Q28 — Recursive reverse number

> Companies: TCS, Infosys, Wipro

**1. What is it asking?**
Turn a number back-to-front.
Example: `1234` → `4321`. So input `1234` → output `4321`.

**2. Real-life analogy** 💡
Like reading a line of train carriages from the back. You note the **last carriage** first, write it at the front of your new train, then look at the **rest** of the carriages and do the same — building the reversed train one carriage at a time.

**3. New ideas you'll meet here**
- **Place value** — in `4321`, the `4` is in the thousands place; reversing means rebuilding these places.
- **Helper parameter** — we pass an extra value (`rev`, the answer-so-far) along through the calls.
- **Building a number** — `rev = rev * 10 + digit` slides existing digits left and drops the new one on the right.
- **Multiply by 10** — shifts every digit one place to the left (adds a `0` slot on the right).

**4. The plan (in human words)**
1. Make a function `reverse(n, rev)` where `rev` starts at `0`.
2. **Base case:** if `n` is `0`, return `rev` (we've used every digit).
3. **Recursive case:** take the last digit `n mod 10`, build `rev * 10 + digit`, and recurse with `n divide by 10`.
4. In `main`, read `n`, call `reverse(n, 0)`, print the result.

**5. Diagram**

```mermaid
flowchart TD
    A["Start reverse with n and rev"] --> B{"n is 0 ?"}
    B -- yes --> C["return rev"]
    B -- no --> D["digit = n mod 10"]
    D --> E["newRev = rev times 10 plus digit"]
    E --> F["call reverse with n divide by 10 and newRev"]
    F --> A
```

How `rev` grows while `n` shrinks for `1234`:

```text
n = 1234   digit = 4   rev: 0  -> 4
n = 123    digit = 3   rev: 4  -> 43
n = 12     digit = 2   rev: 43 -> 432
n = 1      digit = 1   rev: 432-> 4321
n = 0      stop, return rev = 4321
```

**6. Build it step by step**

Carry the answer-so-far in a second parameter `rev`:

```c
int reverse(int n, int rev) {
    if (n == 0) return rev;        // base case: all digits used
    int digit = n % 10;            // last digit
    return reverse(n / 10, rev * 10 + digit); // shift rev left, add digit
}
```

Watch `rev` build up for `n = 1234`: `0` → `4` → `43` → `432` → `4321`.

Now `main` starts `rev` at `0`:

```c
int main(void) {
    int n;
    printf("Enter a number: ");
    if (scanf("%d", &n) != 1 || n < 0) {
        printf("Please enter a non-negative whole number.\n");
        return 0;
    }
    printf("Reversed = %d\n", reverse(n, 0)); // start the answer at 0
    return 0;
}
```

Typing `1234`:

```text
Enter a number: 1234
Reversed = 4321
```

**7. Full program**

```c
#include <stdio.h>

// reverse: flip the digits of n.
// rev carries the "answer so far" through each call (starts at 0).
int reverse(int n, int rev) {
    if (n == 0) {                          // base case: no digits left
        return rev;                        // rev now holds the reversed number
    }
    int digit = n % 10;                    // grab the last digit
    // rev * 10 slides current digits left; + digit drops the new one on the right
    return reverse(n / 10, rev * 10 + digit);
}

int main(void) {
    int n;
    printf("Enter a number: ");
    if (scanf("%d", &n) != 1 || n < 0) {   // guard: one non-negative whole number
        printf("Please enter a non-negative whole number.\n");
        return 0;
    }
    printf("Reversed = %d\n", reverse(n, 0)); // begin with rev = 0
    return 0;
}
```

**8. Dry run** (tracing `reverse(123, 0)`)

| Step | n | digit = n mod 10 | rev before | rev after = rev*10 + digit |
|------|---|------------------|------------|----------------------------|
| 1 | 123 | 3 | 0 | 3 |
| 2 | 12 | 2 | 3 | 32 |
| 3 | 1 | 1 | 32 | 321 |
| 4 | 0 | — | 321 | return 321 |

Final answer: `321`.

**9. Sample input / output**

```text
Enter a number: 50700
Reversed = 705
```

(Notice the trailing zeros of the input disappear — `00705` is just the number `705`.)

**10. Watch out!** ⚠️
- **Forgetting to start `rev` at 0** — call it as `reverse(n, 0)`, not `reverse(n)`.
- **Doing `rev + digit` instead of `rev * 10 + digit`** — without the `* 10`, the digits pile up in one place and you just get a sum, not a reversal.
- **Leading zeros vanish** — reversing `100` gives `1`; that's expected for a number (zeros on the left have no value).
- **Big inputs overflow** — reversing can make a number too big for `int` (e.g. it crosses ~2.1 billion). For very large inputs use `long long`.

**11. Speed (complexity)**
One call per digit again: `O(d)` time and `O(d)` space for a `d`-digit number. Fast and tidy.

**12. Interview tip** 🎯
Point out the "accumulator" trick: passing `rev` down through the calls avoids extra work. Interviewers like seeing that you can carry state through recursion.

---

## ✅ Recap

- **Recursion** is a function calling itself on a *smaller* version of the problem. 🌀
- Every recursive function needs a **base case** (when to stop) and a **recursive case** (how to shrink).
- **Factorial** and **sum of digits** shrink by one step at a time — clean `O(n)` recursion.
- **Fibonacci** branches into two calls, which is elegant but slow (`O(2^n)`) — mention memoization in interviews.
- **Reverse number** shows the **accumulator** pattern: carry the answer-so-far (`rev`) through the calls.
- The magic words to repeat in any interview: **"base case + recursive case."** 🎯

Next: [Day 8](../docs/day08.md) →
