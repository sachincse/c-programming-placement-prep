# Day 1 — Your first loops: counting, %, and / on a number

Welcome! 👋 Today is the very first day, and we will write tiny programs that do something a calculator does: count things, multiply, and pull a number apart digit by digit. The secret tool behind all of it is the **loop** — a way to tell the computer "do this again and again until I say stop." These four problems show up in almost every fresher interview at TCS, Infosys, and Wipro, so getting them into your fingers now pays off all month. 🚀

## 🎯 What you'll learn today

- What a **variable** is (a labelled box that holds a number).
- What a **loop** is, and how a **for-loop** repeats steps.
- The **modulo operator** `%` (the *remainder* after dividing).
- **Integer division** `/` (whole-number division that throws away the leftover).
- How to read input with `scanf` and print with `printf`.
- How to build a program in small pieces and trace it by hand (a **dry run**).

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q1 | Sum of first N natural numbers | TCS, Infosys, Wipro | (in this lesson) |
| Q2 | Multiplication table of a number | TCS, Infosys, Wipro | (in this lesson) |
| Q3 | Factorial of a number | TCS, Infosys, Wipro | (in this lesson) |
| Q4 | Count digits in a number | TCS, Infosys, Wipro | (in this lesson) |

> This day has no separate `.c` file — each "Full program" block below is complete and ready to compile.

---

### Q1 — Calculate sum of first N natural numbers

> Companies: TCS, Infosys, Wipro

**1. What is it asking?**
Add up all the counting numbers from 1 up to some number N. **Natural numbers** are the ordinary counting numbers 1, 2, 3, 4, and so on.
Example: if N is 5, the answer is 1 + 2 + 3 + 4 + 5 = 15. So input 5 gives output 15.

**2. Real-life analogy** 💡
Imagine you drop 1 coin in a jar on day 1, 2 coins on day 2, 3 on day 3... By day 5 you want to know how many coins are in the jar in total. You keep a running total and add each day's coins.

**3. New ideas you'll meet here**
- **Variable** — a labelled box in memory that holds one value, like `sum`.
- **int (integer)** — a type of box that holds whole numbers (no decimals), like 5 or -12.
- **for-loop** — a way to repeat steps a fixed number of times while a counter goes up.
- **Accumulator** — a variable that keeps adding things into itself to build a total.
- **scanf / printf** — `scanf` reads a number you type; `printf` shows text and numbers on screen.

**4. The plan (in human words)**
1. Ask the user for a number N and store it.
2. Make a box called `sum` and start it at 0.
3. Let a counter `i` go from 1 up to N, one step at a time.
4. Each step, add `i` into `sum`.
5. When the counter passes N, stop and print `sum`.

**5. Diagram**

```mermaid
flowchart TD
    A["Start: read n"] --> B["sum = 0 and i = 1"]
    B --> C{"i &lt;= n ?"}
    C -- yes --> D["sum = sum + i"]
    D --> E["i = i + 1"]
    E --> C
    C -- no --> F["print sum"]
    F --> G["End"]
```

**6. Build it step by step**

First, read the number and set up our boxes.

```c
#include <stdio.h>

int main(void) {
    int n;                 // the limit the user gives us
    printf("Enter N: ");
    scanf("%d", &n);       // %d means "a whole number"; &n is "the box's address"

    int sum = 0;           // start the running total at 0
    printf("n = %d, sum starts at %d\n", n, sum);
    return 0;
}
```

For input `5`, the state right now is:

```text
n = 5, sum starts at 0
```

Now add the loop that walks from 1 to n and adds each value.

```c
    int sum = 0;
    for (int i = 1; i <= n; i++) {   // i goes 1,2,3,... up to n
        sum = sum + i;               // pour i into the total
    }
    printf("Sum = %d\n", sum);
```

Watching `sum` grow for n = 5:

```text
i=1 -> sum=1
i=2 -> sum=3
i=3 -> sum=6
i=4 -> sum=10
i=5 -> sum=15
Sum = 15
```

**7. Full program**

```c
#include <stdio.h>

int main(void) {
    int n;
    printf("Enter N: ");
    if (scanf("%d", &n) != 1) {   // make sure we actually read a number
        printf("Invalid input.\n");
        return 0;
    }

    int sum = 0;                  // accumulator starts empty
    for (int i = 1; i <= n; i++) {
        sum = sum + i;            // add the current counter to the total
    }

    printf("Sum of first %d natural numbers = %d\n", n, sum);
    return 0;
}
```

**8. Dry run** (example: n = 4)

