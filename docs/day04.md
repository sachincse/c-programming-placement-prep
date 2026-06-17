# Day 4 — Fibonacci and Armstrong numbers

Welcome to Day 4! 🎉 Today we play with two famous "number puzzles" that interviewers absolutely love: **Fibonacci** (a list of numbers that grow by adding the last two) and **Armstrong** (special numbers that rebuild themselves from their own digits). These show up in almost every TCS / Infosys / Wipro written round, so getting comfortable with them today is real points in your pocket.

## 🎯 What you'll learn today

- **for-loop** — a way to repeat steps a fixed number of times.
- **while-loop** — repeating steps *as long as* some condition is true.
- **variable** — a labelled box that holds one value.
- **swap / shift** — moving values between boxes to "slide forward".
- **modulo `%`** — the *remainder* operator (what is left over after division).
- **integer division `/`** — division that throws away the leftover decimal.
- **nested loop** — a loop living inside another loop.
- **counting digits** — figuring out how many digits a number has.
- **`pow` from `math.h`** — a helper that raises a number to a power.
- How to **trace** (dry run) a loop by hand — the skill that wins interviews.

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q13 | Generate Fibonacci series | TCS, Infosys, Wipro | (in this lesson) |
| Q14 | Find nth Fibonacci term | TCS, Infosys, Wipro | (in this lesson) |
| Q15 | Check Armstrong number | TCS, Infosys, Wipro | (in this lesson) |
| Q16 | Print Armstrong numbers in a range | TCS, Infosys, Wipro | (in this lesson) |

> 💬 *Note:* Day 4 has no separate `.c` file — the **Full program** inside each section below is the complete, ready-to-compile code. Copy it into a file like `fib.c` and run `gcc -std=c11 -Wall -Wextra fib.c -lm -o fib`.

---

### Q13 — Generate Fibonacci series

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
   Print the first `n` numbers of the Fibonacci series. The series starts with `0` and `1`, and every next number is the **sum of the two numbers before it**.
   Example: input `n = 7` → output `0 1 1 2 3 5 8`.

2. **Real-life analogy** 💡
   Imagine rabbits 🐇. Each month the number of rabbit pairs you have is last month's pairs *plus* the month before that's pairs. You only ever look at the **two most recent months** to know today's count.

3. **New ideas you'll meet here**
   - **variable** — a named box that stores a number, like `first = 0`.
   - **for-loop** — a counter that runs a block a set number of times (here, `n` times).
   - **shifting / sliding** — after printing a number, we slide the "window" forward: the old second becomes the new first.
   - **temporary variable** — an extra box (`next`) to hold a value while we move things around, so nothing gets overwritten by accident.

4. **The plan (in human words)**
   1. Read how many terms the user wants, call it `n`.
   2. Start with two boxes: `first = 0` and `second = 1`.
   3. Repeat `n` times: print `first`, compute `next = first + second`, then slide forward (`first = second`, `second = next`).
   4. Stop after `n` prints.

5. **Diagram**

```mermaid
flowchart TD
    A["read n"] --> B["first = 0, second = 1, i = 0"]
    B --> C{"i &lt; n ?"}
    C -- yes --> D["print first"]
    D --> E["next = first + second"]
    E --> F["first = second, second = next"]
    F --> G["i = i + 1"]
    G --> C
    C -- no --> H["stop"]
```

Here is how the two boxes slide forward each round (the arrow shows the value moving):

```text
round 1:  first=0  second=1     print 0
round 2:  first=1  second=1     print 1   (0+1=1 came in)
round 3:  first=1  second=2     print 1
round 4:  first=2  second=3     print 2
          \_______/
           old second becomes new first
```

6. **Build it step by step**

Step A — just set up the two starting boxes and print them mentally.

```c
#include <stdio.h>

int main(void) {
    int n = 7;            // how many terms we want
    int first = 0;        // the very first Fibonacci number
    int second = 1;       // the second Fibonacci number
    printf("%d %d ", first, second); // shows the seeds
    return 0;
}
```

```text
0 1 
```

Step B — add a loop that slides the window and prints each term.

