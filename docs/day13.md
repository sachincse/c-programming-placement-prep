# Day 13 — Arrays (part 1): a row of boxes

Welcome to Day 13! 🎉 Today we meet one of the most important tools in all of programming: the **array** — a neat row of boxes that holds many numbers at once. Instead of making 50 separate variables for 50 numbers, we make ONE array with 50 little boxes. This shows up in almost every coding interview, so getting comfy with it today will pay off again and again.

## 🎯 What you'll learn today

- What an **array** is (a row of numbered boxes that hold values)
- How to **read** many numbers into an array using a loop
- How to **print** every box in an array
- How to add up all the boxes (**sum**) and find the **average**
- How to find the **biggest** and **smallest** value
- How to **count** how many numbers are even and how many are odd
- The idea of an **index** (the box number), starting from **0**

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q49 | Input and display array | Amazon, Deloitte, Capgemini | (in this lesson) |
| Q50 | Find sum and average of array | Amazon, Deloitte, Capgemini | (in this lesson) |
| Q51 | Find largest and smallest element | TCS, Infosys, Wipro | (in this lesson) |
| Q52 | Count even and odd elements | TCS, Infosys, Wipro | (in this lesson) |

> Note: Day 13 has no separate `.c` file. The **Full program** inside each section below is the complete, compilable code. 😊

---

### Q49 — Input and display array

> Companies: Amazon, Deloitte, Capgemini

1. **What is it asking?**
We ask the user how many numbers they have (call it `n`), then we read those `n` numbers into a row of boxes (an **array**), and finally we print them all back out.
Example: input `n = 4` and numbers `10 20 30 40` -> output `10 20 30 40`.

2. **Real-life analogy** 💡
Think of an **egg carton** with numbered slots. You put one egg in each slot, and later you walk along the carton and call out what is in each slot. The array is the carton; each slot is a **box**; the slot number is the **index**.

3. **New ideas you'll meet here**
   - **Array** — a row of boxes that all hold the same kind of value (here, whole numbers). We declare it like `int a[100];`.
   - **Index** — the number of a box. The first box is index `0`, the next is `1`, and so on. So box number `i` is written `a[i]`.
   - **`#define MAX 100`** — a fixed name for a number; it sets the biggest size our array can ever be, so we never run off the end.
   - **for-loop** — a way to repeat a step a known number of times (once per box).
   - **`&a[i]` in scanf** — the `&` means "the address of this box," telling `scanf` where to put the number it reads.

4. **The plan (in human words)**
   1. Ask the user for `n` (how many numbers).
   2. Make sure `n` is sensible (between 1 and MAX) so we stay inside the boxes.
   3. Loop `i` from `0` to `n-1`; for each `i`, read one number into box `a[i]`.
   4. Loop `i` from `0` to `n-1` again; for each `i`, print box `a[i]`.

5. **Diagram**

```mermaid
flowchart TD
    A["Start"] --> B["Read n"]
    B --> C{"n between 1 and MAX ?"}
    C -- no --> Z["Print error and stop"]
    C -- yes --> D["Set i = 0"]
    D --> E{"i &lt; n ?"}
    E -- yes --> F["Read number into box a at i"]
    F --> G["i = i + 1"]
    G --> E
    E -- no --> H["Set i = 0 again"]
    H --> I{"i &lt; n ?"}
    I -- yes --> J["Print box a at i"]
    J --> K["i = i + 1"]
    K --> I
    I -- no --> L["Stop"]
```

Here is what the row of boxes looks like for `10 20 30 40`. The top row is the **index** (box number), the bottom row is the **value** inside:

```text
index:   0     1     2     3
       +-----+-----+-----+-----+
value: | 10  | 20  | 30  | 40  |
       +-----+-----+-----+-----+
        a[0]  a[1]  a[2]  a[3]
```

6. **Build it step by step**

Step A — read the size `n` and check it is safe:

```c
#include <stdio.h>
#define MAX 100          // the biggest array we allow

int main(void) {
    int a[MAX];          // our row of boxes
    int n;               // how many boxes we will actually use

    printf("How many numbers? ");
    scanf("%d", &n);     // & means "put the value at n's address"

    if (n < 1 || n > MAX) {           // guard: stay inside the boxes
        printf("Please enter 1 to %d numbers.\n", MAX);
        return 0;
    }
    return 0;
}
```

If the user types `4`, then `n` is `4` and we keep going. If they type `200`, we print the error and stop.

```text
How many numbers? 4
(n is now 4, which is fine, so we continue)
```

Step B — read the numbers into the boxes with a loop:

```c
    // Read n numbers, one into each box from a[0] to a[n-1]
    for (int i = 0; i < n; i++) {
        printf("Enter number %d: ", i + 1);  // i+1 is friendlier for humans
        scanf("%d", &a[i]);                  // store this number in box i
    }
```

After the user types `10 20 30 40`, the boxes hold:

```text
a[0]=10  a[1]=20  a[2]=30  a[3]=40
```

Step C — print every box with another loop:

```c
    printf("The array is: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", a[i]);   // print box i, then a space
    }
    printf("\n");
```

```text
The array is: 10 20 30 40
```

7. **Full program**

```c
#include <stdio.h>
#define MAX 100          // the largest array size we allow

int main(void) {
    int a[MAX];          // a row of MAX boxes (we use only the first n)
    int n;               // how many numbers the user has

    printf("How many numbers? ");
    if (scanf("%d", &n) != 1) {        // check the read worked
        printf("That was not a number.\n");
        return 0;
    }

    if (n < 1 || n > MAX) {            // keep inside the array bounds
        printf("Please enter 1 to %d numbers.\n", MAX);
        return 0;
    }

    // Step 1: read the numbers into the boxes
    for (int i = 0; i < n; i++) {
        printf("Enter number %d: ", i + 1);
        scanf("%d", &a[i]);            // store into box i
    }

    // Step 2: print all the boxes
    printf("The array is: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");

    return 0;
}
```

8. **Dry run** (example: `n = 4`, numbers `10 20 30 40`)

| Step | i | Action | Array state | Output |
|------|---|--------|-------------|--------|
| 1 | - | read n | n = 4 | - |
| 2 | 0 | read a[0] | a = [10] | - |
| 3 | 1 | read a[1] | a = [10,20] | - |
| 4 | 2 | read a[2] | a = [10,20,30] | - |
| 5 | 3 | read a[3] | a = [10,20,30,40] | - |
| 6 | 0..3 | print loop | unchanged | `The array is: 10 20 30 40` |

9. **Sample input / output**

```text
How many numbers? 4
Enter number 1: 10
Enter number 2: 20
Enter number 3: 30
Enter number 4: 40
The array is: 10 20 30 40
```

10. **Watch out!** ⚠️
- Arrays start at index **0**, not 1. The last valid index is `n-1`. Going to `a[n]` is **out of bounds** (a bug).
- Don't forget the `&` in `scanf("%d", &a[i])`. Without it, the program likely crashes.
- Always check `n` is between 1 and MAX before using it, or you may write outside the boxes.

11. **Speed (complexity)**
We look at each box once to read it, and once to print it. That's `n + n = 2n` steps — in plain words, **fast**: time is **O(n)**. We use one array of size MAX, so space is **O(n)** for the data we store.

12. **Interview tip** 🎯
Say out loud: "I loop from `0` to `n-1`, because array indexes start at 0." Interviewers love hearing the off-by-one boundary stated clearly.

---

### Q50 — Find sum and average of array

> Companies: Amazon, Deloitte, Capgemini

1. **What is it asking?**
Read `n` numbers into an array, add them all together (the **sum**), then divide by `n` to get the **average** (the typical middle value).
Example: numbers `10 20 30 40` -> sum `100`, average `25.0`.