| Step | i | i <= n ? | sum after this step | Output |
|------|---|----------|---------------------|--------|
| start | 1 | yes | 0 + 1 = 1 | |
| loop | 2 | yes | 1 + 2 = 3 | |
| loop | 3 | yes | 3 + 3 = 6 | |
| loop | 4 | yes | 6 + 4 = 10 | |
| check | 5 | no | 10 | print 10 |

**9. Sample input / output**

```text
Enter N: 4
Sum of first 4 natural numbers = 10
```

**10. Watch out!** ⚠️
- Starting `sum` at some leftover value instead of `0` gives a wrong total — always initialise it.
- Using `i < n` instead of `i <= n` skips the last number. For "up to N", you need `<=`.
- Forgetting the `&` in `scanf("%d", &n)` — `scanf` needs the box's address, not its value.

**11. Speed (complexity)**
We touch each number from 1 to N exactly once, so the work grows in step with N — that's **O(n)** time. We only use a couple of boxes, so memory is **O(1)** (constant).

**12. Interview tip** 🎯
If they ask for it in one line with no loop, use the formula `n * (n + 1) / 2` — it gives the same answer instantly.

---

### Q2 — Print multiplication table of a given number

> Companies: TCS, Infosys, Wipro

**1. What is it asking?**
Print the times-table of a number, usually from 1 to 10.
Example: input 3 gives lines like `3 x 1 = 3`, `3 x 2 = 6`, ... up to `3 x 10 = 30`.

**2. Real-life analogy** 💡
It's like the table you chanted in school: "three ones are three, three twos are six..." The computer chants it for you.

**3. New ideas you'll meet here**
- **Multiplication operator `*`** — the symbol C uses to multiply two numbers.
- **Loop counter** — the `i` that climbs 1, 2, 3, ... and acts as the multiplier.
- **Newline `\n`** — a special code inside text that means "go to the next line."

**4. The plan (in human words)**
1. Read the number whose table we want, call it `num`.
2. Let a counter `i` go from 1 to 10.
3. Each step, compute `num * i`.
4. Print the line `num x i = result`.
5. Stop after 10.

**5. Diagram**

```mermaid
flowchart TD
    A["Start: read num"] --> B["i = 1"]
    B --> C{"i &lt;= 10 ?"}
    C -- yes --> D["print num times i"]
    D --> E["i = i + 1"]
    E --> C
    C -- no --> F["End"]
```

**6. Build it step by step**

Read the number first.

```c
#include <stdio.h>

int main(void) {
    int num;
    printf("Enter a number: ");
    scanf("%d", &num);
    printf("Table of %d:\n", num);
    return 0;
}
```

For input `3`:

```text
Table of 3:
```

Now add the loop that prints each row.

```c
    for (int i = 1; i <= 10; i++) {
        printf("%d x %d = %d\n", num, i, num * i);
    }
```

The rows produced for num = 3:

```text
3 x 1 = 3
3 x 2 = 6
3 x 3 = 9
```

(...and it keeps going to `3 x 10 = 30`.)

**7. Full program**

```c
#include <stdio.h>

int main(void) {
    int num;
    printf("Enter a number: ");
    if (scanf("%d", &num) != 1) {
        printf("Invalid input.\n");
        return 0;
    }

    printf("Multiplication table of %d:\n", num);
    for (int i = 1; i <= 10; i++) {          // i is the multiplier 1..10
        printf("%d x %d = %d\n", num, i, num * i);
    }
    return 0;
}
```

**8. Dry run** (example: num = 5)

| Step | i | num * i | Output line |
|------|---|---------|-------------|
| 1 | 1 | 5 | 5 x 1 = 5 |
| 2 | 2 | 10 | 5 x 2 = 10 |
| 3 | 3 | 15 | 5 x 3 = 15 |
| ... | ... | ... | ... |
| 10 | 10 | 50 | 5 x 10 = 50 |

**9. Sample input / output**

```text
Enter a number: 5
Multiplication table of 5:
5 x 1 = 5
5 x 2 = 10
5 x 3 = 15
5 x 4 = 20
5 x 5 = 25
5 x 6 = 30
5 x 7 = 35
5 x 8 = 40
5 x 9 = 45
5 x 10 = 50
```

**10. Watch out!** ⚠️
- Forgetting `\n` makes all rows stick together on one line.
- Looping `i <= 9` stops at 9 — for a full table you need `i <= 10`.
- Mixing up the format specifiers: each `%d` must line up with one number in the right order.

**11. Speed (complexity)**
We print a fixed 10 lines (or N lines if the range is N), so it's **O(n)** time and **O(1)** space.

