# Day 2 — Pulling a number apart digit by digit (% 10 and / 10)

Welcome back! 👋 Today we learn one tiny magic trick that powers a HUGE number of interview questions: how to take a whole number like `1234` and pull out its digits one at a time. Once you know this trick, you can add digits, reverse numbers, multiply digits, and even check for palindromes — all of which TCS, Infosys, and Wipro love to ask.

## 🎯 What you'll learn today

- **The last-digit trick (`% 10`)** — the leftover after dividing by 10 is always the last digit.
- **The chop-off trick (`/ 10`)** — dividing a whole number by 10 throws away the last digit.
- **`while` loop** — a way to repeat steps until a number runs out of digits.
- **Building a number digit by digit** — `rev = rev * 10 + digit`.
- **Running totals** — keeping a `sum` or `product` that grows as we go.
- **Comparing two numbers** — to decide if something is a palindrome.

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q5 | Find sum of digits of a number | TCS, Infosys, Wipro | (in this lesson) |
| Q6 | Reverse a number | TCS, Infosys, Wipro | (in this lesson) |
| Q7 | Find product of digits | TCS, Infosys, Wipro | (in this lesson) |
| Q8 | Check whether a number is palindrome | TCS, Infosys, Wipro | (in this lesson) |

> 💡 **The two magic operators (remember these all day):**
> - `number % 10` gives you the **last digit**. (`%` is called **modulo** — it means "the remainder after dividing".) Example: `1234 % 10` is `4`.
> - `number / 10` **chops off** the last digit (integer division throws away the fraction). Example: `1234 / 10` is `123`.
>
> So if you keep doing `% 10` (grab last digit) then `/ 10` (drop last digit) inside a loop, you can walk through every digit. That's today's whole secret. 🔑

---

### Q5 — Find sum of digits of a number

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
We get one whole number and we must add up all of its digits to get a single total.
Example: input `1234` -> output `10` (because `1 + 2 + 3 + 4 = 10`).

2. **Real-life analogy** 💡
Imagine a string of beads with numbers on them. You pull off the last bead, write its number on a notepad and add it to your total, then pull off the next bead — until no beads are left. The total on your notepad is the answer.

3. **New ideas you'll meet here**
- **Modulo `%`** — gives the remainder after division; `n % 10` is the last digit of `n`.
- **Integer division `/`** — between two whole numbers it drops any fraction; `n / 10` removes the last digit.
- **`while` loop** — repeats a block of steps as long as a condition stays true (here, while there are still digits left).
- **Accumulator variable** — a box called `sum` that starts at 0 and keeps growing as we add each digit.

4. **The plan (in human words)**
1. Read the number `n` from the user.
2. Make a box `sum` and set it to `0`.
3. While `n` is greater than `0`, do these steps:
   1. Take the last digit with `n % 10`.
   2. Add that digit to `sum`.
   3. Chop off the last digit with `n = n / 10`.
4. When `n` becomes `0`, the loop stops and `sum` holds the answer. Print it.

5. **Diagram**

```mermaid
flowchart TD
    A["Start. Read n. sum = 0"] --> B{"n &gt; 0 ?"}
    B -- yes --> C["digit = n mod 10"]
    C --> D["sum = sum + digit"]
    D --> E["n = n divide by 10"]
    E --> B
    B -- no --> F["Print sum"]
    F --> G["End"]
```

Here is how the number shrinks while `sum` grows, for `n = 1234`:

```text
step 0:  n = 1234   sum = 0
step 1:  n = 123    sum = 4      (took digit 4)
step 2:  n = 12     sum = 7      (took digit 3)
step 3:  n = 1      sum = 9      (took digit 2)
step 4:  n = 0      sum = 10     (took digit 1)  -> loop stops
```

6. **Build it step by step**

First, just read the number and set up our accumulator box.

```c
#include <stdio.h>

int main(void) {
    int n;                       // the number the user gives us
    printf("Enter a number: ");
    scanf("%d", &n);             // %d means "read a whole number"

    int sum = 0;                 // our running total starts empty
    printf("sum starts at %d\n", sum);
    return 0;
}
```

State for input `1234`:

```text
n = 1234, sum = 0
```