```c
#include <stdio.h>

int main(void) {
    int n = 7;
    int first = 0, second = 1;
    for (int i = 0; i < n; i++) {   // run exactly n times
        printf("%d ", first);       // print the current first
        int next = first + second;  // the upcoming number
        first = second;             // slide: second moves into first
        second = next;              // slide: next moves into second
    }
    return 0;
}
```

```text
0 1 1 2 3 5 8 
```

That is exactly 7 numbers — perfect!

7. **Full program**

```c
#include <stdio.h>

int main(void) {
    int n;
    printf("How many Fibonacci terms? ");
    if (scanf("%d", &n) != 1) {     // make sure we actually read a number
        printf("Invalid input.\n");
        return 0;
    }
    if (n <= 0) {                   // nothing to print for zero or negative
        printf("Please enter a positive number.\n");
        return 0;
    }

    int first = 0, second = 1;      // the two starting seeds
    printf("Fibonacci series: ");
    for (int i = 0; i < n; i++) {   // repeat n times, once per term
        printf("%d ", first);       // print the current term
        int next = first + second;  // sum of the last two
        first = second;             // slide the window forward
        second = next;
    }
    printf("\n");
    return 0;
}
```

8. **Dry run** (for `n = 5`)

| Step (i) | first | second | prints | next = first+second |
|----------|-------|--------|--------|---------------------|
| 0 | 0 | 1 | 0 | 1 |
| 1 | 1 | 1 | 1 | 2 |
| 2 | 1 | 2 | 1 | 3 |
| 3 | 2 | 3 | 2 | 5 |
| 4 | 3 | 5 | 3 | 8 |

Output collected: `0 1 1 2 3`.

9. **Sample input / output**

```text
How many Fibonacci terms? 7
Fibonacci series: 0 1 1 2 3 5 8 
```

10. **Watch out!** ⚠️
   - Don't overwrite `first` *before* you compute `next` — that's why we use the temporary `next` box.
   - Some textbooks count the series starting from `1 1` instead of `0 1`. Always confirm which start the question wants.
   - For large `n` (around 47+), `int` overflows — the numbers wrap into garbage. Use `long long` for bigger series.

11. **Speed (complexity)**
   We do one bit of work per term, and we print `n` terms, so the time is **O(n)** — grows in a straight line with `n`. We only ever keep three boxes (`first`, `second`, `next`), so memory is **O(1)** — constant, no matter how big `n` is.

12. **Interview tip** 🎯
   Say out loud "I keep only the last two numbers and slide forward" — that one sentence proves you understand the O(1)-space trick instead of storing the whole array.

---

### Q14 — Find nth Fibonacci term

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
   Instead of printing the whole list, give back **only the one number** at position `n` in the series.
   Example (counting positions as 1, 2, 3, ...): input `n = 7` → output `8`, because the series is `0(1st) 1(2nd) 1(3rd) 2(4th) 3(5th) 5(6th) 8(7th)`.

2. **Real-life analogy** 💡
   It's like climbing a staircase 🪜 where each step's height equals the sum of the two steps below. You don't care about the whole staircase — you just want to know how high the **7th step** is.

3. **New ideas you'll meet here**
   - **counting positions** — deciding whether the 1st term is `0` or `1` (this question uses position 1 = `0`).
   - **early return for small cases** — handling tiny inputs (`n = 1`, `n = 2`) directly because the loop hasn't built up enough numbers yet.
   - **reusing the slide trick** — same sliding idea as Q13, but we keep going until we reach position `n` instead of printing.

4. **The plan (in human words)**
   1. Read `n` (the position we want).
   2. If `n == 1`, the answer is `0`. If `n == 2`, the answer is `1`.
   3. Otherwise, start with `first = 0`, `second = 1`, and slide forward `n - 2` more times.
   4. After the loop, `second` holds the nth term — return it.

5. **Diagram**

