# Day 16 — Arrays (part 4): missing numbers, frequency, pairs

Welcome back! 🌟 Today we keep playing with **arrays** (an array is just a row of labelled boxes that hold numbers). We'll learn four super-common interview tricks: spotting a number that went missing, finding which number shows up the most, finding two numbers that add up to a target, and cleaning out repeated numbers. These exact questions get asked again and again by TCS, Infosys, Wipro, Amazon and more — so let's make them feel easy.

## 🎯 What you'll learn today
- How to find a **missing number** using a clever sum trick (no searching needed).
- How to **count how often** each number appears and pick the most frequent one (frequency).
- How to find a **pair** of numbers that add up to a target.
- How to **remove duplicates** so each number stays only once.
- Bonus along the way: for-loops, nested loops, array index, a counting array, and "in-place" editing.

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q61 | Find missing number in array | Amazon, Deloitte, Capgemini | [`src/day16/q61_missing_number.c`](../src/day16/q61_missing_number.c) |
| Q62 | Find maximum frequency element | TCS, Infosys, Wipro | [`src/day16/q62_max_frequency_element.c`](../src/day16/q62_max_frequency_element.c) |
| Q63 | Find pair with given sum | TCS, Infosys, Wipro | [`src/day16/q63_pair_with_given_sum.c`](../src/day16/q63_pair_with_given_sum.c) |
| Q64 | Remove duplicates from array | Amazon, Deloitte, Capgemini | [`src/day16/q64_remove_duplicates.c`](../src/day16/q64_remove_duplicates.c) |

---

### Q61 — Find missing number in array

> Companies: Amazon, Deloitte, Capgemini

**1. What is it asking?**
You are told the array should contain all the numbers from 1 up to n, but exactly one of them ran away and is missing. Your job is to say which number is gone.
Example: numbers should be 1, 2, 3, 4, 5 but the array is `[1, 2, 4, 5]` → the answer is `3`.

**2. Real-life analogy** 💡
Imagine a school roll-call of students numbered 1 to 5. You count how many "Present!" you should hear versus how many you actually heard. The difference tells you exactly who is absent.

**3. New ideas you'll meet here**
- **Array** — a row of numbered boxes, each holding one value.
- **Array index** — the box's position number; the first box is index 0.
- **for-loop** — a way to repeat the same action many times, like walking past each box one by one.
- **Sum (total)** — adding up a bunch of numbers into one running total.
- **Formula** — a ready-made shortcut: the total of 1 to n equals n times the quantity n plus 1, then divided by 2.
- **Subtraction trick** — the missing number is the total we *expected* minus the total we *actually got*.

**4. The plan (in human words)**
1. Read how many numbers we *should* have if none were missing; call it n (so the full set is 1 to n).
2. Read the array, which has one number fewer than n.
3. Work out the expected total of 1 to n using the formula.
4. Add up all the numbers actually in the array to get the real total.
5. The missing number = expected total minus real total.
6. Print it.

**5. Diagram**

```mermaid
flowchart TD
    A["Start"] --> B["Read n, the full count from 1 to n"]
    B --> C["expected = n times n plus 1 divided by 2"]
    C --> D["actual = 0, i = 0"]
    D --> E{"i &lt; n minus 1 ?"}
    E -- yes --> F["actual = actual plus arr at i"]
    F --> G["i = i plus 1"]
    G --> E
    E -- no --> H["missing = expected minus actual"]
    H --> I["Print missing"]
    I --> J["End"]
```

Picture the boxes (the full set is 1 to 5, but one box is gone):

```text
index:   0    1    2    3
value: [ 1 ][ 2 ][ 4 ][ 5 ]
expected sum of 1..5 = 15
actual  sum          = 1+2+4+5 = 12
missing = 15 - 12 = 3
```

**6. Build it step by step**

First, read n and the array (the array holds n minus 1 numbers because one is missing):

```c
#include <stdio.h>
#define MAX 100   /* the most numbers we will ever hold */

int main(void) {
    int n;                 /* the full count: numbers run 1..n */
    printf("Enter n (full count 1..n): ");
    scanf("%d", &n);

    int arr[MAX];
    /* the array is missing one number, so it has n-1 values */
    for (int i = 0; i < n - 1; i++) {
        scanf("%d", &arr[i]);
    }
    return 0;
}
```

