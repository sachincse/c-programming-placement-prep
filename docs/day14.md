# Day 14 — Arrays (part 2): searching & frequencies

Welcome back, friend! 🎉 Today we learn how to *look inside* a list of numbers and answer real questions about it: "Is my number in there?", "How many times does it show up?", "Which is the second biggest?", and "Are any numbers repeated?". These four little skills appear in almost every placement test, so getting comfy with them today will pay off again and again.

## 🎯 What you'll learn today

- **Linear search** — checking boxes one by one until you find what you want.
- **Frequency counting** — counting how many times a value appears.
- **Finding the second largest** — tracking two "best" values as you walk through the list.
- **Finding duplicates** — spotting values that show up more than once.
- Along the way: arrays, array index, for-loops, nested loops, flag variables, and comparison logic.

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q53 | Linear search | Amazon, Deloitte, Capgemini | inline below |
| Q54 | Frequency of an element | TCS, Infosys, Wipro | inline below |
| Q55 | Second largest element | TCS, Infosys, Wipro | inline below |
| Q56 | Find duplicates in array | Amazon, Deloitte, Capgemini | inline below |

> Note: Day 14 has no separate `.c` file — the **Full program** inside each section *is* the complete code. Copy it, compile it, run it. 🙂

---

### Q53 — Linear search

> Companies: Amazon, Deloitte, Capgemini

1. **What is it asking?**
We are given a list (array) of numbers and one number we want to find (the "key"). We must say *where* the key is (its position) or that it is "not found".
Example: list `[10, 25, 7, 42, 9]`, key `= 7` → output `Found at position 2` (positions start at 0).

2. **Real-life analogy** 💡
Imagine looking for your friend in a line of people. You start at the first person and ask "Is that you?" to each one, moving down the line, until you find them or reach the end. That one-by-one checking is linear search.

3. **New ideas you'll meet here**
- **Array** — a row of boxes that holds many values under one name, like `arr`.
- **Array index** — the box number; the first box is `0`, the next is `1`, and so on.
- **for-loop** — a way to repeat the same action many times, once for each box.
- **Comparison (`==`)** — asking "are these two values exactly equal?".
- **Flag variable** — a little yes/no memory (here `pos`) that remembers whether we found the key.

4. **The plan (in human words)**
   1. Read how many numbers there are (`n`) and then read the numbers into the array.
   2. Read the key we are searching for.
   3. Start at box `0`. Set a memory `pos = -1` meaning "not found yet".
   4. Look at each box one by one. If the box's value equals the key, remember its position in `pos` and stop.
   5. After the loop: if `pos` is still `-1`, print "not found"; otherwise print the position.

5. **Diagram**

```mermaid
flowchart TD
    A["Start: pos = -1, i = 0"] --> B{"i &lt; n ?"}
    B -- no --> F{"pos == -1 ?"}
    B -- yes --> C{"arr at i == key ?"}
    C -- yes --> D["pos = i, stop loop"]
    C -- no --> E["i = i + 1"]
    E --> B
    D --> F
    F -- yes --> G["print not found"]
    F -- no --> H["print position pos"]
```

```text
Searching for key = 7 in this array:

 index:   0    1    2    3    4
        +----+----+----+----+----+
 value: | 10 | 25 |  7 | 42 |  9 |
        +----+----+----+----+----+
                     ^
                 match here -> pos = 2
```

6. **Build it step by step**

Snippet 1 — read the array:

```c
#include <stdio.h>

#define MAX 100   /* the most numbers we will allow, keeps array safe */

int main(void) {
    int arr[MAX];
    int n;
    printf("How many numbers? ");
    scanf("%d", &n);                 /* %d reads a whole number */
    for (int i = 0; i < n; i++) {    /* fill each box from 0 to n-1 */
        scanf("%d", &arr[i]);
    }
    return 0;
}
```

State for input `5` then `10 25 7 42 9`:

```text
n = 5
arr = [10, 25, 7, 42, 9]
```

Snippet 2 — search loop:

```c
    int key;
    scanf("%d", &key);

    int pos = -1;                    /* -1 means "not found yet" */
    for (int i = 0; i < n; i++) {
        if (arr[i] == key) {         /* did this box match the key? */
            pos = i;                 /* remember WHERE we found it */
            break;                   /* stop early, no need to keep looking */
        }
    }
```

State while searching `key = 7`:

```text
i=0: arr[0]=10 != 7
i=1: arr[1]=25 != 7
i=2: arr[2]= 7 == 7  -> pos = 2, break
```

7. **Full program**

```c
#include <stdio.h>

#define MAX 100   /* maximum array capacity to stay within bounds */

int main(void) {
    int arr[MAX];
    int n;

    printf("Enter number of elements: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid size.\n");
        return 0;
    }

    printf("Enter %d numbers: ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    int key;
    printf("Enter number to search: ");
    scanf("%d", &key);

    /* pos stays -1 if we never find the key */
    int pos = -1;
    for (int i = 0; i < n; i++) {
        if (arr[i] == key) {
            pos = i;     /* found it, remember the index */
            break;       /* stop searching early */
        }
    }

    if (pos == -1) {
        printf("%d not found in the array.\n", key);
    } else {
        printf("%d found at position %d.\n", key, pos);
    }

    return 0;
}
```

8. **Dry run** (array `[10, 25, 7, 42, 9]`, key `7`)

| Step | i | arr[i] | arr[i] == key? | pos | output |
|------|---|--------|----------------|-----|--------|
| 1 | 0 | 10 | no | -1 | — |
| 2 | 1 | 25 | no | -1 | — |
| 3 | 2 | 7 | yes | 2 | (break) |
| end | — | — | — | 2 | `7 found at position 2.` |

9. **Sample input / output**

```text
Enter number of elements: 5
Enter 5 numbers: 10 25 7 42 9
Enter number to search: 7
7 found at position 2.
```

