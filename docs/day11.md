# Day 11 — Functions (part 1): your own reusable blocks

Welcome to Day 11! 🎉 Today you learn how to make your **own little machines** called *functions* — small named blocks of code you can use again and again. This is huge for interviews: companies like TCS, Infosys, and Wipro love asking you to "write a function that does X", so getting comfy here makes the rest of the course easy.

## 🎯 What you'll learn today
- What a **function** is and why we split code into small named pieces.
- **Parameters** (the inputs you hand a function) and the **return value** (the answer it hands back).
- **Function prototype** (a one-line promise telling the compiler a function exists).
- **Calling** a function from `main`.
- Reusing one helper to check **prime** numbers and another to compute **factorial**.
- Using a **loop** inside a function and returning early.

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q41 | Write function to find sum of two numbers | TCS, Infosys, Wipro | _(code is in this lesson)_ |
| Q42 | Write function to find maximum | TCS, Infosys, Wipro | _(code is in this lesson)_ |
| Q43 | Write function to check prime | TCS, Infosys, Wipro | _(code is in this lesson)_ |
| Q44 | Write function to find factorial | TCS, Infosys, Wipro | _(code is in this lesson)_ |

---

### Q41 — Write function to find sum of two numbers

> Companies: TCS, Infosys, Wipro

**1. What is it asking?**
Make a small named block of code that takes two numbers and gives back their total. Then use it from your main program.
Example: input `3` and `5` -> output `8`.

**2. Real-life analogy** 💡
Think of a **toaster** 🍞. You put bread *in* (the inputs), it does its job, and hands you toast *out* (the result). A function is your own toaster: you give it numbers, it gives back an answer — and you can use it as many times as you like.

**3. New ideas you'll meet here**
- **Function** — a named block of code you can run by calling its name, again and again.
- **Parameter** — a labelled box that holds an input the function receives (here, the two numbers).
- **Return value** — the single answer a function hands back to whoever called it.
- **`return` keyword** — the word that says "send this value back and stop the function".
- **Function prototype** — a one-line promise near the top that tells the compiler "this function exists, trust me".
- **Function call** — the moment you write the function's name to actually run it.

**4. The plan (in human words)**
1. Write a function named `add` that takes two int inputs `a` and `b`.
2. Inside it, add them and `return` the total.
3. In `main`, read two numbers from the user.
4. Call `add` with those numbers and store the answer.
5. Print the answer.

**5. Diagram**

```mermaid
flowchart TD
    A["Start main"] --> B["Read a and b"]
    B --> C["Call add with a and b"]
    C --> D["Inside add: result = a plus b"]
    D --> E["Return result back to main"]
    E --> F["Print the result"]
    F --> G["End"]
```

Here is how the data flows between `main` and the function:

```text
        a = 3            b = 5
          \               /
           \             /
            v           v
        +-------------------+
        |  add(a, b)        |   <- function (the toaster)
        |  result = a + b   |
        |  return 8         |
        +-------------------+
                  |
                  v
        main gets back 8
```

**6. Build it step by step**

Step A — first, just the function on its own:

```c
// add takes two whole numbers and returns their total.
// "int" before the name means it hands back a whole number.
int add(int a, int b) {
    return a + b;   // do the work and send the answer back
}
```

If `add(3, 5)` runs, the value handed back is:

```text
8
```

Step B — now call it from main and print:

```c
int main(void) {
    int x = 3, y = 5;
    int total = add(x, y);   // call the function, catch the answer
    printf("Sum = %d\n", total);
    return 0;
}
```

For `x = 3`, `y = 5` the program prints:

```text
Sum = 8
```

**7. Full program**

```c
#include <stdio.h>

// Function prototype: a promise that "add" exists below.
// (Lets us define add after main if we want.)
int add(int a, int b);

int main(void) {
    int a, b;

    printf("Enter two numbers: ");
    // %d reads a whole number; &a is "the address of a" so scanf can fill it.
    if (scanf("%d %d", &a, &b) != 2) {
        printf("Invalid input.\n");
        return 1;   // stop early if the user typed something odd
    }

    int total = add(a, b);   // reuse our little machine
    printf("Sum = %d\n", total);

    return 0;
}

// The actual function body.
int add(int a, int b) {
    return a + b;   // add them and hand the answer back
}
```

**8. Dry run** (example: user types `10 20`)

| Step | a | b | total | Output |
|------|----|----|-------|--------|
| 1 | ? | ? | ? | "Enter two numbers: " |
| 2 | 10 | 20 | ? | (read done) |
| 3 | 10 | 20 | 30 | (add returned 30) |
| 4 | 10 | 20 | 30 | "Sum = 30" |

**9. Sample input / output**

```text
Enter two numbers: 10 20
Sum = 30
```

