# Day 6 — Number systems & bits (binary)

Welcome to Day 6! 🎉 Today we learn the secret language that computers actually speak: **binary** (only 0s and 1s). We'll turn normal numbers into binary and back, count the special "on" switches inside a number, and even build our own power button to do `x^n` by hand. These show up *a lot* in TCS, Infosys, and Wipro tests, so let's make them feel easy.

## 🎯 What you'll learn today
- What a **number system** is (a way to write numbers using a set of symbols).
- **Binary** — writing numbers using only `0` and `1`.
- The **modulo** (`%`) and **integer division** (`/`) tricks for breaking numbers apart.
- **Bitwise operators** (`&`, `>>`) — tools that look at the tiny on/off switches inside a number.
- Using an **array** to store digits and printing them in the right order.
- Building **repeated multiplication** with a loop to compute powers.

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q21 | Convert decimal to binary | TCS, Infosys, Wipro | (in this lesson) |
| Q22 | Convert binary to decimal | TCS, Infosys, Wipro | (in this lesson) |
| Q23 | Count set bits in a number | TCS, Infosys, Wipro | (in this lesson) |
| Q24 | Find x^n without pow() | TCS, Infosys, Wipro | (in this lesson) |

> Note: Day 6 has no separate `.c` file. The **Full program** inside each section below is the complete, ready-to-compile code. 😊

---

### Q21 — Convert decimal to binary

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
We get a normal everyday number (called **decimal** — the numbers 0–9 we use daily) and we must rewrite it using only `0` and `1`. Example: input `13` -> output `1101`.

2. **Real-life analogy** 💡
Imagine a row of light switches, each worth a doubling value (1, 2, 4, 8, ...). You pick which switches to flip ON so the values add up to your number. The ON/OFF pattern *is* the binary number.

3. **New ideas you'll meet here**
- **Decimal:** the normal counting system with ten symbols, 0 through 9.
- **Binary:** a counting system with only two symbols, 0 and 1.
- **Modulo `%`:** gives the *remainder* after dividing, e.g. `13 % 2` is `1` (the leftover).
- **Integer division `/`:** in C, dividing two whole numbers throws away the fraction, e.g. `13 / 2` is `6`.
- **Array:** a row of labelled boxes that hold many values under one name, like `bits[0]`, `bits[1]`.
- **Index:** the box number inside an array, starting at `0`.
- **while-loop:** repeat steps as long as a condition stays true.

4. **The plan (in human words)**
1. Read the number `n`.
2. Special case: if `n` is `0`, the answer is just `0`.
3. While `n` is bigger than `0`: take `n % 2` (the remainder, a 0 or 1) and store it in an array.
4. Then shrink `n` by doing `n = n / 2`.
5. The remainders come out **backwards** (last digit first), so print the array from the **end** to the **start**.

5. **Diagram**

```mermaid
flowchart TD
    A["read n"] --> B{"n equals 0 ?"}
    B -- yes --> C["print 0 and stop"]
    B -- no --> D{"n greater than 0 ?"}
    D -- yes --> E["store n mod 2 in array"]
    E --> F["n becomes n divide by 2"]
    F --> D
    D -- no --> G["print array from end to start"]
```

Here is what the array looks like for `n = 13` after the loop (remainders stored in order collected):

```text
index:   0   1   2   3
value:   1   0   1   1
                       ^ last stored (most significant)
print order: index 3, 2, 1, 0  ->  1 1 0 1
```

6. **Build it step by step**

Step A — read the number and handle the zero case:

```c
#include <stdio.h>

int main(void) {
    int n;
    printf("Enter a number: ");
    scanf("%d", &n);          // read the decimal number

    if (n == 0) {             // zero is special: its binary is just 0
        printf("0\n");
        return 0;
    }
    return 0;
}
```

State for input `5`: `n = 5`, it is not zero, so we continue (no output yet).