**12. Interview tip** 🎯
If asked to make it flexible, replace `10` with a second input variable so the table length is configurable.

---

### Q3 — Find factorial of a number

> Companies: TCS, Infosys, Wipro

**1. What is it asking?**
The **factorial** of a number N (written `N!`) means multiply all whole numbers from 1 up to N together.
Example: `5! = 1 x 2 x 3 x 4 x 5 = 120`. So input 5 gives output 120. By rule, `0! = 1`.

**2. Real-life analogy** 💡
You have 5 different books and want to know how many ways you can line them up on a shelf. The answer is 5! = 120 — factorial counts arrangements.

**3. New ideas you'll meet here**
- **long long** — a bigger integer box, because factorials grow huge very fast.
- **Multiplying accumulator** — like the sum total earlier, but it starts at 1 and multiplies instead of adds.
- **Edge case** — a special input (here, 0) that needs its own correct answer.

**4. The plan (in human words)**
1. Read the number N.
2. Make a box `fact` and start it at 1 (not 0 — multiplying by 0 ruins everything).
3. Let a counter `i` go from 1 to N.
4. Each step, multiply `fact` by `i`.
5. Print `fact`. (For N = 0 the loop never runs, so `fact` stays 1, which is correct.)

**5. Diagram**

```mermaid
flowchart TD
    A["Start: read n"] --> B["fact = 1 and i = 1"]
    B --> C{"i &lt;= n ?"}
    C -- yes --> D["fact = fact times i"]
    D --> E["i = i + 1"]
    E --> C
    C -- no --> F["print fact"]
    F --> G["End"]
```

**6. Build it step by step**

Set up the box at 1.

```c
#include <stdio.h>

int main(void) {
    int n;
    printf("Enter N: ");
    scanf("%d", &n);

    long long fact = 1;     // start at 1 because we will multiply
    printf("fact starts at %lld\n", fact);
    return 0;
}
```

For input `5`:

```text
fact starts at 1
```

Add the multiplying loop.

```c
    long long fact = 1;
    for (int i = 1; i <= n; i++) {
        fact = fact * i;        // grow the product
    }
    printf("%d! = %lld\n", n, fact);
```

Watching `fact` grow for n = 5:

```text
i=1 -> fact=1
i=2 -> fact=2
i=3 -> fact=6
i=4 -> fact=24
i=5 -> fact=120
5! = 120
```

**7. Full program**

```c
#include <stdio.h>

int main(void) {
    int n;
    printf("Enter N: ");
    if (scanf("%d", &n) != 1 || n < 0) {   // factorial is not defined for negatives
        printf("Please enter a number that is 0 or more.\n");
        return 0;
    }

    long long fact = 1;                    // 0! and 1! are both 1
    for (int i = 1; i <= n; i++) {
        fact = fact * i;                   // multiply the current counter in
    }

    printf("%d! = %lld\n", n, fact);
    return 0;
}
```

**8. Dry run** (example: n = 4)

| Step | i | i <= n ? | fact after this step | Output |
|------|---|----------|----------------------|--------|
| start | 1 | yes | 1 * 1 = 1 | |
| loop | 2 | yes | 1 * 2 = 2 | |
| loop | 3 | yes | 2 * 3 = 6 | |
| loop | 4 | yes | 6 * 4 = 24 | |
| check | 5 | no | 24 | print 24 |

**9. Sample input / output**

```text
Enter N: 4
4! = 24
```

**10. Watch out!** ⚠️
- Starting `fact` at 0 makes every answer 0 — always start at 1.
- Using a plain `int` overflows around 13! — use `long long` and print it with `%lld`.
- Factorial of a negative number is undefined — guard against it.

**11. Speed (complexity)**
One multiply per number from 1 to N, so **O(n)** time and **O(1)** space.

**12. Interview tip** 🎯
Mention that factorials grow extremely fast, so the data type matters — say "I'd use `long long`" before they ask.

---

### Q4 — Count digits in a number

> Companies: TCS, Infosys, Wipro

**1. What is it asking?**
Count how many digits a whole number has.
Example: input 7456 has 4 digits, so output is 4. Input 9 has 1 digit.

**2. Real-life analogy** 💡
Imagine peeling one sticker off the right end of a number sticker-strip each time, and counting how many peels until the strip is empty. Each peel removes one digit.

**3. New ideas you'll meet here**
- **Integer division `/`** — dividing whole numbers and keeping only the whole part (`7456 / 10` is `745`, the last digit is dropped).
- **while-loop** — repeats as long as a condition is true; perfect when we don't know the count ahead of time.
- **Absolute value (abs)** — turning a negative number positive, so a minus sign isn't counted as a digit.
- **Counter** — a variable we bump by 1 each time we remove a digit.