**10. Watch out!** ⚠️
- The **return type** (`int`) must match what you return. Returning a number from a function declared `void` is an error.
- Don't forget `&` in `scanf("%d %d", &a, &b)` — without it, the program may crash.
- Calling `add(a b)` (missing the comma) won't compile; arguments are separated by commas.

**11. Speed (complexity)**
We do one addition, no loops. That's **O(1)** time (constant — same speed no matter the numbers) and **O(1)** space.

**12. Interview tip** 🎯
Say it out loud: "A function takes parameters and `return`s one value." Showing you know *prototype, definition, and call* is what they grade.

---

### Q42 — Write function to find maximum

> Companies: TCS, Infosys, Wipro

**1. What is it asking?**
Make a function that takes two numbers and gives back the **bigger** one.
Example: input `7` and `4` -> output `7`.

**2. Real-life analogy** 💡
Two friends stand back to back to see who is **taller** 📏. Whoever is taller "wins". The function looks at both numbers and returns the winner.

**3. New ideas you'll meet here**
- **Comparison operator `>`** — asks "is the left value greater than the right value?" and answers yes or no.
- **`if` / `else`** — a fork in the road: do one thing when the test is true, another when false.
- **Conditional inside a function** — the function decides which value to return based on a test.

**4. The plan (in human words)**
1. Write a function `maximum(a, b)`.
2. If `a` is greater than `b`, return `a`.
3. Otherwise, return `b`.
4. In `main`, read two numbers and print the result of `maximum`.

**5. Diagram**

```mermaid
flowchart TD
    A["Start maximum a, b"] --> B{"a &gt; b ?"}
    B -- yes --> C["Return a"]
    B -- no --> D["Return b"]
    C --> E["Back to main, print it"]
    D --> E
```

```text
    a = 7        b = 4
      \           /
       v         v
   +--------------------+
   | maximum(a, b)      |
   | is 7 > 4 ? yes     |
   | return 7           |
   +--------------------+
            |
            v
        main prints 7
```

**6. Build it step by step**

Step A — the decision logic:

```c
// Returns the larger of two whole numbers.
int maximum(int a, int b) {
    if (a > b) {
        return a;   // a wins
    }
    return b;       // otherwise b wins (or they are equal)
}
```

If `maximum(7, 4)` runs, the test `7 > 4` is true, so it returns:

```text
7
```

Step B — wire it into main:

```c
int main(void) {
    int x = 7, y = 4;
    printf("Max = %d\n", maximum(x, y));
    return 0;
}
```

Output for `7` and `4`:

```text
Max = 7
```

**7. Full program**

```c
#include <stdio.h>

int maximum(int a, int b);   // prototype: promise it exists below

int main(void) {
    int a, b;

    printf("Enter two numbers: ");
    if (scanf("%d %d", &a, &b) != 2) {
        printf("Invalid input.\n");
        return 1;
    }

    printf("Max = %d\n", maximum(a, b));   // call and print in one line
    return 0;
}

// If a is bigger, hand back a; else hand back b.
int maximum(int a, int b) {
    if (a > b) {
        return a;
    }
    return b;
}
```

**8. Dry run** (example: user types `4 9`)

| Step | a | b | Test `a > b` | Returns | Output |
|------|----|----|--------------|---------|--------|
| 1 | 4 | 9 | — | — | "Enter two numbers: " |
| 2 | 4 | 9 | 4 > 9 = false | b = 9 | — |
| 3 | 4 | 9 | — | 9 | "Max = 9" |

**9. Sample input / output**

```text
Enter two numbers: 4 9
Max = 9
```

**10. Watch out!** ⚠️
- If the two numbers are equal, this returns `b` — that's fine, they're the same value anyway.
- Use `>` (greater than), not `=` (assignment). Mixing them up is a classic bug.
- The function returns a value, so don't declare it `void`.

**11. Speed (complexity)**
One comparison, no loops: **O(1)** time and **O(1)** space.

**12. Interview tip** 🎯
Mention you can chain it: `maximum(maximum(a, b), c)` finds the max of three. Reusing functions impresses interviewers.

---

### Q43 — Write function to check prime

> Companies: TCS, Infosys, Wipro

**1. What is it asking?**
Make a function that tells whether a number is **prime**. A prime number is a whole number greater than 1 that can only be divided evenly by 1 and itself.
Example: input `7` -> output "Prime" (because nothing between 2 and 6 divides it). Input `9` -> "Not prime" (because 3 divides it).

**2. Real-life analogy** 💡
Imagine you have 7 candies 🍬 and you try to share them into equal piles among 2, 3, 4, 5, or 6 friends. None of those work without leftovers — so 7 is "lonely", a prime. With 9 candies, 3 friends each get exactly 3, so 9 is *not* prime.