```text
n = 5  -> not zero, move on
```

Step B — collect the remainders into an array:

```c
    int bits[32];             // 32 boxes is plenty for an int
    int count = 0;            // how many bits we have stored so far

    while (n > 0) {
        bits[count] = n % 2;  // remainder is 0 or 1 -> one binary digit
        count = count + 1;    // move to the next box
        n = n / 2;            // shrink n toward zero
    }
```

State for input `5`:

```text
start: n = 5
n%2=1 -> bits[0]=1, n=2
n%2=0 -> bits[1]=0, n=1
n%2=1 -> bits[2]=1, n=0   (loop stops)
count = 3
```

Step C — print the boxes backwards:

```c
    for (int i = count - 1; i >= 0; i--) {
        printf("%d", bits[i]);   // most significant bit first
    }
    printf("\n");
```

Output for input `5`:

```text
101
```

7. **Full program**

```c
#include <stdio.h>

/* Convert a non-negative decimal number to its binary form.
   We grab remainders (n % 2) which are the binary digits,
   but they come out reversed, so we store them and print backwards. */
int main(void) {
    int n;
    printf("Enter a number: ");
    if (scanf("%d", &n) != 1) {   // make sure we actually read a number
        printf("Invalid input\n");
        return 0;
    }

    if (n < 0) {                  // keep it simple: only non-negative here
        printf("Please enter a non-negative number\n");
        return 0;
    }

    if (n == 0) {                 // zero has no remainders, handle it directly
        printf("0\n");
        return 0;
    }

    int bits[32];                 // an int needs at most 31-ish bits
    int count = 0;

    while (n > 0) {
        bits[count] = n % 2;      // remainder = one binary digit (0 or 1)
        count = count + 1;        // next storage box
        n = n / 2;                // chop off the digit we just used
    }

    for (int i = count - 1; i >= 0; i--) {  // print from last box to first
        printf("%d", bits[i]);
    }
    printf("\n");

    return 0;
}
```

8. **Dry run** (input `n = 13`)

| Step | n before | n % 2 (stored) | count | n after (n / 2) |
|------|----------|----------------|-------|-----------------|
| 1 | 13 | 1 -> bits[0] | 1 | 6 |
| 2 | 6 | 0 -> bits[1] | 2 | 3 |
| 3 | 3 | 1 -> bits[2] | 3 | 1 |
| 4 | 1 | 1 -> bits[3] | 4 | 0 (stop) |
| print | — | bits[3..0] = 1,1,0,1 | — | output `1101` |

9. **Sample input / output**

```text
Enter a number: 13
1101
```

10. **Watch out!** ⚠️
- Forgetting the `n == 0` case prints **nothing** (the loop never runs).
- Printing the array forward gives the **reversed** wrong answer (`1011` instead of `1101`).
- Using `%` on a **negative** number behaves oddly in C, so we guard against negatives.
- Make the array big enough (32 boxes) so you never write past the end.

11. **Speed (complexity)**
We cut `n` in half every loop, so we do about as many steps as there are binary digits — that's very fast, **O(log n)** time. The array uses a fixed small amount of memory, **O(log n)** space.

12. **Interview tip** 🎯
Say it out loud: "Repeatedly take `n % 2`, then `n /= 2`, and reverse the collected bits."

---

### Q22 — Convert binary to decimal

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
We get a binary number (only `0`s and `1`s) and must turn it back into a normal decimal number. Example: input `1101` -> output `13`.

2. **Real-life analogy** 💡
Each binary digit sits in a slot worth a doubling value: ...8, 4, 2, 1 (right to left). Read the pattern and add up the slot values that have a `1`. It's like counting coins of value 1, 2, 4, 8.