**4. The plan (in human words)**
1. Read the number `n`.
2. If it's negative, make it positive (the sign isn't a digit).
3. Special case: if `n` is 0, that's still 1 digit.
4. Set a `count` to 0.
5. While `n` is bigger than 0: chop off the last digit using `n = n / 10`, and add 1 to `count`.
6. Print `count`.

**5. Diagram**

```mermaid
flowchart TD
    A["Start: read n"] --> B["make n positive"]
    B --> H{"n == 0 ?"}
    H -- yes --> I["count = 1"]
    H -- no --> C["count = 0"]
    C --> D{"n &gt; 0 ?"}
    D -- yes --> E["n = n divide by 10"]
    E --> F["count = count + 1"]
    F --> D
    D -- no --> G["print count"]
    I --> G
    G --> Z["End"]
```

A picture of chopping `7456` from the right (integer division by 10 each time):

```text
 start: 7456   count = 0
 /10 ->  745   count = 1   (dropped 6)
 /10 ->   74   count = 2   (dropped 5)
 /10 ->    7   count = 3   (dropped 4)
 /10 ->    0   count = 4   (dropped 7)
 stop: n is 0, answer = 4
```

**6. Build it step by step**

Read the number and handle the sign and the zero case.

```c
#include <stdio.h>
#include <stdlib.h>     // for abs()

int main(void) {
    int n;
    printf("Enter a number: ");
    scanf("%d", &n);

    n = abs(n);         // a minus sign is not a digit
    int count = (n == 0) ? 1 : 0;   // 0 has exactly one digit
    printf("after setup: n=%d count=%d\n", n, count);
    return 0;
}
```

For input `7456`:

```text
after setup: n=7456 count=0
```

Now add the chopping loop.

```c
    while (n > 0) {
        n = n / 10;     // drop the rightmost digit
        count++;        // we removed one digit, so count it
    }
    printf("Digits = %d\n", count);
```

State as the loop runs for 7456:

```text
n=745  count=1
n=74   count=2
n=7    count=3
n=0    count=4
Digits = 4
```

**7. Full program**

```c
#include <stdio.h>
#include <stdlib.h>     // abs() lives here

int main(void) {
    int n;
    printf("Enter a number: ");
    if (scanf("%d", &n) != 1) {
        printf("Invalid input.\n");
        return 0;
    }

    n = abs(n);                       // ignore any minus sign
    int count = (n == 0) ? 1 : 0;     // zero is one digit, otherwise start at 0

    while (n > 0) {
        n = n / 10;                   // integer division drops the last digit
        count++;                      // count the digit we just removed
    }

    printf("Number of digits = %d\n", count);
    return 0;
}
```

**8. Dry run** (example: n = 250)

| Step | n at start | n > 0 ? | n = n / 10 | count |
|------|-----------|---------|-----------|-------|
| setup | 250 | — | — | 0 |
| 1 | 250 | yes | 25 | 1 |
| 2 | 25 | yes | 2 | 2 |
| 3 | 2 | yes | 0 | 3 |
| check | 0 | no | — | 3 (print) |

**9. Sample input / output**

```text
Enter a number: 250
Number of digits = 3
```

**10. Watch out!** ⚠️
- Forgetting the `n == 0` case prints 0 digits for the input 0 — but 0 has 1 digit.
- Using `%` (remainder) when you mean `/` (division) leaves the number unchanged and loops forever.
- Not making the number positive counts wrong for negatives (and the minus sign is never a digit).

**11. Speed (complexity)**
Each pass removes one digit, and a number with d digits loops d times, so it's **O(number of digits)** time and **O(1)** space — very fast.

**12. Interview tip** 🎯
If they allow it, you can also count digits with a formula using `log10`, but the divide-by-10 loop is the safe, no-edge-case-surprise answer to state first.

---

## ✅ Recap

- A **for-loop** repeats a fixed number of times; a **while-loop** repeats until a condition stops being true.
- An **accumulator** builds an answer: start at 0 for sums, start at 1 for products.
- **`/`** (integer division) chops off the last digit; **`%`** (which you'll use more tomorrow) gives the remainder.
- Always handle **edge cases** (like 0 or negatives) and **initialise** every variable before using it.
- Trace your code by hand (a **dry run**) to catch off-by-one mistakes before you compile.

Next: [Day 2](../docs/day02.md) ➡️