**3. New ideas you'll meet here**
- **Modulo `%`** — gives the remainder after dividing; `9 % 3` is 0 (no leftover), `7 % 2` is 1 (one leftover).
- **`for` loop** — repeats a block while a counter walks through a range of numbers.
- **Loop divisor check** — we test each candidate divisor to see if it divides evenly.
- **Early return** — the moment we find one divisor, we return "not prime" right away and stop looking.
- **Boolean-style return** — we return `1` for true (prime) and `0` for false (not prime), a common C habit.

**4. The plan (in human words)**
1. Write a function `is_prime(n)`.
2. If `n` is less than 2, it's not prime — return 0.
3. Loop a divisor `i` from 2 up to `n - 1`.
4. If `n % i == 0` (divides evenly), it's not prime — return 0 immediately.
5. If the loop finishes finding no divisor, it's prime — return 1.
6. In `main`, read `n` and print Prime or Not prime.

**5. Diagram**

```mermaid
flowchart TD
    A["Start is_prime n"] --> B{"n &lt; 2 ?"}
    B -- yes --> C["Return 0 not prime"]
    B -- no --> D["i = 2"]
    D --> E{"i &lt; n ?"}
    E -- no --> F["Return 1 prime"]
    E -- yes --> G{"n mod i equals 0 ?"}
    G -- yes --> H["Return 0 not prime"]
    G -- no --> I["i = i plus 1"]
    I --> E
```

```text
Checking n = 7, divisors we test:

   i:   2     3     4     5     6
        |     |     |     |     |
  7 % i:1     1     3     2     1     <- none are 0
                                       => 7 is PRIME
```

**6. Build it step by step**

Step A — handle the easy "too small" case and start the loop:

```c
int is_prime(int n) {
    if (n < 2) {
        return 0;   // 0, 1, and negatives are NOT prime
    }
    // ... loop comes next
    return 1;
}
```

For `n = 1`, the function returns:

```text
0   (not prime)
```

Step B — add the divisor-checking loop:

```c
int is_prime(int n) {
    if (n < 2) {
        return 0;
    }
    // Try every divisor from 2 up to n-1.
    for (int i = 2; i < n; i++) {
        if (n % i == 0) {   // i divides n with no remainder
            return 0;       // found a divisor -> not prime, stop now
        }
    }
    return 1;   // no divisor found -> prime
}
```

For `n = 9`: when `i = 3`, `9 % 3 == 0`, so it returns:

```text
0   (not prime)
```

**7. Full program**

```c
#include <stdio.h>

int is_prime(int n);   // prototype

int main(void) {
    int n;

    printf("Enter a number: ");
    if (scanf("%d", &n) != 1) {
        printf("Invalid input.\n");
        return 1;
    }

    if (is_prime(n)) {
        printf("%d is Prime\n", n);
    } else {
        printf("%d is Not prime\n", n);
    }

    return 0;
}

// Returns 1 if n is prime, otherwise 0.
int is_prime(int n) {
    if (n < 2) {
        return 0;            // numbers below 2 are never prime
    }
    for (int i = 2; i < n; i++) {
        if (n % i == 0) {    // evenly divisible -> has a factor
            return 0;        // so it cannot be prime
        }
    }
    return 1;                // survived all tests -> prime
}
```

**8. Dry run** (example: `n = 7`)

| Step | i | Test `7 % i == 0` | Action |
|------|----|-------------------|--------|
| 1 | 2 | 1 == 0? no | keep going |
| 2 | 3 | 1 == 0? no | keep going |
| 3 | 4 | 3 == 0? no | keep going |
| 4 | 5 | 2 == 0? no | keep going |
| 5 | 6 | 1 == 0? no | loop ends |
| 6 | — | — | return 1 -> "7 is Prime" |

**9. Sample input / output**

```text
Enter a number: 7
7 is Prime
```

```text
Enter a number: 9
9 is Not prime
```

**10. Watch out!** ⚠️
- Remember `1` is **not** prime, and neither are `0` or negative numbers — that's why the `n < 2` check comes first.
- `%` only works on whole numbers (int), not on decimals.
- Don't write `n % i = 0` (one `=`). Comparison needs `==` (two equals signs).

**11. Speed (complexity)**
We test divisors from 2 to `n - 1`, so up to `n` checks: **O(n)** time, **O(1)** space. (A faster trick is looping only up to the square root of `n` — a nice thing to mention in an interview.)

**12. Interview tip** 🎯
Say: "I can speed this to **O(√n)** by looping `i` while `i * i <= n`." That one line shows real understanding.

---

### Q44 — Write function to find factorial

> Companies: TCS, Infosys, Wipro

**1. What is it asking?**
Make a function that computes the **factorial** of a number `n`, written `n!`. It means multiply all whole numbers from 1 up to `n` together.
Example: input `5` -> output `120` (because `5 × 4 × 3 × 2 × 1 = 120`). And `0!` is defined as `1`.