```mermaid
flowchart TD
    A["read n"] --> B{"n == 1 ?"}
    B -- yes --> Z1["answer = 0"]
    B -- no --> C{"n == 2 ?"}
    C -- yes --> Z2["answer = 1"]
    C -- no --> D["first = 0, second = 1, i = 3"]
    D --> E{"i &lt;= n ?"}
    E -- yes --> F["next = first + second"]
    F --> G["first = second, second = next"]
    G --> H["i = i + 1"]
    H --> E
    E -- no --> Z3["answer = second"]
```

Position-by-value picture (1-based positions on top):

```text
position:  1   2   3   4   5   6   7
value:     0   1   1   2   3   5   8
                                   ^
                              answer for n=7
```

6. **Build it step by step**

Step A — handle the two tiny cases first.

```c
#include <stdio.h>

int main(void) {
    int n = 7;
    if (n == 1) { printf("%d\n", 0); return 0; }  // 1st term is 0
    if (n == 2) { printf("%d\n", 1); return 0; }  // 2nd term is 1
    return 0;
}
```

```text
(nothing prints for n=7 yet — we still need the loop)
```

Step B — add the slide loop for `n >= 3`.

```c
#include <stdio.h>

int main(void) {
    int n = 7;
    int first = 0, second = 1;
    for (int i = 3; i <= n; i++) {  // we already "have" positions 1 and 2
        int next = first + second;  // build the next term
        first = second;             // slide forward
        second = next;
    }
    printf("%d\n", second);         // second now holds the nth term
    return 0;
}
```

```text
8
```

7. **Full program**

```c
#include <stdio.h>

int main(void) {
    int n;
    printf("Which Fibonacci position (1-based)? ");
    if (scanf("%d", &n) != 1 || n <= 0) {   // reject bad / non-positive input
        printf("Please enter a positive number.\n");
        return 0;
    }

    if (n == 1) {                  // tiny case: 1st term is 0
        printf("Term %d = 0\n", n);
        return 0;
    }
    if (n == 2) {                  // tiny case: 2nd term is 1
        printf("Term %d = 1\n", n);
        return 0;
    }

    int first = 0, second = 1;     // seeds for positions 1 and 2
    for (int i = 3; i <= n; i++) { // build up to position n
        int next = first + second; // the next term
        first = second;            // slide the window forward
        second = next;
    }
    printf("Term %d = %d\n", n, second); // second holds the answer
    return 0;
}
```

8. **Dry run** (for `n = 6`)

| Step (i) | first | second | next = first+second |
|----------|-------|--------|---------------------|
| start | 0 | 1 | — |
| 3 | 1 | 1 | 1 |
| 4 | 1 | 2 | 2 |
| 5 | 2 | 3 | 3 |
| 6 | 3 | 5 | 5 |

After the loop `second = 5`, so the 6th term is `5`. ✅

9. **Sample input / output**

```text
Which Fibonacci position (1-based)? 7
Term 7 = 8
```

10. **Watch out!** ⚠️
   - The biggest trap is **off-by-one**: starting the loop at `i = 3` and ending at `i <= n` is what makes the count line up. Trace it by hand once to trust it.
   - Don't forget the `n == 1` and `n == 2` shortcuts — without them the loop gives a wrong answer for small `n`.
   - Confirm with the interviewer whether positions are 1-based (1st = 0) or 0-based (0th = 0); it shifts every answer by one.

11. **Speed (complexity)**
   We loop about `n` times doing tiny work each time, so time is **O(n)**. We keep only three boxes, so space is **O(1)** — constant.

12. **Interview tip** 🎯
   Mention that you avoided recursion on purpose: naive recursive Fibonacci is **O(2^n)** (painfully slow), while this loop is a clean O(n).

---

### Q15 — Check Armstrong number

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
   An **Armstrong number** equals the sum of each of its digits raised to the power of *how many digits it has*. Tell whether a given number is Armstrong.
   Example: `153` has 3 digits, and `1^3 + 5^3 + 3^3 = 1 + 125 + 27 = 153`. ✅ So `153` is Armstrong. But `154` → `1 + 125 + 64 = 190 ≠ 154`, so not Armstrong.

2. **Real-life analogy** 💡
   Think of a number that can **rebuild itself from its own pieces** 🧩 — like a Lego model where, if you take its bricks (digits) and apply the same rule to each, you get the exact same model back.