If we type `n = 5` and the values `1 2 4 5`, the boxes now hold:

```text
index:   0    1    2    3
value: [ 1 ][ 2 ][ 4 ][ 5 ]
```

Now add the expected total and the actual total:

```c
    /* expected total of 1+2+...+n using the shortcut formula */
    int expected = n * (n + 1) / 2;

    int actual = 0;                 /* running total of what we really have */
    for (int i = 0; i < n - 1; i++) {
        actual = actual + arr[i];   /* add each box's value */
    }
```

For our example:

```text
expected = 5 * 6 / 2 = 15
actual   = 1 + 2 + 4 + 5 = 12
```

Finally, subtract to reveal the missing number:

```c
    int missing = expected - actual;   /* what is gone */
    printf("Missing number is %d\n", missing);
```

```text
missing = 15 - 12 = 3
```

**7. Full program**

> 📂 Also saved as [`src/day16/q61_missing_number.c`](../src/day16/q61_missing_number.c)

```c
#include <stdio.h>
#define MAX 100   /* the most numbers we will ever hold */

int main(void) {
    int n;   /* the full count: the numbers should be 1..n */
    printf("Enter n (full count 1..n): ");
    scanf("%d", &n);

    int arr[MAX];
    /* one number is missing, so the array has n-1 values */
    printf("Enter %d numbers (from 1..%d with one missing):\n", n - 1, n);
    for (int i = 0; i < n - 1; i++) {
        scanf("%d", &arr[i]);
    }

    /* the total of 1+2+...+n is a known shortcut: n*(n+1)/2 */
    int expected = n * (n + 1) / 2;

    /* now add up what we actually have */
    int actual = 0;
    for (int i = 0; i < n - 1; i++) {
        actual = actual + arr[i];
    }

    /* the gap between expected and actual is the missing number */
    int missing = expected - actual;
    printf("Missing number is %d\n", missing);

    return 0;
}
```

**8. Dry run** (example: n = 5, array = 1 2 4 5)

| Step | i | arr[i] | actual | Note |
|------|---|--------|--------|------|
| start | - | - | 0 | expected = 5*6/2 = 15 |
| 1 | 0 | 1 | 1 | add 1 |
| 2 | 1 | 2 | 3 | add 2 |
| 3 | 2 | 4 | 7 | add 4 |
| 4 | 3 | 5 | 12 | add 5 |
| end | - | - | 12 | missing = 15 - 12 = 3 |

**9. Sample input / output**

```text
Enter n (full count 1..n): 5
Enter 4 numbers (from 1..5 with one missing):
1 2 4 5
Missing number is 3
```

**10. Watch out!** ⚠️
- The array holds **n minus 1** numbers, not n — looping to `n` would read garbage.
- This trick assumes the numbers are exactly 1 to n with **only one** missing. Two missing numbers breaks it.
- For very large n the sum could overflow a normal `int`; for placement-size inputs it's fine.

**11. Speed (complexity)**
We walk past each box just once to add it up, so it's fast — **O(n)** time. We don't make a new big array, so memory is **O(1)** (constant, tiny extra space).

**12. Interview tip** 🎯
Mention the sum formula `n*(n+1)/2` — interviewers love that it avoids sorting and runs in one pass.

---

### Q62 — Find maximum frequency element

> Companies: TCS, Infosys, Wipro

**1. What is it asking?**
Look at all the numbers and find the one that appears the most times (its "frequency" is how often it shows up).
Example: `[1, 3, 3, 2, 3, 1]` → `3` appears 3 times, more than anyone else → answer `3`.

**2. Real-life analogy** 💡
It's like asking a class "what is your favourite ice-cream?" and tallying the answers on the board. The flavour with the most tally marks wins.

**3. New ideas you'll meet here**
- **Frequency** — how many times a value appears.
- **Nested loop** — a loop inside another loop; the inner one runs fully for each step of the outer one.
- **Counter variable** — a number we bump up by 1 each time we spot a match.
- **Tracking the best so far** — remembering the highest count and which value gave it.