10. **Watch out!** ⚠️
- Positions start at **0**, not 1 — `arr[0]` is the first box.
- Don't forget to set `pos = -1` *before* the loop, or you can't tell "not found".
- Use `&` in `scanf("%d", &arr[i])` — forgetting it crashes the program.
- Loop must stop at `i < n`, never `i <= n` (that reads a box that doesn't exist).

11. **Speed (complexity)**
We look at each box at most once, so in the worst case it's `n` checks → **O(n)** time (plain words: time grows in step with the list size). We use no extra storage that grows → **O(1)** extra space.

12. **Interview tip** 🎯
Mention that linear search works on *unsorted* data; if the array were sorted you'd suggest binary search (O(log n)) instead.

---

### Q54 — Frequency of an element

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
Given a list of numbers and one target value, count *how many times* the target appears.
Example: list `[3, 7, 3, 9, 3, 7]`, target `= 3` → output `3 appears 3 times`.

2. **Real-life analogy** 💡
Like counting how many red candies are in a mixed jar: you pick up each candy, and every time it's red you click your counter once. 🍬

3. **New ideas you'll meet here**
- **Counter variable** — a number we keep adding 1 to, here called `count`.
- **Increment (`count++`)** — a short way to write "add one to count".
- **for-loop** — repeat the check once per box (seen yesterday, used again).
- **Condition inside a loop** — only count when the box equals the target.

4. **The plan (in human words)**
   1. Read `n` and the array of numbers.
   2. Read the target value.
   3. Start `count = 0`.
   4. Walk through every box; each time the box equals the target, do `count++`.
   5. Print `count`.

5. **Diagram**

```mermaid
flowchart TD
    A["count = 0, i = 0"] --> B{"i &lt; n ?"}
    B -- no --> F["print count"]
    B -- yes --> C{"arr at i == target ?"}
    C -- yes --> D["count = count + 1"]
    C -- no --> E["i = i + 1"]
    D --> E
    E --> B
```

```text
Counting target = 3:

 index:   0    1    2    3    4    5
        +----+----+----+----+----+----+
 value: |  3 |  7 |  3 |  9 |  3 |  7 |
        +----+----+----+----+----+----+
           ^         ^         ^
        count goes 1 -> 2 -> 3
```

6. **Build it step by step**

Snippet 1 — the counting loop (assume array and target already read):

```c
    int count = 0;                   /* start the tally at zero */
    for (int i = 0; i < n; i++) {
        if (arr[i] == target) {
            count++;                 /* one more match found */
        }
    }
```

State for `[3,7,3,9,3,7]`, target `3`:

```text
i=0: 3==3 -> count=1
i=1: 7==3 -> no
i=2: 3==3 -> count=2
i=3: 9==3 -> no
i=4: 3==3 -> count=3
i=5: 7==3 -> no
```

Snippet 2 — print the result:

```c
    printf("%d appears %d time(s).\n", target, count);
```

Output:

```text
3 appears 3 time(s).
```

7. **Full program**

```c
#include <stdio.h>

#define MAX 100   /* safe upper limit on array size */

int main(void) {
    int arr[MAX];
    int n;

    printf("Enter number of elements: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid size.\n");
        return 0;
    }

    printf("Enter %d numbers: ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    int target;
    printf("Enter the element to count: ");
    scanf("%d", &target);

    /* count tallies how many boxes equal target */
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] == target) {
            count++;   /* found one more, add to tally */
        }
    }

    printf("%d appears %d time(s).\n", target, count);

    return 0;
}
```

8. **Dry run** (array `[3, 7, 3, 9, 3, 7]`, target `3`)

| Step | i | arr[i] | match? | count |
|------|---|--------|--------|-------|
| 1 | 0 | 3 | yes | 1 |
| 2 | 1 | 7 | no | 1 |
| 3 | 2 | 3 | yes | 2 |
| 4 | 3 | 9 | no | 2 |
| 5 | 4 | 3 | yes | 3 |
| 6 | 5 | 7 | no | 3 |
| end | — | — | — | 3 |

9. **Sample input / output**

```text
Enter number of elements: 6
Enter 6 numbers: 3 7 3 9 3 7
Enter the element to count: 3
3 appears 3 time(s).
```

10. **Watch out!** ⚠️
- Start `count` at `0`, not `1` — otherwise you over-count by one.
- A frequency of `0` is a valid, correct answer (the element simply isn't there).
- Keep counting the *whole* array — do not `break` early, since the value may appear again later.

11. **Speed (complexity)**
One pass over the array → **O(n)** time (we touch each box once). Only a single counter is added → **O(1)** extra space.

12. **Interview tip** 🎯
If they ask for the frequency of *every* element at once, suggest a hash map / count array instead of re-scanning per value.

---

### Q55 — Second largest element

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
Find the **second biggest** number in the list (the runner-up). Equal copies of the biggest do not count as second.
Example: list `[12, 35, 1, 35, 10, 30]` → biggest is `35`, second largest is `30`.

2. **Real-life analogy** 💡
In a race, the first person to cross is the winner (largest), and the *next* person is the runner-up (second largest). You keep your eyes on the top two as runners finish. 🏃

3. **New ideas you'll meet here**
- **Tracking two "best" values** — two memories, `largest` and `second`, that we keep updating.
- **`INT_MIN`** — a special "smallest possible number" from `<limits.h>` we use as a starting "nothing yet" marker, so any real value beats it.
- **Else-if chain** — checking several cases in order, only one of which runs.
- **Strictly greater (`>`)** — bigger but *not* equal, used to skip duplicate copies of the largest.

4. **The plan (in human words)**
   1. Read `n` and the array.
   2. Set `largest = INT_MIN` and `second = INT_MIN` (both mean "nothing seen yet").
   3. For each number:
      - If it is bigger than `largest`: the old `largest` becomes `second`, and this number becomes the new `largest`.
      - Else if it is smaller than `largest` but bigger than `second`: it becomes the new `second`.
   4. After the loop, if `second` is still `INT_MIN`, there is no distinct second largest; otherwise print `second`.

5. **Diagram**

```mermaid
flowchart TD
    A["largest = INT_MIN, second = INT_MIN, i = 0"] --> B{"i &lt; n ?"}
    B -- no --> G{"second == INT_MIN ?"}
    B -- yes --> C{"arr at i &gt; largest ?"}
    C -- yes --> D["second = largest, largest = arr at i"]
    C -- no --> E{"arr at i &gt; second AND arr at i not equal largest ?"}
    E -- yes --> F["second = arr at i"]
    E -- no --> H["i = i + 1"]
    D --> H
    F --> H
    H --> B
    G -- yes --> I["print no second largest"]
    G -- no --> J["print second"]
```

```text
Array: [12, 35, 1, 35, 10, 30]

 index:   0    1    2    3    4    5
        +----+----+----+----+----+----+
 value: | 12 | 35 |  1 | 35 | 10 | 30 |
        +----+----+----+----+----+----+

 largest ends at 35, second ends at 30
```

6. **Build it step by step**

Snippet 1 — set up the two trackers:

```c
#include <limits.h>   /* gives us INT_MIN, the smallest int value */

    int largest = INT_MIN;   /* "no biggest seen yet" */
    int second  = INT_MIN;   /* "no runner-up seen yet" */
```

Snippet 2 — update them for each number:

```c
    for (int i = 0; i < n; i++) {
        if (arr[i] > largest) {
            second  = largest;   /* old champ becomes runner-up */
            largest = arr[i];    /* new champ */
        } else if (arr[i] > second && arr[i] != largest) {
            second = arr[i];     /* better runner-up, but not a tie with champ */
        }
    }
```

Walk for `[12, 35, 1, 35, 10, 30]`:

```text
start: largest=MIN, second=MIN
12 > MIN          -> largest=12, second=MIN
35 > 12           -> largest=35, second=12
 1 not > 35; 1>12? no
35 not > 35; (35>12 but ==largest) skip
10 not > 35; 10>12? no
30 not > 35; 30>12 and !=35 -> second=30
result: largest=35, second=30
```

7. **Full program**

```c
#include <stdio.h>
#include <limits.h>   /* for INT_MIN */

#define MAX 100       /* array capacity guard */

int main(void) {
    int arr[MAX];
    int n;

    printf("Enter number of elements: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid size.\n");
        return 0;
    }

    printf("Enter %d numbers: ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    /* INT_MIN means "no value recorded yet" */
    int largest = INT_MIN;
    int second  = INT_MIN;

    for (int i = 0; i < n; i++) {
        if (arr[i] > largest) {
            second  = largest;   /* previous largest steps down to second */
            largest = arr[i];    /* this value is the new largest */
        } else if (arr[i] > second && arr[i] != largest) {
            /* not the biggest, but a better runner-up (and not a tie) */
            second = arr[i];
        }
    }

    if (second == INT_MIN) {
        printf("No distinct second largest element.\n");
    } else {
        printf("Largest = %d, Second largest = %d.\n", largest, second);
    }

    return 0;
}
```

8. **Dry run** (array `[12, 35, 1, 35, 10, 30]`)

| Step | i | arr[i] | branch taken | largest | second |
|------|---|--------|--------------|---------|--------|
| start | — | — | — | INT_MIN | INT_MIN |
| 1 | 0 | 12 | > largest | 12 | INT_MIN |
| 2 | 1 | 35 | > largest | 35 | 12 |
| 3 | 2 | 1 | none | 35 | 12 |
| 4 | 3 | 35 | none (== largest) | 35 | 12 |
| 5 | 4 | 10 | none | 35 | 12 |
| 6 | 5 | 30 | > second, != largest | 35 | 30 |

9. **Sample input / output**

```text
Enter number of elements: 6
Enter 6 numbers: 12 35 1 35 10 30
Largest = 35, Second largest = 30.
```

10. **Watch out!** ⚠️
- Handle **duplicates of the max**: the `arr[i] != largest` check stops `35, 35` from making `35` its own second.
- If all numbers are equal (e.g. `[5, 5, 5]`), there is no distinct second largest — print a clear message.
- Start both trackers at `INT_MIN`, never `0` — arrays can hold negative numbers.
- Don't sort just to grab the second element if the interviewer wants the optimal single-pass answer.

11. **Speed (complexity)**
Just one walk through the array → **O(n)** time (much faster than sorting, which is O(n log n)). Two extra variables → **O(1)** extra space.

12. **Interview tip** 🎯
Lead with the single-pass two-variable method and explicitly mention the duplicate-of-max edge case — it's the trap interviewers love.

---

### Q56 — Find duplicates in array

> Companies: Amazon, Deloitte, Capgemini

1. **What is it asking?**
Print the values that appear **more than once** in the list, each reported just once.
Example: list `[4, 2, 4, 7, 2, 9]` → duplicates are `4` and `2`.

2. **Real-life analogy** 💡
Like checking a guest list for the same name written twice — you go through every name and compare it with the names before it. 📝

3. **New ideas you'll meet here**
- **Nested loop** — a loop inside another loop; the outer picks a box, the inner compares it with other boxes.
- **Outer index `i` and inner index `j`** — two counters running at the same time, one for each loop.
- **"Already reported" guard** — a small inner check so we don't print the same duplicate twice.
- **`break`** — leave a loop early once we've decided something.

4. **The plan (in human words)**
   1. Read `n` and the array.
   2. For each box `i` from left to right (outer loop):
      - First check if `arr[i]` already appeared *earlier* (any `j < i` equal to it). If yes, it was already reported, so skip it.
      - Otherwise, look ahead (any `j > i`): if some later box equals `arr[i]`, then `arr[i]` is a duplicate — print it once.

5. **Diagram**

```mermaid
flowchart TD
    A["i = 0"] --> B{"i &lt; n ?"}
    B -- no --> Z["done"]
    B -- yes --> C["seenBefore = check j &lt; i equal to arr at i"]
    C --> D{"seenBefore ?"}
    D -- yes --> H["i = i + 1"]
    D -- no --> E["hasLater = check j &gt; i equal to arr at i"]
    E --> F{"hasLater ?"}
    F -- yes --> G["print arr at i as duplicate"]
    F -- no --> H
    G --> H
    H --> B
```

```text
Array: [4, 2, 4, 7, 2, 9]

 index:   0    1    2    3    4    5
        +----+----+----+----+----+----+
 value: |  4 |  2 |  4 |  7 |  2 |  9 |
        +----+----+----+----+----+----+
           ^----+----^   (4 repeats: index 0 and 2)
                ^----+----+----^ (2 repeats: index 1 and 4)
```

6. **Build it step by step**

Snippet 1 — skip values already reported earlier:

```c
    for (int i = 0; i < n; i++) {
        int seenBefore = 0;            /* flag: did arr[i] appear earlier? */
        for (int j = 0; j < i; j++) {  /* look only to the LEFT of i */
            if (arr[j] == arr[i]) {
                seenBefore = 1;
                break;                 /* one match left of us is enough */
            }
        }
        if (seenBefore) {
            continue;                  /* already handled this value, skip */
        }
        /* ... look ahead next ... */
    }
```

Snippet 2 — look ahead for a later copy and print:

```c
        int hasLater = 0;                  /* flag: a copy to the RIGHT? */
        for (int j = i + 1; j < n; j++) {  /* look only to the RIGHT */
            if (arr[j] == arr[i]) {
                hasLater = 1;
                break;
            }
        }
        if (hasLater) {
            printf("%d ", arr[i]);         /* it's a duplicate, print once */
        }
```

Walk for `[4, 2, 4, 7, 2, 9]`:

```text
i=0 (4): nothing left; right has 4 at j=2 -> print 4
i=1 (2): nothing left; right has 2 at j=4 -> print 2
i=2 (4): left has 4 at j=0 -> seenBefore, skip
i=3 (7): no left match; no right match -> not a dup
i=4 (2): left has 2 at j=1 -> seenBefore, skip
i=5 (9): no match -> not a dup
printed: 4 2
```

7. **Full program**

```c
#include <stdio.h>

#define MAX 100   /* array capacity guard */

int main(void) {
    int arr[MAX];
    int n;

    printf("Enter number of elements: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid size.\n");
        return 0;
    }

    printf("Enter %d numbers: ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    printf("Duplicate elements: ");
    int found = 0;   /* did we print at least one duplicate? */

    for (int i = 0; i < n; i++) {
        /* Step 1: skip if this value already appeared to the LEFT */
        int seenBefore = 0;
        for (int j = 0; j < i; j++) {
            if (arr[j] == arr[i]) {
                seenBefore = 1;
                break;
            }
        }
        if (seenBefore) {
            continue;   /* already reported this value once */
        }

        /* Step 2: is there a copy to the RIGHT? then it's a duplicate */
        int hasLater = 0;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] == arr[i]) {
                hasLater = 1;
                break;
            }
        }
        if (hasLater) {
            printf("%d ", arr[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("none");
    }
    printf("\n");

    return 0;
}
```

8. **Dry run** (array `[4, 2, 4, 7, 2, 9]`)

| Step | i | arr[i] | seenBefore? | hasLater? | output so far |
|------|---|--------|-------------|-----------|---------------|
| 1 | 0 | 4 | no | yes (j=2) | `4 ` |
| 2 | 1 | 2 | no | yes (j=4) | `4 2 ` |
| 3 | 2 | 4 | yes (j=0) | skipped | `4 2 ` |
| 4 | 3 | 7 | no | no | `4 2 ` |
| 5 | 4 | 2 | yes (j=1) | skipped | `4 2 ` |
| 6 | 5 | 9 | no | no | `4 2 ` |

9. **Sample input / output**

```text
Enter number of elements: 6
Enter 6 numbers: 4 2 4 7 2 9
Duplicate elements: 4 2 
```

10. **Watch out!** ⚠️
- Without the "seenBefore" check, a value appearing 3 times would print multiple times — guard against that.
- The inner loops must use the right ranges: `j < i` for the left, `j = i + 1` for the right.
- Always handle the "no duplicates" case so the output isn't an awkward empty line.
- `continue` jumps to the *next* `i`; don't confuse it with `break` (which would exit the loop entirely).

11. **Speed (complexity)**
Two nested loops mean roughly `n × n` comparisons → **O(n²)** time (in plain words: for each box we may scan the whole list, so it slows down quickly for big lists). Only a couple of flags → **O(1)** extra space.

12. **Interview tip** 🎯
Say this O(n²) version is fine for small inputs, then offer the O(n) upgrade using a count array or hash set — interviewers love hearing the faster follow-up.

---

## ✅ Recap

- **Linear search** walks the list box by box until it finds the key — O(n), great for unsorted data.
- **Frequency** uses one counter and a full pass to tally how many times a value appears — O(n).
- **Second largest** tracks two "best" values in a single pass and carefully handles duplicates of the max — O(n).
- **Find duplicates** uses a nested loop with a "seen before" guard so each repeated value prints once — O(n²), upgradable with a count array.
- Big idea for the day: a **for-loop visits each box**, and a **nested loop compares boxes with each other**. Master these two shapes and array problems get easy. 💪

Next: [Day 15](../docs/day15.md)