3. **New ideas you'll meet here**
- **Place value:** each position is worth double the one to its right (1, 2, 4, 8, ...).
- **Reading input as a number:** we'll read the binary as a plain integer like `1101` and peel digits off it.
- **Building a result with a running total:** keep a variable `decimal` and grow it digit by digit.
- **The doubling trick:** `decimal = decimal * 2 + digit` neatly adds each new digit in the correct place.
- **Most significant first:** if we process digits left to right, the doubling trick handles place value for us.

4. **The plan (in human words)**
1. Read the binary number as an integer, e.g. `1101`.
2. Start with `decimal = 0`.
3. Peel digits from the **left**: for each digit, do `decimal = decimal * 2 + digit`.
4. To peel from the left without a string, we process from the highest digit; the simple way is to read each digit and shift. We'll go digit by digit using division by 10.
5. After all digits are used, `decimal` holds the answer.

> We process the digits the easy way: pull the **last** decimal digit with `% 10`, but to keep place value correct we instead build using powers of 2 as we go from the right. Below we use the clean left-to-right doubling method by first reading into an array of digits.

5. **Diagram**

```mermaid
flowchart TD
    A["read binary as integer"] --> B["decimal = 0"]
    B --> C{"any digit left ?"}
    C -- yes --> D["take next digit from left"]
    D --> E["decimal = decimal times 2 plus digit"]
    E --> C
    C -- no --> F["print decimal"]
```

Digits of `1101` stored left to right:

```text
index:   0   1   2   3
digit:   1   1   0   1
process left to right with doubling:
  start 0
  *2+1 = 1
  *2+1 = 3
  *2+0 = 6
  *2+1 = 13
```

6. **Build it step by step**

Step A — read the binary number and split it into digits (left to right):

```c
#include <stdio.h>

int main(void) {
    long long bin;                 // hold a longish binary like 1010110
    printf("Enter a binary number: ");
    scanf("%lld", &bin);

    int digits[64];                // store each 0/1 digit
    int count = 0;

    /* Peel from the RIGHT with % 10, so digits come out reversed. */
    if (bin == 0) {                // handle a lone zero
        digits[count] = 0;
        count = 1;
    }
    while (bin > 0) {
        digits[count] = (int)(bin % 10);  // last digit (0 or 1)
        count = count + 1;
        bin = bin / 10;                   // drop that digit
    }
    return 0;
}
```

State for input `101`:

```text
bin=101 -> digits[0]=1, bin=10
bin=10  -> digits[1]=0, bin=1
bin=1   -> digits[2]=1, bin=0
count=3   (digits stored reversed: 1,0,1 -> represents 101 left-to-right as index2,1,0)
```

Step B — apply the doubling trick going left to right (from highest stored index down):

```c
    int decimal = 0;
    for (int i = count - 1; i >= 0; i--) {  // highest digit first
        decimal = decimal * 2 + digits[i];  // shift left in binary, add digit
    }
    printf("%d\n", decimal);
```

Output for input `101`:

```text
5
```

7. **Full program**

```c
#include <stdio.h>

/* Convert a binary number (typed as a normal integer of 0s and 1s)
   into its decimal value using the doubling trick:
   decimal = decimal * 2 + nextDigit, processed most-significant first. */
int main(void) {
    long long bin;
    printf("Enter a binary number: ");
    if (scanf("%lld", &bin) != 1 || bin < 0) {  // basic input safety
        printf("Invalid input\n");
        return 0;
    }

    int digits[64];     // plenty of room for binary digits
    int count = 0;

    if (bin == 0) {     // a single 0 is binary 0 -> decimal 0
        digits[count] = 0;
        count = 1;
    }

    while (bin > 0) {
        int d = (int)(bin % 10);   // peel the rightmost digit
        if (d != 0 && d != 1) {    // make sure it is really binary
            printf("Not a valid binary number\n");
            return 0;
        }
        digits[count] = d;
        count = count + 1;
        bin = bin / 10;            // remove that digit
    }

    int decimal = 0;
    for (int i = count - 1; i >= 0; i--) {  // most significant digit first
        decimal = decimal * 2 + digits[i];  // doubling trick keeps place value
    }

    printf("%d\n", decimal);
    return 0;
}
```