**4. The plan (in human words)**
1. Read n and the n numbers into the array.
2. Keep two memory notes: `bestValue` (the winner so far) and `bestCount` (its tally).
3. For each number, count how many times it appears in the whole array (count itself too).
4. If that count beats `bestCount`, make this number the new winner.
5. After checking everyone, print `bestValue` and `bestCount`.

**5. Diagram**

```mermaid
flowchart TD
    A["Start"] --> B["Read n and the array"]
    B --> C["bestCount = 0, i = 0"]
    C --> D{"i &lt; n ?"}
    D -- yes --> E["count = 0, walk whole array"]
    E --> F["count how many equal arr at i"]
    F --> G{"count &gt; bestCount ?"}
    G -- yes --> H["bestCount = count, bestValue = arr at i"]
    G -- no --> I["i = i plus 1"]
    H --> I
    I --> D
    D -- no --> J["Print bestValue and bestCount"]
    J --> K["End"]
```

Picture the tally for `[1, 3, 3, 2, 3, 1]`:

```text
index:   0    1    2    3    4    5
value: [ 1 ][ 3 ][ 3 ][ 2 ][ 3 ][ 1 ]

value 1 -> appears 2 times
value 2 -> appears 1 time
value 3 -> appears 3 times   <-- the most!
```

**6. Build it step by step**

Read the numbers:

```c
#include <stdio.h>
#define MAX 100

int main(void) {
    int n;
    printf("Enter how many numbers: ");
    scanf("%d", &n);

    int arr[MAX];
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }
    return 0;
}
```

Now the nested loop that counts each number. The outer loop picks a value; the inner loop counts matches across the array:

```c
    int bestValue = arr[0];   /* a safe starting guess */
    int bestCount = 0;        /* no winner yet */

    for (int i = 0; i < n; i++) {
        int count = 0;                    /* fresh tally for arr[i] */
        for (int j = 0; j < n; j++) {     /* scan the whole array */
            if (arr[j] == arr[i]) {
                count = count + 1;        /* found a match, add a mark */
            }
        }
        if (count > bestCount) {          /* new record? */
            bestCount = count;
            bestValue = arr[i];
        }
    }
```

For `[1, 3, 3, 2, 3, 1]`, when `i` lands on a `3` the inner loop finds 3 matches, which beats everything else:

```text
checking value 1 -> count 2 (best so far: 1 with 2)
checking value 3 -> count 3 (new best: 3 with 3)
... 3 stays the winner ...
```

Print the result:

```c
    printf("Most frequent element is %d (appears %d times)\n",
           bestValue, bestCount);
```

**7. Full program**

> 📂 Also saved as [`src/day16/q62_max_frequency_element.c`](../src/day16/q62_max_frequency_element.c)

```c
#include <stdio.h>
#define MAX 100

int main(void) {
    int n;
    printf("Enter how many numbers: ");
    scanf("%d", &n);

    int arr[MAX];
    printf("Enter %d numbers:\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    int bestValue = arr[0];   /* winner so far */
    int bestCount = 0;        /* its tally; start at 0 */

    /* outer loop: pick each number in turn */
    for (int i = 0; i < n; i++) {
        int count = 0;                    /* fresh count for this value */
        /* inner loop: count how many boxes hold the same value */
        for (int j = 0; j < n; j++) {
            if (arr[j] == arr[i]) {
                count = count + 1;
            }
        }
        /* keep it only if it beats the current champion */
        if (count > bestCount) {
            bestCount = count;
            bestValue = arr[i];
        }
    }

    printf("Most frequent element is %d (appears %d times)\n",
           bestValue, bestCount);

    return 0;
}
```

**8. Dry run** (example: array = 1 3 3 2 3 1)

| Step (outer i) | arr[i] | count from inner loop | bestCount | bestValue |
|----------------|--------|-----------------------|-----------|-----------|
| start | - | - | 0 | 1 |
| 0 | 1 | 2 | 2 | 1 |
| 1 | 3 | 3 | 3 | 3 |
| 2 | 3 | 3 | 3 | 3 |
| 3 | 2 | 1 | 3 | 3 |
| 4 | 3 | 3 | 3 | 3 |
| 5 | 1 | 2 | 3 | 3 |