**2. Real-life analogy** 💡
Think of how many ways you can line up 5 different toys 🧸 in a row. The first spot has 5 choices, the next 4, then 3, 2, 1 — multiply them and you get 120 arrangements. That product is exactly the factorial.

**3. New ideas you'll meet here**
- **Accumulator variable** — a box (here called `result`) that starts at 1 and grows by multiplying as the loop runs.
- **`for` loop counting up** — walks `i` from 1 to `n`, one step at a time.
- **`long long` type** — a bigger number box, because factorials grow huge very fast.
- **Multiplying inside a loop** — each turn we do `result = result * i` to build up the answer.

**4. The plan (in human words)**
1. Write a function `factorial(n)`.
2. Start an accumulator `result` at 1.
3. Loop `i` from 1 up to `n`, multiplying `result` by `i` each time.
4. Return `result`.
5. In `main`, read `n` and print the factorial.

**5. Diagram**

```mermaid
flowchart TD
    A["Start factorial n"] --> B["result = 1"]
    B --> C["i = 1"]
    C --> D{"i &lt;= n ?"}
    D -- no --> E["Return result"]
    D -- yes --> F["result = result times i"]
    F --> G["i = i plus 1"]
    G --> D
```

```text
Building 5! step by step (result grows each turn):

  i:        1     2     3      4       5
  result:   1     2     6      24      120
            ^start
                                       ^final answer
```

**6. Build it step by step**

Step A — set up the accumulator and loop:

```c
long long factorial(int n) {
    long long result = 1;   // start at 1 (multiplying by 1 changes nothing)
    for (int i = 1; i <= n; i++) {
        result = result * i;   // multiply in the next number
    }
    return result;
}
```

For `n = 3`, after the loop `result` is `1*1*2*3`:

```text
6
```

Step B — call it from main:

```c
int main(void) {
    int n = 5;
    printf("%d! = %lld\n", n, factorial(n));  // %lld prints a long long
    return 0;
}
```

Output for `n = 5`:

```text
5! = 120
```

**7. Full program**

```c
#include <stdio.h>

long long factorial(int n);   // prototype; returns a big number type

int main(void) {
    int n;

    printf("Enter a number: ");
    if (scanf("%d", &n) != 1) {
        printf("Invalid input.\n");
        return 1;
    }

    if (n < 0) {
        // Factorial is not defined for negative numbers.
        printf("Factorial is not defined for negative numbers.\n");
        return 1;
    }

    // %lld is the format specifier for a long long value.
    printf("%d! = %lld\n", n, factorial(n));

    return 0;
}

// Multiply 1 * 2 * ... * n. For n = 0 the loop doesn't run, so result stays 1.
long long factorial(int n) {
    long long result = 1;   // accumulator, starts at 1
    for (int i = 1; i <= n; i++) {
        result = result * i;   // grow the product step by step
    }
    return result;
}
```

**8. Dry run** (example: `n = 5`)

| Step | i | result before | result after (× i) |
|------|----|---------------|--------------------|
| start | — | — | 1 |
| 1 | 1 | 1 | 1 |
| 2 | 2 | 1 | 2 |
| 3 | 3 | 2 | 6 |
| 4 | 4 | 6 | 24 |
| 5 | 5 | 24 | 120 |
| end | — | 120 | return 120 |

**9. Sample input / output**

```text
Enter a number: 5
5! = 120
```

```text
Enter a number: 0
0! = 1
```

**10. Watch out!** ⚠️
- Start `result` at **1**, not 0 — multiplying by 0 would wipe out everything.
- Factorials explode fast: `21!` is too big even for `long long`. For interview-sized inputs this is fine, but mention overflow.
- Negative input has no factorial; guard against it (we print a message and stop).
- Use `%lld` to print a `long long`; using `%d` would print the wrong value.

**11. Speed (complexity)**
We multiply once per number from 1 to `n`, so **O(n)** time and **O(1)** space.

**12. Interview tip** 🎯
Be ready to also write factorial **recursively** (a function that calls itself): `n * factorial(n-1)` with `factorial(0) = 1`. Knowing both the loop and recursion versions is a strong answer.

---

## ✅ Recap
- A **function** is your own reusable machine: it takes **parameters** and `return`s one answer.
- A **prototype** is a one-line promise so the compiler knows the function exists before it sees the full body.
- `add` and `maximum` showed simple **O(1)** functions; `is_prime` and `factorial` showed functions with a **loop** inside.
- Match your **return type** to what you return, use the right **format specifier** (`%d`, `%lld`), and guard bad input.
- Reusing functions (like nesting `maximum`, or calling `is_prime` in a loop) is what makes code clean — and impresses interviewers.

Next: [Day 12](../docs/day12.md) ➡️