8. **Dry run** (input `1101`, stored reversed as digits[0..3] = 1,0,1,1)

| Step | i | digits[i] | decimal before | decimal = decimal*2 + digit |
|------|---|-----------|-----------------|-----------------------------|
| 1 | 3 | 1 | 0 | 1 |
| 2 | 2 | 1 | 1 | 3 |
| 3 | 1 | 0 | 3 | 6 |
| 4 | 0 | 1 | 6 | 13 |
| done | — | — | — | output `13` |

9. **Sample input / output**

```text
Enter a binary number: 1101
13
```

10. **Watch out!** ⚠️
- A digit other than `0` or `1` is **not** binary — check it, or you'll get a nonsense answer.
- Don't forget the `bin == 0` case, or `0` prints nothing.
- Processing digits in the wrong order breaks place value; go **most significant first** for the doubling trick.
- Very long binary numbers can overflow a normal `int`; we read into `long long` and validate.

11. **Speed (complexity)**
We touch each binary digit a constant number of times, so it's **O(number of digits)** time, and the digit array is **O(number of digits)** space. Quick and light. 🪶

12. **Interview tip** 🎯
The one-liner they want: "decimal = decimal * 2 + bit, scanning bits from left to right."

---

### Q23 — Count set bits in a number

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
Given a number, count how many `1`s are in its binary form. A `1` bit is called a **set bit**. Example: `13` is `1101` in binary, which has **3** set bits.

2. **Real-life analogy** 💡
Picture a panel of light switches. Some are ON (1) and some are OFF (0). The question simply asks: "How many switches are ON?" 💡

3. **New ideas you'll meet here**
- **Bit:** the smallest piece of computer data, a single 0 or 1.
- **Set bit:** a bit that is `1` (turned on).
- **Bitwise AND `&`:** compares two numbers bit by bit; `n & 1` keeps only the last bit.
- **Right shift `>>`:** slides all bits one step to the right, e.g. `n >> 1` drops the last bit (like `n / 2`).
- **Counter:** a variable we add `1` to each time we find a set bit.
- **unsigned int:** a number type that is never negative, which makes shifting safe and predictable.

4. **The plan (in human words)**
1. Read the number `n`.
2. Start a `count` at `0`.
3. While `n` is not `0`: check the last bit with `n & 1`. If it is `1`, add `1` to `count`.
4. Drop the last bit with `n = n >> 1`.
5. When `n` becomes `0`, `count` is the answer.

5. **Diagram**

```mermaid
flowchart TD
    A["read n, count = 0"] --> B{"n not equal 0 ?"}
    B -- yes --> C{"last bit is 1 ?"}
    C -- yes --> D["count = count + 1"]
    C -- no --> E["leave count as is"]
    D --> F["n = n shifted right by 1"]
    E --> F
    F --> B
    B -- no --> G["print count"]
```

Watching the bits of `13` (binary `1101`) get shifted right:

```text
step 0:  1 1 0 1   last bit = 1 -> count 1
step 1:  0 1 1 0   last bit = 0 -> count 1
step 2:  0 0 1 1   last bit = 1 -> count 2
step 3:  0 0 0 1   last bit = 1 -> count 3
step 4:  0 0 0 0   n is 0 -> stop, answer = 3
```

6. **Build it step by step**

Step A — read the number and set up the counter:

```c
#include <stdio.h>

int main(void) {
    unsigned int n;            // unsigned: never negative, safe to shift
    int count = 0;             // how many 1 bits we have found
    printf("Enter a number: ");
    scanf("%u", &n);
    return 0;
}
```

State for input `7`: `n = 7`, `count = 0`.

```text
n = 7 (binary 111), count = 0
```

Step B — loop, checking and dropping the last bit:

```c
    while (n != 0) {
        count = count + (n & 1);  // add 1 if last bit is set, else add 0
        n = n >> 1;               // shift everything right (drop last bit)
    }
    printf("Set bits: %d\n", count);
```

Trace for input `7`:

```text
n=111 -> last bit 1 -> count 1 -> n=011
n=011 -> last bit 1 -> count 2 -> n=001
n=001 -> last bit 1 -> count 3 -> n=000  (stop)
```

Output:

```text
Set bits: 3
```

7. **Full program**

```c
#include <stdio.h>

/* Count how many 1-bits (set bits) a number has.
   Trick: (n & 1) is the last bit; (n >> 1) removes it.
   Repeat until n becomes 0. We use unsigned so shifting is safe. */
int main(void) {
    unsigned int n;
    int count = 0;

    printf("Enter a number: ");
    if (scanf("%u", &n) != 1) {   // guard against bad input
        printf("Invalid input\n");
        return 0;
    }

    while (n != 0) {
        count = count + (int)(n & 1);  // last bit is 1 -> add 1, else add 0
        n = n >> 1;                    // slide bits right, dropping last one
    }

    printf("Set bits: %d\n", count);
    return 0;
}
```

8. **Dry run** (input `n = 13`, binary `1101`)

| Step | n (binary) | n & 1 | count | n >> 1 (binary) |
|------|------------|-------|-------|------------------|
| 1 | 1101 | 1 | 1 | 0110 |
| 2 | 0110 | 0 | 1 | 0011 |
| 3 | 0011 | 1 | 2 | 0001 |
| 4 | 0001 | 1 | 3 | 0000 (stop) |
| out | — | — | 3 | print `Set bits: 3` |

9. **Sample input / output**

```text
Enter a number: 13
Set bits: 3
```

10. **Watch out!** ⚠️
- Using a **signed** negative number with `>>` can loop forever or behave oddly — use `unsigned int`.
- `n & 1` (one ampersand) is bitwise AND; `n && 1` (two) is logical AND and is **wrong** here.
- Forgetting `n = n >> 1` means `n` never changes and the loop never ends. ♾️
- The condition is `n != 0`, not `n > 0` (matters once `n` is unsigned).

11. **Speed (complexity)**
We shift `n` right once per loop, so we do about as many steps as there are bits — **O(number of bits)**, which is constant-ish for a normal int. Memory used is tiny and fixed, **O(1)** space.

12. **Interview tip** 🎯
Mention the pro trick too: `n & (n - 1)` clears the lowest set bit, so looping on that counts bits in only as many steps as there are 1s.

---

### Q24 — Find x^n without pow()

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
Compute `x` raised to the power `n` (x multiplied by itself n times) **without** using the built-in `pow()` function. Example: `x = 2`, `n = 5` -> output `32`.

2. **Real-life analogy** 💡
A power is just repeated multiplication, like stacking the same brick again and again. `2^5` means stack the number 2 five times by multiplying: 2 x 2 x 2 x 2 x 2.

3. **New ideas you'll meet here**
- **Power / exponent:** how many times to multiply the base by itself.
- **Base (x):** the number being multiplied.
- **Accumulator:** a variable (`result`) that holds the growing answer; we start it at `1`.
- **for-loop:** repeat a block a fixed number of times, here `n` times.
- **long long:** a bigger number type, because powers grow huge very fast.
- **Multiplying into a total:** `result = result * x` each loop step.

4. **The plan (in human words)**
1. Read the base `x` and the exponent `n`.
2. Start `result = 1` (because anything times 1 stays the same, and `x^0` is 1).
3. Repeat `n` times: do `result = result * x`.
4. After the loop, `result` is `x^n`.

5. **Diagram**

```mermaid
flowchart TD
    A["read x and n"] --> B["result = 1, i = 0"]
    B --> C{"i less than n ?"}
    C -- yes --> D["result = result times x"]
    D --> E["i = i + 1"]
    E --> C
    C -- no --> F["print result"]
```