**9. Sample input / output**

```text
Enter how many numbers: 6
Enter 6 numbers:
1 3 3 2 3 1
Most frequent element is 3 (appears 3 times)
```

**10. Watch out!** ⚠️
- Use `count > bestCount` (strictly greater) so the **first** champion is kept on ties; using `>=` would flip the winner unnecessarily.
- Start `bestCount` at 0, not at some big number — otherwise nothing ever beats it.
- The inner loop must scan the **whole** array (`j` from 0 to n), including the value itself.

**11. Speed (complexity)**
For each box we scan every box again, so it's box-times-box — **O(n squared)** time. Space is **O(1)**. A faster way uses a counting array, but this nested-loop version is the easiest to explain in an interview.

**12. Interview tip** 🎯
Say you can speed it to O(n) with a frequency/count array if values are small — that shows you know the trade-off.

---

### Q63 — Find pair with given sum

> Companies: TCS, Infosys, Wipro

**1. What is it asking?**
Given a list of numbers and a target, find two different positions whose values add up to that target.
Example: array `[2, 4, 3, 7]`, target `9` → `2 + 7 = 9`, so print the pair `(2, 7)`.

**2. Real-life analogy** 💡
You have a pocket of coins and want to pay exactly 9 rupees with **two** coins. You try each coin with every other coin until two of them add up to 9.

**3. New ideas you'll meet here**
- **Target value** — the total we are trying to hit.
- **Pair** — two items considered together.
- **Nested loop with `j = i + 1`** — the inner loop starts *after* the outer one so we never pair a box with itself and never repeat the same pair.
- **Flag variable** — a yes/no marker (here `found`) that remembers whether we succeeded.

**4. The plan (in human words)**
1. Read n, the n numbers, and the target.
2. Take each number (outer loop) and pair it with every number that comes **after** it (inner loop).
3. If the two add up to the target, print them and remember we found one.
4. If we finish all pairs and never found any, say "no pair".

**5. Diagram**

```mermaid
flowchart TD
    A["Start"] --> B["Read n, array, target"]
    B --> C["found = 0, i = 0"]
    C --> D{"i &lt; n ?"}
    D -- yes --> E["j = i plus 1"]
    E --> F{"j &lt; n ?"}
    F -- yes --> G{"arr i plus arr j equals target ?"}
    G -- yes --> H["Print pair, found = 1"]
    G -- no --> I["j = j plus 1"]
    H --> I
    I --> F
    F -- no --> J["i = i plus 1"]
    J --> D
    D -- no --> K{"found equals 0 ?"}
    K -- yes --> L["Print no pair found"]
    K -- no --> M["End"]
    L --> M
```

Picture pairing for target 9 on `[2, 4, 3, 7]`:

```text
index:   0    1    2    3
value: [ 2 ][ 4 ][ 3 ][ 7 ]

(2,4)=6  (2,3)=5  (2,7)=9  <-- match!
(4,3)=7  (4,7)=11
(3,7)=10
```

**6. Build it step by step**

Read everything including the target:

```c
#include <stdio.h>
#define MAX 100

int main(void) {
    int n, target;
    printf("Enter how many numbers: ");
    scanf("%d", &n);

    int arr[MAX];
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    printf("Enter target sum: ");
    scanf("%d", &target);
    return 0;
}
```

Now the pairing loops. Notice `j` starts at `i + 1` so each pair is tried once:

```c
    int found = 0;   /* 0 = not yet, 1 = we found a pair */

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {   /* only boxes after i */
            if (arr[i] + arr[j] == target) {
                printf("Pair found: (%d, %d)\n", arr[i], arr[j]);
                found = 1;
            }
        }
    }
```

For target 9, when `i` is at value 2 and `j` reaches value 7, the sum is 9:

```text
i=0 (2): tries 4,3,7 -> 2+7 = 9  Pair found: (2, 7)
```

If nothing matched, tell the user:

```c
    if (found == 0) {
        printf("No pair found.\n");
    }
```

**7. Full program**

> 📂 Also saved as [`src/day16/q63_pair_with_given_sum.c`](../src/day16/q63_pair_with_given_sum.c)