3. **New ideas you'll meet here**
   - **modulo `%`** — `number % 10` gives the *last digit* (the remainder after dividing by 10).
   - **integer division `/`** — `number / 10` chops off the last digit (decimals are thrown away).
   - **counting digits** — first we measure how many digits the number has, because that's the power we raise each digit to.
   - **`pow` from `math.h`** — `pow(d, p)` computes `d` raised to the power `p`; needs `#include <math.h>` and linking with `-lm`.
   - **rounding `pow`** — `pow` returns a decimal (`double`), so we add `0.5` and cast to `int` (or use `round`) to avoid tiny errors like `124.9999`.

4. **The plan (in human words)**
   1. Read the number `num`. Keep a copy `original` because we'll destroy `num` while peeling digits.
   2. First pass: count how many digits `num` has → call it `digits`.
   3. Second pass: peel digits one by one, raise each to the power `digits`, and add to a running `sum`.
   4. If `sum == original`, it's Armstrong; otherwise it isn't.

5. **Diagram**

```mermaid
flowchart TD
    A["read num, save original"] --> B["count digits of num"]
    B --> C["restore num = original, sum = 0"]
    C --> D{"num &gt; 0 ?"}
    D -- yes --> E["d = num mod 10"]
    E --> F["sum = sum + d to the power digits"]
    F --> G["num = num divide by 10"]
    G --> D
    D -- no --> H{"sum == original ?"}
    H -- yes --> I["Armstrong"]
    H -- no --> J["Not Armstrong"]
```

Peeling the digits of `153` from the right (one box per loop step):

```text
num:     153 ->  15  ->  1  ->  0  (stop)
last d:    3       5      1
power:    3^3     5^3    1^3
add:       27 +  125  +   1   = 153  == original  ->  Armstrong
```

6. **Build it step by step**

Step A — count the digits of the number.

```c
#include <stdio.h>

int main(void) {
    int original = 153;
    int num = original;
    int digits = 0;
    while (num > 0) {     // each loop removes one digit
        digits++;         // so each loop counts one digit
        num /= 10;        // chop off the last digit
    }
    printf("digits = %d\n", digits);
    return 0;
}
```

```text
digits = 3
```

Step B — peel digits again and sum each one raised to `digits`.

```c
#include <stdio.h>
#include <math.h>           // needed for pow

int main(void) {
    int original = 153;
    int digits = 3;          // we found this above
    int num = original;      // restore the value to peel again
    int sum = 0;
    while (num > 0) {
        int d = num % 10;                  // last digit
        sum += (int)(pow(d, digits) + 0.5);// d^digits, rounded safely
        num /= 10;                         // chop last digit
    }
    printf("sum = %d\n", sum);
    return 0;
}
```

```text
sum = 153
```

Since `sum (153) == original (153)`, it's Armstrong. ✅

7. **Full program**

```c
#include <stdio.h>
#include <math.h>   // for pow()

int main(void) {
    int original;
    printf("Enter a number: ");
    if (scanf("%d", &original) != 1 || original < 0) { // guard bad input
        printf("Please enter a non-negative number.\n");
        return 0;
    }

    /* Pass 1: count how many digits the number has. */
    int num = original;
    int digits = 0;
    if (num == 0) {
        digits = 1;             // the number 0 still has one digit
    }
    while (num > 0) {
        digits++;               // one more digit found
        num /= 10;              // drop the last digit
    }

    /* Pass 2: add each digit raised to the power 'digits'. */
    num = original;             // restore so we can peel again
    int sum = 0;
    while (num > 0) {
        int d = num % 10;                       // grab the last digit
        sum += (int)(pow(d, digits) + 0.5);     // d^digits, +0.5 rounds safely
        num /= 10;                              // chop the last digit
    }

    /* Decide and report. */
    if (sum == original) {
        printf("%d is an Armstrong number.\n", original);
    } else {
        printf("%d is NOT an Armstrong number.\n", original);
    }
    return 0;
}
```

8. **Dry run** (for `original = 153`, `digits = 3`)