How `result` grows for `x = 2`, `n = 5`:

```text
i:        0    1    2    3    4
result:   1 -> 2 -> 4 -> 8 -> 16 -> 32
(start result=1, multiply by x each step)
final result after 5 multiplications = 32
```

6. **Build it step by step**

Step A — read base and exponent:

```c
#include <stdio.h>

int main(void) {
    int x, n;
    printf("Enter base and exponent: ");
    scanf("%d %d", &x, &n);
    return 0;
}
```

State for input `2 5`:

```text
x = 2, n = 5
```

Step B — multiply in a loop:

```c
    long long result = 1;        // big type; start at 1 (the safe seed)
    for (int i = 0; i < n; i++) {
        result = result * x;     // one more multiplication by the base
    }
    printf("%lld\n", result);
```

Trace for input `2 5`:

```text
i=0 result=1*2=2
i=1 result=2*2=4
i=2 result=4*2=8
i=3 result=8*2=16
i=4 result=16*2=32  (loop ends, i reaches 5)
```

Output:

```text
32
```

7. **Full program**

```c
#include <stdio.h>

/* Compute x raised to power n WITHOUT pow().
   A power is repeated multiplication, so we start result at 1
   and multiply by x exactly n times. We use long long because
   powers grow large fast. We treat negative n as a simple guard. */
int main(void) {
    int x, n;
    printf("Enter base and exponent: ");
    if (scanf("%d %d", &x, &n) != 2) {   // need two numbers
        printf("Invalid input\n");
        return 0;
    }

    if (n < 0) {                         // negatives give fractions; keep it whole
        printf("Exponent must be non-negative for whole-number result\n");
        return 0;
    }

    long long result = 1;                // x^0 is 1, so start here
    for (int i = 0; i < n; i++) {
        result = result * x;             // multiply once per power step
    }

    printf("%lld\n", result);
    return 0;
}
```

8. **Dry run** (input `x = 3`, `n = 4`)

| Step | i | result before | result = result * x | i < n next? |
|------|---|----------------|---------------------|-------------|
| 1 | 0 | 1 | 3 | yes |
| 2 | 1 | 3 | 9 | yes |
| 3 | 2 | 9 | 27 | yes |
| 4 | 3 | 27 | 81 | no (i becomes 4) |
| out | — | — | print `81` | — |

9. **Sample input / output**

```text
Enter base and exponent: 3 4
81
```

10. **Watch out!** ⚠️
- Starting `result` at `0` is wrong — `0 * anything` stays `0`. Always start at `1`.
- Looping `n` times means the loop runs from `i = 0` while `i < n`; off-by-one errors give the wrong power.
- Big powers overflow even `long long`; for huge cases interviewers expect modular arithmetic.
- `x^0` must give `1` — the loop naturally handles this because it runs zero times. 👍

11. **Speed (complexity)**
We multiply `n` times, so it's **O(n)** time and **O(1)** space (one result variable). A faster method called fast exponentiation does it in **O(log n)** by squaring — nice to mention.

12. **Interview tip** 🎯
Say: "Loop n times multiplying into result starting at 1; for bonus points, fast exponentiation does it in O(log n)."

---

## ✅ Recap
- **Decimal -> binary:** repeatedly take `n % 2`, divide by 2, then reverse the collected bits.
- **Binary -> decimal:** scan bits left to right doing `decimal = decimal * 2 + bit`.
- **Count set bits:** use `n & 1` to read the last bit and `n >> 1` to drop it, on an `unsigned int`.
- **Power without pow():** start `result` at `1` and multiply by `x` exactly `n` times.
- Bit tricks (`&`, `>>`) and the modulo/division pair (`%`, `/`) are your best friends for number-system questions. 🚀

Next: [Day 7](../docs/day07.md)