Now add the loop that pulls digits off and adds them. (We work on a copy so we don't lose `n` for printing later.)

```c
    int temp = n;                // a copy so the original n stays safe
    while (temp > 0) {           // keep going while digits remain
        int digit = temp % 10;   // last digit
        sum = sum + digit;       // add it to our total
        temp = temp / 10;        // drop the last digit
    }
```

Output trace for `1234`:

```text
digit 4 -> sum 4
digit 3 -> sum 7
digit 2 -> sum 9
digit 1 -> sum 10
```

7. **Full program**

```c
#include <stdio.h>

int main(void) {
    int n;
    printf("Enter a number: ");
    scanf("%d", &n);

    // Work with the absolute value so negative numbers behave nicely.
    int temp = (n < 0) ? -n : n;   // if n is negative, flip its sign
    int sum = 0;                   // accumulator: starts empty

    while (temp > 0) {             // while there are still digits
        int digit = temp % 10;     // grab the last digit
        sum = sum + digit;         // add it to the running total
        temp = temp / 10;          // chop off that last digit
    }

    printf("Sum of digits = %d\n", sum);
    return 0;
}
```

8. **Dry run** (for input `1234`)

| Step | temp | digit (temp % 10) | sum | Output |
|------|------|-------------------|-----|--------|
| start | 1234 | – | 0 | |
| 1 | 1234 -> 123 | 4 | 4 | |
| 2 | 123 -> 12 | 3 | 7 | |
| 3 | 12 -> 1 | 2 | 9 | |
| 4 | 1 -> 0 | 1 | 10 | |
| end | 0 | – | 10 | `Sum of digits = 10` |

9. **Sample input / output**

```text
Enter a number: 1234
Sum of digits = 10
```

10. **Watch out!** ⚠️
- Don't forget to set `sum = 0` before the loop. An uninitialised box holds garbage.
- Use `temp = temp / 10` (with a slash), not `temp % 10`, to shrink the number. Mixing them up gives an infinite loop.
- If you loop on the real `n` you lose its value; loop on a copy if you still need the original.

11. **Speed (complexity)**
We do one round of the loop per digit. A number with `d` digits takes `d` rounds, so it's very fast — **O(d)** time (often written O(log n) because digit count grows slowly). We use just a few boxes, so **O(1)** space.

12. **Interview tip** 🎯
Say out loud: "I peel the last digit with `% 10` and drop it with `/ 10` in a `while` loop." That one sentence tells the interviewer you understand the core pattern.

---

### Q6 — Reverse a number

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
Take a number and flip its digits front-to-back to make a new number.
Example: input `1234` -> output `4321`.

2. **Real-life analogy** 💡
Picture a stack of plates with numbers. You take plates off the top one by one and place each onto a NEW empty stack. The new stack ends up in reverse order — last plate becomes first.

3. **New ideas you'll meet here**
- **Modulo `%`** — again gives us the last digit (`n % 10`).
- **Integer division `/`** — again drops the last digit (`n / 10`).
- **Building a number** — the key new idea: `rev = rev * 10 + digit` shifts everything left by one place and slots the new digit on the right.
- **`while` loop** — repeats until every digit has been moved over.

4. **The plan (in human words)**
1. Read the number `n`.
2. Make a box `rev` and set it to `0` (the empty reversed number).
3. While `n > 0`:
   1. Get the last digit: `digit = n % 10`.
   2. Push `rev` one place to the left and add the digit: `rev = rev * 10 + digit`.
   3. Chop off the last digit: `n = n / 10`.
4. When `n` is `0`, `rev` holds the reversed number. Print it.

5. **Diagram**

```mermaid
flowchart TD
    A["Start. Read n. rev = 0"] --> B{"n &gt; 0 ?"}
    B -- yes --> C["digit = n mod 10"]
    C --> D["rev = rev times 10 plus digit"]
    D --> E["n = n divide by 10"]
    E --> B
    B -- no --> F["Print rev"]
    F --> G["End"]
```

How `rev` is built up for `n = 1234`:

```text
start:   n = 1234   rev = 0
take 4:  rev = 0*10 + 4   = 4        n = 123
take 3:  rev = 4*10 + 3   = 43       n = 12
take 2:  rev = 43*10 + 2  = 432      n = 1
take 1:  rev = 432*10 + 1 = 4321     n = 0   -> stop
```

6. **Build it step by step**

Start with the reversed-number box set to zero.

```c
#include <stdio.h>

int main(void) {
    int n;
    printf("Enter a number: ");
    scanf("%d", &n);

    int rev = 0;                 // the reversed number, built up from nothing
    printf("rev starts at %d\n", rev);
    return 0;
}
```

State for `1234`:

```text
n = 1234, rev = 0
```

Now the loop that pulls each digit and stacks it onto `rev`.

```c
    int temp = n;                // copy so we can keep the original
    while (temp > 0) {
        int digit = temp % 10;   // last digit
        rev = rev * 10 + digit;  // shift rev left, drop digit on the right
        temp = temp / 10;        // remove the digit we just used
    }
```

Trace for `1234`:

```text
rev: 0 -> 4 -> 43 -> 432 -> 4321
```

7. **Full program**

```c
#include <stdio.h>

int main(void) {
    int n;
    printf("Enter a number: ");
    scanf("%d", &n);

    int sign = (n < 0) ? -1 : 1; // remember if it was negative
    int temp = n * sign;         // make it positive for the maths
    int rev = 0;                 // reversed number, starts empty

    while (temp > 0) {
        int digit = temp % 10;       // grab last digit
        rev = rev * 10 + digit;      // append it onto rev
        temp = temp / 10;            // chop last digit off
    }

    rev = rev * sign;            // put the minus sign back if needed
    printf("Reversed number = %d\n", rev);
    return 0;
}
```

8. **Dry run** (for input `1234`)

| Step | temp | digit | rev = rev*10 + digit | Output |
|------|------|-------|----------------------|--------|
| start | 1234 | – | 0 | |
| 1 | 1234 -> 123 | 4 | 0*10+4 = 4 | |
| 2 | 123 -> 12 | 3 | 4*10+3 = 43 | |
| 3 | 12 -> 1 | 2 | 43*10+2 = 432 | |
| 4 | 1 -> 0 | 1 | 432*10+1 = 4321 | |
| end | 0 | – | 4321 | `Reversed number = 4321` |

9. **Sample input / output**

```text
Enter a number: 1234
Reversed number = 4321
```

10. **Watch out!** ⚠️
- The line `rev = rev * 10 + digit` must be in that exact order — multiply first, then add.
- Numbers ending in zero lose that zero (e.g. `120` reverses to `21`); that's correct, because `021` is just `21`.
- Very big numbers can overflow an `int`. For interviews, mention you could use `long long` if the reversed value might be huge.

11. **Speed (complexity)**
One loop round per digit, so **O(d)** time (about O(log n)). Only a couple of boxes, so **O(1)** space.

12. **Interview tip** 🎯
The line `rev = rev * 10 + digit` is the single most reused pattern in number problems — memorise it and explain that `* 10` "makes room" for the new digit.

---

### Q7 — Find product of digits

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
Multiply all the digits of a number together to get one result.
Example: input `234` -> output `24` (because `2 * 3 * 4 = 24`).

2. **Real-life analogy** 💡
It's like folding a paper repeatedly: you start with size 1, and each digit you meet stretches the running answer by multiplying. One step at a time, the total grows.

3. **New ideas you'll meet here**
- **Modulo `%`** — grabs the last digit (`n % 10`).
- **Integer division `/`** — removes the last digit (`n / 10`).
- **Product accumulator** — a box `product` that starts at `1` (not 0!) and gets multiplied by each digit.
- **`while` loop** — repeats once per digit.

4. **The plan (in human words)**
1. Read the number `n`.
2. Make a box `product` and set it to `1`. (Starting at 1 because anything times 1 is itself; starting at 0 would make everything 0.)
3. While `n > 0`:
   1. Get the last digit: `digit = n % 10`.
   2. Multiply it into the running total: `product = product * digit`.
   3. Chop off the last digit: `n = n / 10`.
4. When `n` is `0`, `product` is the answer. Print it.

5. **Diagram**

```mermaid
flowchart TD
    A["Start. Read n. product = 1"] --> B{"n &gt; 0 ?"}
    B -- yes --> C["digit = n mod 10"]
    C --> D["product = product times digit"]
    D --> E["n = n divide by 10"]
    E --> B
    B -- no --> F["Print product"]
    F --> G["End"]
```

How `product` grows for `n = 234`:

```text
start:   n = 234   product = 1
take 4:  product = 1 * 4  = 4     n = 23
take 3:  product = 4 * 3  = 12    n = 2
take 2:  product = 12 * 2 = 24    n = 0   -> stop
```

6. **Build it step by step**

Set the product box to 1 first — this is the part beginners get wrong most often.

```c
#include <stdio.h>

int main(void) {
    int n;
    printf("Enter a number: ");
    scanf("%d", &n);

    int product = 1;             // MUST start at 1, not 0
    printf("product starts at %d\n", product);
    return 0;
}
```

State for `234`:

```text
n = 234, product = 1
```

Now multiply each digit into the running product.

```c
    int temp = n;                // copy so original stays intact
    while (temp > 0) {
        int digit = temp % 10;       // last digit
        product = product * digit;   // multiply it into the total
        temp = temp / 10;            // drop the last digit
    }
```

Trace for `234`:

```text
product: 1 -> 4 -> 12 -> 24
```

7. **Full program**

```c
#include <stdio.h>

int main(void) {
    int n;
    printf("Enter a number: ");
    scanf("%d", &n);

    int temp = (n < 0) ? -n : n;  // use the positive version of n
    int product = 1;              // identity for multiplication

    if (temp == 0) {              // special case: the number is exactly 0
        product = 0;              // the single digit 0 means product 0
    }

    while (temp > 0) {
        int digit = temp % 10;        // grab last digit
        product = product * digit;    // multiply into running total
        temp = temp / 10;             // chop off that digit
    }

    printf("Product of digits = %d\n", product);
    return 0;
}
```

8. **Dry run** (for input `234`)

| Step | temp | digit | product = product*digit | Output |
|------|------|-------|-------------------------|--------|
| start | 234 | – | 1 | |
| 1 | 234 -> 23 | 4 | 1*4 = 4 | |
| 2 | 23 -> 2 | 3 | 4*3 = 12 | |
| 3 | 2 -> 0 | 2 | 12*2 = 24 | |
| end | 0 | – | 24 | `Product of digits = 24` |

9. **Sample input / output**

```text
Enter a number: 234
Product of digits = 24
```

10. **Watch out!** ⚠️
- Start `product` at **1**, never 0 — starting at 0 makes the answer always 0.
- If any digit is `0`, the whole product becomes `0` (that's mathematically correct, e.g. `205` -> `0`).
- Handle the input `0` as a separate case, since the `while (temp > 0)` loop never runs for it.

11. **Speed (complexity)**
One multiply per digit, so **O(d)** time (about O(log n)). A few boxes only, so **O(1)** space.

12. **Interview tip** 🎯
Mention the two gotchas before they ask: "I start the product at 1, and a single 0 digit zeroes the whole thing." It shows you think about edge cases.

---

### Q8 — Check whether a number is palindrome

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
A **palindrome** is something that reads the same forwards and backwards. We must say YES or NO for a number.
Example: input `121` -> output `Palindrome` (121 reversed is still 121). Input `123` -> output `Not a palindrome` (123 reversed is 321).

2. **Real-life analogy** 💡
Hold a word up to a mirror. If the mirror image looks exactly the same as the original (like "MOM"), it's a palindrome. We do the same with a number by comparing it to its reflection.

3. **New ideas you'll meet here**
- **Reverse a number** — we reuse Q6's trick `rev = rev * 10 + digit` to build the reflection.
- **Keeping the original** — we save the starting number in a separate box so we can compare against it at the end.
- **Comparison `==`** — checks if two numbers are equal (note: two equals signs, not one).
- **`if / else`** — chooses between the two messages based on the comparison.

4. **The plan (in human words)**
1. Read the number `n`.
2. Save a copy in `original` so we don't lose it.
3. Build the reversed number `rev` using the Q6 loop on a working copy.
4. Compare: if `rev == original`, print "Palindrome", otherwise print "Not a palindrome".

5. **Diagram**

```mermaid
flowchart TD
    A["Start. Read n. original = n. rev = 0"] --> B{"temp &gt; 0 ?"}
    B -- yes --> C["digit = temp mod 10"]
    C --> D["rev = rev times 10 plus digit"]
    D --> E["temp = temp divide by 10"]
    E --> B
    B -- no --> F{"rev equals original ?"}
    F -- yes --> G["Print Palindrome"]
    F -- no --> H["Print Not a palindrome"]
    G --> I["End"]
    H --> I["End"]
```

Comparing original vs reversed for `n = 121`:

```text
original:  1 2 1
reversed:  1 2 1
            ^ same digits in same places -> Palindrome
```

6. **Build it step by step**

Read the number and keep a safe copy of the original.

```c
#include <stdio.h>

int main(void) {
    int n;
    printf("Enter a number: ");
    scanf("%d", &n);

    int original = n;            // remember the starting value
    int rev = 0;                 // we'll build the reflection here
    printf("saved original = %d\n", original);
    return 0;
}
```

State for `121`:

```text
n = 121, original = 121, rev = 0
```

Now reverse it (same loop as Q6), working on a copy called `temp`.

```c
    int temp = n;
    while (temp > 0) {
        int digit = temp % 10;
        rev = rev * 10 + digit;  // build reversed number
        temp = temp / 10;
    }
```

After the loop for `121`:

```text
rev = 121
```

Finally, compare and decide.

```c
    if (rev == original) {       // == means "is equal to"
        printf("Palindrome\n");
    } else {
        printf("Not a palindrome\n");
    }
```

Output for `121`:

```text
Palindrome
```

7. **Full program**

```c
#include <stdio.h>

int main(void) {
    int n;
    printf("Enter a number: ");
    scanf("%d", &n);

    int original = n;            // keep the original to compare later
    int temp = n;                // working copy we will shrink
    int rev = 0;                 // reversed number, built from zero

    while (temp > 0) {
        int digit = temp % 10;       // last digit
        rev = rev * 10 + digit;      // append it onto rev
        temp = temp / 10;            // chop off that digit
    }

    // Compare the reflection with the original number.
    if (rev == original) {
        printf("Palindrome\n");
    } else {
        printf("Not a palindrome\n");
    }
    return 0;
}
```

8. **Dry run** (for input `121`)

| Step | temp | digit | rev | Note |
|------|------|-------|-----|------|
| start | 121 | – | 0 | original = 121 |
| 1 | 121 -> 12 | 1 | 0*10+1 = 1 | |
| 2 | 12 -> 1 | 2 | 1*10+2 = 12 | |
| 3 | 1 -> 0 | 1 | 12*10+1 = 121 | |
| compare | 0 | – | 121 | rev == original -> `Palindrome` |

9. **Sample input / output**

```text
Enter a number: 121
Palindrome
```

```text
Enter a number: 123
Not a palindrome
```

10. **Watch out!** ⚠️
- Use `==` (two equals signs) to compare. A single `=` would assign instead of compare and break the logic.
- Save the original BEFORE the loop — the loop destroys `temp`, and if you reverse `n` itself you have nothing left to compare.
- Single-digit numbers (like `7`) are palindromes — the code handles this correctly since reverse of `7` is `7`.

11. **Speed (complexity)**
We reverse the number once (one round per digit) and do a single comparison, so **O(d)** time (about O(log n)). Only a few boxes, so **O(1)** space.

12. **Interview tip** 🎯
Say: "Palindrome check = reverse the number, then compare with the original." It reuses Q6, which shows the interviewer you spot patterns instead of memorising each problem separately.

---

## ✅ Recap

- `n % 10` gives the **last digit**; `n / 10` **chops off** the last digit. These two are the heart of every problem today. 🔑
- A `while` loop that does "grab digit, use it, chop it" walks through every digit of a number.
- **Sum** uses an accumulator starting at `0`; **product** uses one starting at `1`.
- **Reverse** is built with `rev = rev * 10 + digit`.
- **Palindrome** = reverse the number and compare it to the saved original with `==`.

Next: [Day 3](../docs/day03.md) ➡️