| Step | num | d = num % 10 | d^3 | sum so far | num after / 10 |
|------|-----|--------------|-----|-----------|----------------|
| 1 | 153 | 3 | 27 | 27 | 15 |
| 2 | 15 | 5 | 125 | 152 | 1 |
| 3 | 1 | 1 | 1 | 153 | 0 |

Loop stops (`num = 0`). `sum = 153 == original` → Armstrong. ✅

9. **Sample input / output**

```text
Enter a number: 153
153 is an Armstrong number.
```

```text
Enter a number: 154
154 is NOT an Armstrong number.
```

10. **Watch out!** ⚠️
   - You must **count digits first**, then peel — using the wrong power is the #1 mistake here.
   - `pow` returns a `double`; comparing decimals directly can fail, so round with `(int)(pow(...) + 0.5)` (or use `round` from `math.h`).
   - Remember to **link the math library**: compile with `-lm`, else you get an "undefined reference to pow" error.
   - Save the `original` value before peeling — the loop destroys `num`.

11. **Speed (complexity)**
   The number of digits `d` is tiny (a 9-digit `int` has at most 10 digits), and we make two passes over the digits, so time is **O(d)** — basically instant. Space is **O(1)** — just a few boxes.

12. **Interview tip** 🎯
   If you want to avoid `pow` (and the `-lm` flag), multiply in a loop: `term *= d` `digits` times. Interviewers love seeing you sidestep floating-point entirely.

---

### Q16 — Print Armstrong numbers in a range

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
   Given two numbers `low` and `high`, print **every Armstrong number** between them (inclusive).
   Example: input `low = 100`, `high = 999` → output `153 370 371 407`.

2. **Real-life analogy** 💡
   Imagine walking down a street 🚶 checking every house number from 100 to 999, and writing down only the houses that pass a special test. You visit them all, but keep only the winners.

3. **New ideas you'll meet here**
   - **nested loop** — an *outer* loop walks through each number in the range, and an *inner* loop checks the digits of that one number. A loop inside a loop.
   - **reusing logic as a check** — we run the same "is it Armstrong?" test from Q15 once per number.
   - **inclusive range** — the loop uses `i <= high` so the last number is also checked.
   - **fresh variables each round** — `sum` and `digits` must reset to `0` for *every* new number, or leftovers from the previous number corrupt the answer.

4. **The plan (in human words)**
   1. Read `low` and `high`.
   2. Outer loop: for each number `i` from `low` to `high`...
   3. Count `i`'s digits, then sum each digit raised to that many digits (the Q15 logic).
   4. If the sum equals `i`, print `i`.
   5. After the outer loop finishes, we've checked the whole range.

5. **Diagram**

```mermaid
flowchart TD
    A["read low and high"] --> B["i = low"]
    B --> C{"i &lt;= high ?"}
    C -- yes --> D["count digits of i, set sum = 0"]
    D --> E["peel digits, add each to the power digits into sum"]
    E --> F{"sum == i ?"}
    F -- yes --> G["print i"]
    F -- no --> H["skip i"]
    G --> I["i = i + 1"]
    H --> I
    I --> C
    C -- no --> J["stop"]
```

How the two loops nest (outer picks a number, inner checks its digits):

```text
outer i = 100 -> inner peels 1,0,0 -> sum 1   -> no
outer i = 153 -> inner peels 3,5,1 -> sum 153 -> YES, print
outer i = 154 -> inner peels 4,5,1 -> sum 190 -> no
   ...
[outer loop walks 100..999, inner loop runs once per i]
```

6. **Build it step by step**

Step A — write the outer loop that just visits each number.

```c
#include <stdio.h>

int main(void) {
    int low = 100, high = 999;
    for (int i = low; i <= high; i++) {  // visit every number in range
        // (we'll test each i here)
    }
    printf("done visiting %d..%d\n", low, high);
    return 0;
}
```

```text
done visiting 100..999
```

Step B — drop the Q15 Armstrong check inside the loop and print winners.