2. **Real-life analogy** 💡
Imagine emptying everyone's piggy banks into one big jar (that's the **sum**), then sharing the jar equally among all the kids (that's the **average**).

3. **New ideas you'll meet here**
   - **Accumulator** — a variable that starts at `0` and keeps adding things up, like a running total on a calculator.
   - **`long` / `long long`** — a bigger box for whole numbers, used so the sum does not overflow if numbers are large. (Today `long` is plenty.)
   - **`double`** — a number that can have decimals, like `25.5`. We need it because an average is often not a whole number.
   - **Type cast `(double)`** — temporarily treating a whole number as a decimal number so the division keeps its fractional part.

4. **The plan (in human words)**
   1. Read `n` and then read the `n` numbers into the array (just like Q49).
   2. Set a total `sum = 0`.
   3. Loop over every box and do `sum = sum + a[i]`.
   4. Compute `average = sum / n`, using decimals so we don't lose the fraction.
   5. Print the sum and the average.

5. **Diagram**

```mermaid
flowchart TD
    A["Start"] --> B["Read n and the n numbers"]
    B --> C["Set sum = 0"]
    C --> D["Set i = 0"]
    D --> E{"i &lt; n ?"}
    E -- yes --> F["sum = sum + a at i"]
    F --> G["i = i + 1"]
    G --> E
    E -- no --> H["average = sum divided by n as decimal"]
    H --> I["Print sum and average"]
    I --> J["Stop"]
```

```text
index:   0     1     2     3
       +-----+-----+-----+-----+
value: | 10  | 20  | 30  | 40  |
       +-----+-----+-----+-----+
sum builds up:  10 -> 30 -> 60 -> 100
```

6. **Build it step by step**

Step A — set up the accumulator and walk the boxes:

```c
    long sum = 0;                 // running total starts empty (zero)
    for (int i = 0; i < n; i++) {
        sum = sum + a[i];         // add this box to the total
    }
```

For `10 20 30 40` the total grows: `0 -> 10 -> 30 -> 60 -> 100`.

```text
sum = 100
```

Step B — turn the sum into an average with decimals:

```c
    // (double)sum makes the division keep decimals.
    // Without the cast, 100 / 4 would be fine, but 10 / 3 would lose the fraction.
    double average = (double) sum / n;
```

```text
average = 100 / 4 = 25.000000
```

Step C — print nicely (two decimal places):

```c
    printf("Sum = %ld\n", sum);          // %ld prints a long
    printf("Average = %.2f\n", average); // %.2f prints 2 decimal places
```

```text
Sum = 100
Average = 25.00
```

7. **Full program**

```c
#include <stdio.h>
#define MAX 100

int main(void) {
    int a[MAX];
    int n;

    printf("How many numbers? ");
    if (scanf("%d", &n) != 1) {
        printf("That was not a number.\n");
        return 0;
    }
    if (n < 1 || n > MAX) {
        printf("Please enter 1 to %d numbers.\n", MAX);
        return 0;
    }

    // Read the numbers into the boxes
    for (int i = 0; i < n; i++) {
        printf("Enter number %d: ", i + 1);
        scanf("%d", &a[i]);
    }

    // Add every box into a running total
    long sum = 0;
    for (int i = 0; i < n; i++) {
        sum = sum + a[i];
    }

    // Divide using decimals so the fraction is kept
    double average = (double) sum / n;

    printf("Sum = %ld\n", sum);
    printf("Average = %.2f\n", average);

    return 0;
}
```

8. **Dry run** (example: `10 20 30 40`)

| Step | i | a[i] | sum after step | Note |
|------|---|------|----------------|------|
| start | - | - | 0 | accumulator empty |
| 1 | 0 | 10 | 10 | 0 + 10 |
| 2 | 1 | 20 | 30 | 10 + 20 |
| 3 | 2 | 30 | 60 | 30 + 30 |
| 4 | 3 | 40 | 100 | 60 + 40 |
| 5 | - | - | 100 | average = 100/4 = 25.00 |

9. **Sample input / output**

```text
How many numbers? 4
Enter number 1: 10
Enter number 2: 20
Enter number 3: 30
Enter number 4: 40
Sum = 100
Average = 25.00
```

10. **Watch out!** ⚠️
- **Integer division trap:** `sum / n` with both whole numbers throws away decimals (so `10 / 3` gives `3`, not `3.33`). Use `(double) sum / n`.
- Always start `sum` at `0`. An uninitialised total holds garbage.
- Don't divide by `n` if `n` could be `0` — that's division by zero. Our bounds check (`n >= 1`) protects us.

11. **Speed (complexity)**
One pass adds every box once -> **O(n)** time, which is **fast**. We only keep a couple of extra variables, so extra space is **O(1)** (constant) beyond the array itself.

12. **Interview tip** 🎯
Mention the cast: "I cast to `double` before dividing so the average keeps its decimals." That one line catches a very common bug.

---

### Q51 — Find largest and smallest element

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
Read `n` numbers, then find the **biggest** (largest) value and the **smallest** value among them.
Example: numbers `25 4 70 18` -> largest `70`, smallest `4`.

2. **Real-life analogy** 💡
Line up your friends by height. Walk down the line once, remembering the **tallest** person you have seen so far and the **shortest** person so far. By the end of the line, you know both. 🧍

3. **New ideas you'll meet here**
   - **"so far" variable** — a memory of the best answer up to this point; we update it whenever we find something better.
   - **Initialise from the first element** — we start `largest` and `smallest` as `a[0]`, the only safe starting guess.
   - **Comparison `>` and `<`** — checking if one number is bigger or smaller than another.
   - **Start the loop at index 1** — because index `0` was already used as our first guess.

4. **The plan (in human words)**
   1. Read `n` and the `n` numbers (same as before).
   2. Set `largest = a[0]` and `smallest = a[0]` (the first box is our first guess).
   3. Loop `i` from `1` to `n-1`:
      - If `a[i]` is bigger than `largest`, update `largest`.
      - If `a[i]` is smaller than `smallest`, update `smallest`.
   4. Print `largest` and `smallest`.

5. **Diagram**

```mermaid
flowchart TD
    A["Start"] --> B["Read n and the numbers"]
    B --> C["largest = a at 0 and smallest = a at 0"]
    C --> D["Set i = 1"]
    D --> E{"i &lt; n ?"}
    E -- no --> I["Print largest and smallest"]
    E -- yes --> F{"a at i greater than largest ?"}
    F -- yes --> G["largest = a at i"]
    F -- no --> H{"a at i less than smallest ?"}
    G --> H
    H -- yes --> J["smallest = a at i"]
    H -- no --> K["i = i + 1"]
    J --> K
    K --> E
    I --> Z["Stop"]
```

```text
index:    0    1    2    3
        +----+----+----+----+
value:  | 25 |  4 | 70 | 18 |
        +----+----+----+----+
start guess: largest=25, smallest=25 (from a[0])
```

6. **Build it step by step**

Step A — make the first box our first guess:

```c
    int largest = a[0];    // best-so-far for biggest
    int smallest = a[0];   // best-so-far for smallest
```

```text
largest = 25, smallest = 25
```

Step B — walk the rest of the boxes and update when we beat the record:

```c
    for (int i = 1; i < n; i++) {   // start at 1: box 0 is already used
        if (a[i] > largest) {
            largest = a[i];         // found a new biggest
        }
        if (a[i] < smallest) {
            smallest = a[i];        // found a new smallest
        }
    }
```

Watch the records change for `25 4 70 18`:

```text
i=1 (4):   largest=25, smallest=4    (4 < 25, so smallest updates)
i=2 (70):  largest=70, smallest=4    (70 > 25, so largest updates)
i=3 (18):  largest=70, smallest=4    (no change)
```

Step C — print the results:

```c
    printf("Largest = %d\n", largest);
    printf("Smallest = %d\n", smallest);
```

```text
Largest = 70
Smallest = 4
```

7. **Full program**

```c
#include <stdio.h>
#define MAX 100

int main(void) {
    int a[MAX];
    int n;

    printf("How many numbers? ");
    if (scanf("%d", &n) != 1) {
        printf("That was not a number.\n");
        return 0;
    }
    if (n < 1 || n > MAX) {
        printf("Please enter 1 to %d numbers.\n", MAX);
        return 0;
    }

    for (int i = 0; i < n; i++) {
        printf("Enter number %d: ", i + 1);
        scanf("%d", &a[i]);
    }

    // Use the first box as our first guess for both
    int largest = a[0];
    int smallest = a[0];

    // Compare every other box against the records so far
    for (int i = 1; i < n; i++) {
        if (a[i] > largest) {
            largest = a[i];
        }
        if (a[i] < smallest) {
            smallest = a[i];
        }
    }

    printf("Largest = %d\n", largest);
    printf("Smallest = %d\n", smallest);

    return 0;
}
```

8. **Dry run** (example: `25 4 70 18`)

| Step | i | a[i] | largest | smallest | Note |
|------|---|------|---------|----------|------|
| start | - | - | 25 | 25 | both = a[0] |
| 1 | 1 | 4 | 25 | 4 | 4 < 25 -> smallest = 4 |
| 2 | 2 | 70 | 70 | 4 | 70 > 25 -> largest = 70 |
| 3 | 3 | 18 | 70 | 4 | no change |
| end | - | - | 70 | 4 | print results |

9. **Sample input / output**

```text
How many numbers? 4
Enter number 1: 25
Enter number 2: 4
Enter number 3: 70
Enter number 4: 18
Largest = 70
Smallest = 4
```

10. **Watch out!** ⚠️
- Do **not** start `largest = 0`. If all numbers are negative (like `-5 -2 -9`), `0` would wrongly look biggest. Always start from `a[0]`.
- Start the comparison loop at index `1`, not `0` — box `0` is already the first guess.
- Use two separate `if` checks (not `else if`) so both records can be examined each step.

11. **Speed (complexity)**
One walk through the array, doing two cheap checks per box -> **O(n)** time, **fast**. Extra space is just two variables -> **O(1)**.

12. **Interview tip** 🎯
Always say: "I initialise max and min from `a[0]`, not from 0, so negatives work." That single sentence shows you know the classic edge case.

---

### Q52 — Count even and odd elements

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
Read `n` numbers, then count how many are **even** (divisible by 2) and how many are **odd** (not divisible by 2).
Example: numbers `10 7 4 3 6` -> even count `3` (10, 4, 6), odd count `2` (7, 3).

2. **Real-life analogy** 💡
Sorting socks into two baskets: one basket for "pairs we can split evenly" (even) and one for "leftover single" (odd). You go through the pile once, dropping each sock into the right basket. 🧦

3. **New ideas you'll meet here**
   - **Modulo `%`** — the **remainder** after dividing. `10 % 2` is `0`; `7 % 2` is `1`. (Read `%` as "mod".)
   - **Even test** — a number is even when `number mod 2` equals `0`; otherwise it is odd.
   - **Two counters** — two separate accumulators, `even` and `odd`, both starting at `0`.
   - **Negative numbers and `%`** — in C, `(-4) % 2` is still `0`, so even/odd works for negatives too.

4. **The plan (in human words)**
   1. Read `n` and the `n` numbers.
   2. Set `even = 0` and `odd = 0`.
   3. Loop over every box:
      - If `a[i] mod 2 == 0`, add one to `even`.
      - Otherwise add one to `odd`.
   4. Print both counts.

5. **Diagram**

```mermaid
flowchart TD
    A["Start"] --> B["Read n and the numbers"]
    B --> C["even = 0 and odd = 0"]
    C --> D["Set i = 0"]
    D --> E{"i &lt; n ?"}
    E -- no --> I["Print even and odd counts"]
    E -- yes --> F{"a at i mod 2 equals 0 ?"}
    F -- yes --> G["even = even + 1"]
    F -- no --> H["odd = odd + 1"]
    G --> K["i = i + 1"]
    H --> K
    K --> E
    I --> Z["Stop"]
```

```text
index:   0    1    2    3    4
       +----+----+----+----+----+
value: | 10 |  7 |  4 |  3 |  6 |
       +----+----+----+----+----+
even?   yes  no   yes  no   yes   -> even=3, odd=2
```

6. **Build it step by step**

Step A — set up two counters:

```c
    int even = 0;   // how many even numbers
    int odd = 0;    // how many odd numbers
```

```text
even = 0, odd = 0
```

Step B — classify each box using modulo:

```c
    for (int i = 0; i < n; i++) {
        if (a[i] % 2 == 0) {   // remainder 0 means even
            even = even + 1;
        } else {               // any other remainder means odd
            odd = odd + 1;
        }
    }
```

Watch the counters for `10 7 4 3 6`:

```text
10 -> even=1
 7 -> odd=1
 4 -> even=2
 3 -> odd=2
 6 -> even=3
```

Step C — print the totals:

```c
    printf("Even count = %d\n", even);
    printf("Odd count = %d\n", odd);
```

```text
Even count = 3
Odd count = 2
```

7. **Full program**

```c
#include <stdio.h>
#define MAX 100

int main(void) {
    int a[MAX];
    int n;

    printf("How many numbers? ");
    if (scanf("%d", &n) != 1) {
        printf("That was not a number.\n");
        return 0;
    }
    if (n < 1 || n > MAX) {
        printf("Please enter 1 to %d numbers.\n", MAX);
        return 0;
    }

    for (int i = 0; i < n; i++) {
        printf("Enter number %d: ", i + 1);
        scanf("%d", &a[i]);
    }

    int even = 0;   // counter for even numbers
    int odd = 0;    // counter for odd numbers

    for (int i = 0; i < n; i++) {
        if (a[i] % 2 == 0) {   // remainder 0 -> even
            even = even + 1;
        } else {               // otherwise -> odd
            odd = odd + 1;
        }
    }

    printf("Even count = %d\n", even);
    printf("Odd count = %d\n", odd);

    return 0;
}
```

8. **Dry run** (example: `10 7 4 3 6`)

| Step | i | a[i] | a[i] mod 2 | even | odd |
|------|---|------|-----------|------|-----|
| start | - | - | - | 0 | 0 |
| 1 | 0 | 10 | 0 | 1 | 0 |
| 2 | 1 | 7 | 1 | 1 | 1 |
| 3 | 2 | 4 | 0 | 2 | 1 |
| 4 | 3 | 3 | 1 | 2 | 2 |
| 5 | 4 | 6 | 0 | 3 | 2 |

9. **Sample input / output**

```text
How many numbers? 5
Enter number 1: 10
Enter number 2: 7
Enter number 3: 4
Enter number 4: 3
Enter number 5: 6
Even count = 3
Odd count = 2
```

10. **Watch out!** ⚠️
- Use `==` (compare) not `=` (assign) inside the `if`. Writing `if (a[i] % 2 = 0)` is a bug and won't compile.
- Don't test `a[i] % 2 == 1` to find odd numbers — for negative inputs the remainder can be `-1`, so that test can miss them. Prefer the `else` branch, or test `a[i] % 2 != 0`.
- Both counters must start at `0`.

11. **Speed (complexity)**
One pass, one cheap check per box -> **O(n)** time, **fast**. Two counter variables -> **O(1)** extra space.

12. **Interview tip** 🎯
Say "even means `x % 2 == 0`, and I treat everything else as odd via `else` — that handles negatives safely." Clean and bug-proof.

---

## ✅ Recap

- An **array** is a row of numbered boxes; the box number is the **index**, and indexes start at **0** (last is `n-1`).
- Read input with a `for` loop and `scanf("%d", &a[i])`; print with another loop.
- **Sum** uses an accumulator starting at `0`; **average** needs `(double)` so decimals survive the division.
- **Largest/smallest**: start both from `a[0]`, then update as you walk the rest — never start max at `0`.
- **Even/odd**: use `% 2` (the remainder); `== 0` means even, `else` means odd (safe for negatives).
- Every program today does a single walk through the data, so they are all **fast — O(n)**.

Next: [Day 14](../docs/day14.md) ➡️