```c
#include <stdio.h>
#define MAX 100

int main(void) {
    int n, target;
    printf("Enter how many numbers: ");
    scanf("%d", &n);

    int arr[MAX];
    printf("Enter %d numbers:\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    printf("Enter target sum: ");
    scanf("%d", &target);

    int found = 0;   /* flag: did we find any pair yet? */

    /* outer loop picks the first number of the pair */
    for (int i = 0; i < n; i++) {
        /* inner starts at i+1 so we never reuse a box or repeat a pair */
        for (int j = i + 1; j < n; j++) {
            if (arr[i] + arr[j] == target) {
                printf("Pair found: (%d, %d)\n", arr[i], arr[j]);
                found = 1;
            }
        }
    }

    if (found == 0) {
        printf("No pair found.\n");
    }

    return 0;
}
```

**8. Dry run** (example: array = 2 4 3 7, target = 9)

| Step | i (arr[i]) | j (arr[j]) | sum | Action |
|------|-----------|-----------|-----|--------|
| 1 | 0 (2) | 1 (4) | 6 | no |
| 2 | 0 (2) | 2 (3) | 5 | no |
| 3 | 0 (2) | 3 (7) | 9 | Pair found (2, 7), found = 1 |
| 4 | 1 (4) | 2 (3) | 7 | no |
| 5 | 1 (4) | 3 (7) | 11 | no |
| 6 | 2 (3) | 3 (7) | 10 | no |

**9. Sample input / output**

```text
Enter how many numbers: 4
Enter 4 numbers:
2 4 3 7
Enter target sum: 9
Pair found: (2, 7)
```

**10. Watch out!** ⚠️
- Start the inner loop at `j = i + 1`, never at `0`, or you will pair a box with itself and print duplicate pairs.
- Don't forget the `found` flag — without it you can't print "No pair found." when nothing matches.
- Equal-to is `==`; a single `=` would *assign* and break the check.

**11. Speed (complexity)**
We test every pair, so it's **O(n squared)** time and **O(1)** space. With sorting plus two pointers, or a hash set, it can become O(n log n) or O(n) — good to mention.

**12. Interview tip** 🎯
After the brute force, say "I can do this in one pass with a hash set" — that single line often earns the follow-up.

---

### Q64 — Remove duplicates from array

> Companies: Amazon, Deloitte, Capgemini

**1. What is it asking?**
Go through the numbers and keep each value only once; throw away repeats, keeping the first time each value appears.
Example: `[1, 2, 2, 3, 1, 4]` → `[1, 2, 3, 4]`.

**2. Real-life analogy** 💡
It's like making a guest list: when someone's name is already on the list, you don't write it again — you only add brand-new names.

**3. New ideas you'll meet here**
- **Duplicate** — a value that has appeared before.
- **Result array** — a second, fresh array where we collect only the unique (one-of-a-kind) values.
- **Search before insert** — before adding a value, check if it's already in the result.
- **Length counter** — a number that tracks how many uniques we've kept so far.

**4. The plan (in human words)**
1. Read n and the n numbers.
2. Make an empty result array and a counter `len = 0`.
3. For each number, scan the result array to see if it's already there.
4. If it is **not** there, add it to the result and grow `len` by 1.
5. Print the first `len` values of the result.

**5. Diagram**

```mermaid
flowchart TD
    A["Start"] --> B["Read n and array, len = 0"]
    B --> C["i = 0"]
    C --> D{"i &lt; n ?"}
    D -- yes --> E["seen = 0, scan result 0..len"]
    E --> F{"arr at i already in result ?"}
    F -- yes --> G["i = i plus 1"]
    F -- no --> H["result at len = arr at i, len = len plus 1"]
    H --> G
    G --> D
    D -- no --> I["Print result 0..len"]
    I --> J["End"]
```

Picture building the result for `[1, 2, 2, 3, 1, 4]`:

```text
input:   [ 1 ][ 2 ][ 2 ][ 3 ][ 1 ][ 4 ]
                  ^repeat       ^repeat

result grows like this:
[1]
[1, 2]        (2 added)
[1, 2]        (2 is a duplicate, skipped)
[1, 2, 3]     (3 added)
[1, 2, 3]     (1 is a duplicate, skipped)
[1, 2, 3, 4]  (4 added)
```