```c
#include <stdio.h>
#include <math.h>

int main(void) {
    int low = 100, high = 999;
    for (int i = low; i <= high; i++) {
        int num = i, digits = 0;
        while (num > 0) { digits++; num /= 10; }  // count digits of i
        num = i;
        int sum = 0;                              // reset for THIS i
        while (num > 0) {
            int d = num % 10;
            sum += (int)(pow(d, digits) + 0.5);   // d^digits
            num /= 10;
        }
        if (sum == i) printf("%d ", i);           // a winner!
    }
    printf("\n");
    return 0;
}
```

```text
153 370 371 407 
```

7. **Full program**

```c
#include <stdio.h>
#include <math.h>   // for pow()

int main(void) {
    int low, high;
    printf("Enter the range (low high): ");
    if (scanf("%d %d", &low, &high) != 2) {  // need two numbers
        printf("Invalid input.\n");
        return 0;
    }
    if (low > high) {                        // swap if user gave them backwards
        int t = low; low = high; high = t;
    }
    if (low < 0) low = 0;                     // Armstrong numbers are non-negative

    printf("Armstrong numbers in [%d, %d]: ", low, high);
    /* Outer loop: check every number in the range. */
    for (int i = low; i <= high; i++) {
        /* Count digits of the current number i. */
        int num = i;
        int digits = 0;
        if (num == 0) digits = 1;            // 0 has one digit
        while (num > 0) {
            digits++;
            num /= 10;
        }

        /* Sum each digit raised to the power 'digits'. */
        num = i;
        int sum = 0;
        while (num > 0) {
            int d = num % 10;                    // last digit
            sum += (int)(pow(d, digits) + 0.5);  // d^digits, rounded
            num /= 10;                           // chop last digit
        }

        if (sum == i) {                      // i rebuilt itself -> Armstrong
            printf("%d ", i);
        }
    }
    printf("\n");
    return 0;
}
```

8. **Dry run** (a few sample numbers in range `1..400`)

| i | digits | sum of digit^digits | sum == i ? | printed? |
|---|--------|---------------------|------------|----------|
| 5 | 1 | 5^1 = 5 | yes | 5 |
| 100 | 3 | 1+0+0 = 1 | no | — |
| 153 | 3 | 27+125+1 = 153 | yes | 153 |
| 370 | 3 | 27+343+0 = 370 | yes | 370 |
| 371 | 3 | 27+343+1 = 371 | yes | 371 |

(Single-digit numbers like `5` are Armstrong because `5^1 = 5`.)

9. **Sample input / output**

```text
Enter the range (low high): 100 999
Armstrong numbers in [100, 999]: 153 370 371 407 
```

```text
Enter the range (low high): 1 200
Armstrong numbers in [1, 200]: 1 2 3 4 5 6 7 8 9 153 
```

10. **Watch out!** ⚠️
   - **Reset `sum` and `digits` to 0 inside the outer loop** for every new `i` — forgetting this is the classic bug that makes everything fail.
   - Use `i <= high` (not `<`) so the upper bound is included.
   - Handle a reversed range (`low > high`) by swapping, or the loop never runs.
   - Don't forget `-lm` when compiling because of `pow`.

11. **Speed (complexity)**
   The outer loop runs across the range (call its size `R = high - low + 1`), and for each number we touch its `d` digits twice. So time is roughly **O(R × d)** — for typical ranges this is very fast. Space stays **O(1)**.

12. **Interview tip** 🎯
   Point out that this is a clean example of a **nested loop**: outer = "which number", inner = "check its digits". Naming the two roles out loud shows you understand loop structure.

---

## ✅ Recap

- **Fibonacci** = each number is the sum of the two before it; keep only the **last two** values and **slide forward** — that's O(n) time, O(1) space.
- **nth term** needs careful **off-by-one** handling: special-case positions 1 and 2, then loop.
- **Armstrong** = number equals the sum of its digits each raised to the **digit-count** power. Always **count digits first**, then peel with `% 10` and `/ 10`.
- **Range version** is just the Armstrong check wrapped in an **outer loop** — and you must **reset your sums** for every number.
- Remember to link the math library with **`-lm`** whenever you use `pow`.

Next: [Day 5](../docs/day05.md) ➡️