**6. Build it step by step**

Read the input array:

```c
#include <stdio.h>
#define MAX 100

int main(void) {
    int n;
    printf("Enter how many numbers: ");
    scanf("%d", &n);

    int arr[MAX];
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }
    return 0;
}
```

Build the result array, checking each value isn't already kept:

```c
    int result[MAX];
    int len = 0;                 /* how many uniques kept so far */

    for (int i = 0; i < n; i++) {
        int seen = 0;            /* assume new until proven repeated */
        for (int k = 0; k < len; k++) {
            if (result[k] == arr[i]) {
                seen = 1;        /* already on the list */
                break;           /* stop searching early */
            }
        }
        if (seen == 0) {
            result[len] = arr[i];   /* add the new value */
            len = len + 1;
        }
    }
```

After processing `[1, 2, 2, 3, 1, 4]`:

```text
result = [1, 2, 3, 4]   len = 4
```

Print the cleaned list:

```c
    printf("Array after removing duplicates: ");
    for (int i = 0; i < len; i++) {
        printf("%d ", result[i]);
    }
    printf("\n");
```

**7. Full program**

> 📂 Also saved as [`src/day16/q64_remove_duplicates.c`](../src/day16/q64_remove_duplicates.c)

```c
#include <stdio.h>
#define MAX 100

int main(void) {
    int n;
    printf("Enter how many numbers: ");
    scanf("%d", &n);

    int arr[MAX];
    printf("Enter %d numbers:\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    int result[MAX];   /* we collect only unique values here */
    int len = 0;       /* count of uniques kept so far */

    for (int i = 0; i < n; i++) {
        int seen = 0;  /* 0 means "new", 1 means "already kept" */

        /* look through what we have kept so far */
        for (int k = 0; k < len; k++) {
            if (result[k] == arr[i]) {
                seen = 1;   /* found it before */
                break;      /* no need to keep looking */
            }
        }

        /* only keep values we have never seen */
        if (seen == 0) {
            result[len] = arr[i];
            len = len + 1;
        }
    }

    printf("Array after removing duplicates: ");
    for (int i = 0; i < len; i++) {
        printf("%d ", result[i]);
    }
    printf("\n");

    return 0;
}
```

**8. Dry run** (example: array = 1 2 2 3 1 4)

| Step | i | arr[i] | already in result? | result after | len |
|------|---|--------|--------------------|--------------|-----|
| 1 | 0 | 1 | no | 1 | 1 |
| 2 | 1 | 2 | no | 1 2 | 2 |
| 3 | 2 | 2 | yes | 1 2 | 2 |
| 4 | 3 | 3 | no | 1 2 3 | 3 |
| 5 | 4 | 1 | yes | 1 2 3 | 3 |
| 6 | 5 | 4 | no | 1 2 3 4 | 4 |

**9. Sample input / output**

```text
Enter how many numbers: 6
Enter 6 numbers:
1 2 2 3 1 4
Array after removing duplicates: 1 2 3 4
```

**10. Watch out!** ⚠️
- The inner search loop runs `k` from `0` to `len`, not to `n` — you only compare against what you've kept.
- Remember to grow `len` only when you actually add a value.
- This keeps the **first** appearance order; it does not sort the numbers.

**11. Speed (complexity)**
For each input we may scan the whole result, so worst case is **O(n squared)** time. The extra result array makes space **O(n)**. (With sorting first, duplicates sit next to each other and removal becomes easier.)

**12. Interview tip** 🎯
Point out that a hash set gives O(n) average time — the interviewer is usually waiting to hear that phrase.

---

## ✅ Recap
- **Missing number (Q61):** expected sum minus actual sum — one pass, O(n), very elegant.
- **Max frequency (Q62):** count each value with a nested loop and keep the biggest tally.
- **Pair with given sum (Q63):** try every pair with `j = i + 1`; mention hash set for O(n).
- **Remove duplicates (Q64):** keep a result array and only add values not already kept.
- Big themes today: counting, nested loops, flags, and trading speed for simplicity.

Next: [Day 17](../docs/day17.md) 🚀
