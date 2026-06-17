# Day 18 — Sorting & searching

Today we learn how to put a bunch of numbers in order (that's **sorting** — arranging things from small to big or big to small) and how to quickly find a number in a list that is already in order (that's **searching**). 🔍 Interviewers love these because almost every real program — phone contacts, online shopping, leaderboards — sorts and searches all the time, and they reveal whether you really understand loops and arrays.

## 🎯 What you'll learn today

- **Bubble sort** — the simplest way to sort by repeatedly swapping neighbours.
- **Selection sort** — sorting by always picking the smallest leftover and placing it.
- **Binary search** — a super-fast way to find a number in a sorted list by halving the search each time.
- **Sorting in descending order** — putting numbers from biggest to smallest.
- Helper ideas: arrays, array index, for-loops, nested loops, swapping two values, comparisons, and "Big-O" speed.

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q69 | Bubble sort | Amazon, Deloitte, Capgemini | [`src/day18/q69_bubble_sort.c`](../src/day18/q69_bubble_sort.c) |
| Q70 | Selection sort | Amazon, Deloitte, Capgemini | [`src/day18/q70_selection_sort.c`](../src/day18/q70_selection_sort.c) |
| Q71 | Binary search | Amazon, Deloitte, Capgemini | [`src/day18/q71_binary_search.c`](../src/day18/q71_binary_search.c) |
| Q72 | Sort array in descending order | Amazon, Deloitte, Capgemini | [`src/day18/q72_sort_descending.c`](../src/day18/q72_sort_descending.c) |

---

### Q69 — Bubble sort

> Companies: Amazon, Deloitte, Capgemini

1. **What is it asking?** — Take a list of numbers and rearrange them from smallest to largest. Example: input `5 1 4 2` → output `1 2 4 5`. An **array** is just a row of boxes that each hold one number, stored next to each other.

2. **Real-life analogy** 💡 — Imagine bubbles in a fizzy drink: the lightest bubble keeps floating up to the top. In bubble sort, the biggest number keeps "bubbling" to the end of the list, one neighbour-swap at a time. 🫧

3. **New ideas you'll meet here**
   - **Array** — a row of numbered boxes holding our numbers.
   - **Array index** — the box number; the first box is box 0, the next is box 1, and so on (computers start counting at 0).
   - **for-loop** — a way to repeat something a set number of times.
   - **Nested loop** — a loop inside another loop; the inside one runs fully every time the outside one takes one step.
   - **Comparison** — checking if one number is bigger than another using `>`.
   - **Swap** — exchanging the contents of two boxes using a spare box (a temporary variable).
   - **Temporary variable** — an extra box we borrow for a moment to hold a value while we move things around.

4. **The plan (in human words)**
   1. Read how many numbers there are, call it `n`, then read the numbers into the array.
   2. Walk through the list comparing each box with the box next to it.
   3. If the left number is bigger than the right number, swap them.
   4. After one full walk, the biggest number has bubbled to the far right and is "locked in".
   5. Repeat the walk, each time ignoring the locked-in numbers at the end.
   6. When no more swaps are needed, everything is sorted. Print it.

5. **Diagram**

```mermaid
flowchart TD
    A["Start: read n and the array"] --> B["i goes from 0 to n minus 2"]
    B --> C["j goes from 0 to n minus 2 minus i"]
    C --> D{"arr at j &gt; arr at j plus 1 ?"}
    D -- yes --> E["swap arr at j and arr at j plus 1"]
    D -- no --> F["move to next j"]
    E --> F
    F --> G{"more j left ?"}
    G -- yes --> C
    G -- no --> H{"more i left ?"}
    H -- yes --> B
    H -- no --> I["Print sorted array"]
```

Here is the array drawn as boxes with their index numbers underneath:

```text
 values:  5   1   4   2
 index:   0   1   2   3
```

6. **Build it step by step**

First, read the numbers into the array:

```c
#include <stdio.h>
#define MAX 100              /* the most numbers we allow */

int main(void) {
    int arr[MAX];            /* our row of boxes */
    int n;                   /* how many numbers */

    printf("How many numbers? ");
    scanf("%d", &n);         /* read the count first */

    for (int i = 0; i < n; i++) {   /* fill each box */
        scanf("%d", &arr[i]);
    }
    return 0;
}
```

For input `4` then `5 1 4 2`, the boxes now hold:

```text
 arr: [5][1][4][2]   n = 4
```

Next, add the swapping logic with two loops:

```c
    for (int i = 0; i < n - 1; i++) {           /* one pass per round */
        for (int j = 0; j < n - 1 - i; j++) {   /* compare neighbours */
            if (arr[j] > arr[j + 1]) {          /* left bigger? swap! */
                int temp = arr[j];              /* borrow a box */
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
```

After the first full pass on `5 1 4 2`, the biggest (5) bubbles to the end:

```text
 after pass 1: [1][4][2][5]   <- 5 is now locked at the right
```

Finally, print the sorted result:

```c
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
```

```text
 1 2 4 5
```

7. **Full program**

> 📂 Also saved as [`src/day18/q69_bubble_sort.c`](../src/day18/q69_bubble_sort.c)

```c
#include <stdio.h>
#define MAX 100              /* the most numbers we allow */

/* Bubble sort: repeatedly swap neighbours so big numbers bubble to the end. */
int main(void) {
    int arr[MAX];            /* our row of boxes */
    int n;                   /* how many numbers the user will enter */

    printf("How many numbers? ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Please enter a count between 1 and %d.\n", MAX);
        return 0;            /* stop safely if the count is silly */
    }

    printf("Enter %d numbers: ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);   /* fill each box */
    }

    /* Outer loop: each round locks one more biggest number at the right. */
    for (int i = 0; i < n - 1; i++) {
        /* Inner loop: compare each neighbour pair that is not yet locked. */
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {   /* out of order? swap them */
                int temp = arr[j];       /* temporary box holds the value */
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    printf("Sorted (ascending): ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}
```

8. **Dry run** (input `5 1 4 2`, watching the inner loop on the very first pass, `i = 0`)

| Step | j | compare | swap? | array after |
|------|---|---------|-------|-------------|
| 1 | 0 | 5 > 1 | yes | 1 5 4 2 |
| 2 | 1 | 5 > 4 | yes | 1 4 5 2 |
| 3 | 2 | 5 > 2 | yes | 1 4 2 5 |
| later passes | — | fix 4 and 2 | yes | 1 2 4 5 |

9. **Sample input / output**

```text
How many numbers? 4
Enter 4 numbers: 5 1 4 2
Sorted (ascending): 1 2 4 5
```

10. **Watch out!** ⚠️
    - The inner loop must stop at `n - 1 - i`, not `n`, or `arr[j + 1]` reads a box that does not exist.
    - You need a `temp` box to swap — writing `arr[j] = arr[j+1]` first would erase the value you still need.
    - Indexes go from `0` to `n - 1`; box `n` does not exist.

11. **Speed (complexity)** — For each of about `n` passes we look at about `n` pairs, so it's `n` times `n` work: **O(n squared)** time. That's slow for big lists. We use no extra list, just one `temp` box, so space is **O(1)**.

12. **Interview tip** 🎯 — Mention you can add a "did I swap this pass?" flag to stop early when the list is already sorted (best case O(n)).

---

### Q70 — Selection sort

> Companies: Amazon, Deloitte, Capgemini

1. **What is it asking?** — Sort numbers smallest to largest by repeatedly finding the smallest leftover number and putting it in its correct place. Example: input `5 1 4 2` → output `1 2 4 5`.

2. **Real-life analogy** 💡 — Picking a sports team: you scan everyone, pick the very best player, line them up first; then from the rest pick the next best, and so on. You "select" the smallest each round. 🏅

3. **New ideas you'll meet here**
   - **Tracking a position** — remembering the index of the smallest number found so far (we call it `minIndex`).
   - **Nested loop** — outer loop fixes the spot to fill; inner loop searches the rest for the smallest.
   - **Swap** — once the smallest is found, swap it into the current spot.
   - **Comparison `<`** — checking if a number is smaller than the current smallest.

4. **The plan (in human words)**
   1. Read `n` and the array.
   2. For each position `i` from the left, assume the number there is the smallest so far.
   3. Look through all numbers to the right of `i`; if any is smaller, remember its index.
   4. After looking, swap the true smallest into position `i`.
   5. Move `i` one step right and repeat. The left part is always sorted.
   6. Print the array.

5. **Diagram**

```mermaid
flowchart TD
    A["Start: read n and array"] --> B["i goes from 0 to n minus 2"]
    B --> C["minIndex = i"]
    C --> D["j goes from i plus 1 to n minus 1"]
    D --> E{"arr at j &lt; arr at minIndex ?"}
    E -- yes --> F["minIndex = j"]
    E -- no --> G["next j"]
    F --> G
    G --> H{"more j ?"}
    H -- yes --> D
    H -- no --> I["swap arr at i and arr at minIndex"]
    I --> J{"more i ?"}
    J -- yes --> B
    J -- no --> K["Print sorted array"]
```

```text
 values:  5   1   4   2
 index:   0   1   2   3
          ^ position i we are filling
```

6. **Build it step by step**

Find the smallest in the whole list once:

```c
    int minIndex = 0;                 /* assume box 0 is smallest */
    for (int j = 1; j < n; j++) {
        if (arr[j] < arr[minIndex]) { /* found a smaller one? */
            minIndex = j;             /* remember where it is */
        }
    }
```

For `5 1 4 2`, the smallest is `1` at index `1`, so `minIndex = 1`:

```text
 arr: [5][1][4][2]   minIndex = 1  (value 1)
```

Now wrap it in an outer loop and swap into place:

```c
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;                     /* smallest in the leftover part */
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        int temp = arr[i];                    /* swap smallest into spot i */
        arr[i] = arr[minIndex];
        arr[minIndex] = temp;
    }
```

After `i = 0`, the smallest (1) sits at the front:

```text
 after i=0: [1][5][4][2]
```

7. **Full program**

> 📂 Also saved as [`src/day18/q70_selection_sort.c`](../src/day18/q70_selection_sort.c)

```c
#include <stdio.h>
#define MAX 100              /* most numbers allowed */

/* Selection sort: each round pick the smallest leftover and place it. */
int main(void) {
    int arr[MAX];
    int n;

    printf("How many numbers? ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Please enter a count between 1 and %d.\n", MAX);
        return 0;
    }

    printf("Enter %d numbers: ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    /* Outer loop: i is the spot we want to fill with the next smallest. */
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;            /* start by guessing arr[i] is smallest */
        /* Inner loop: search the unsorted right side for a smaller value. */
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;        /* remember the smaller one's index */
            }
        }
        /* Put the true smallest into position i by swapping. */
        int temp = arr[i];
        arr[i] = arr[minIndex];
        arr[minIndex] = temp;
    }

    printf("Sorted (ascending): ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}
```

8. **Dry run** (input `5 1 4 2`)

| Step | i | minIndex found | swap | array after |
|------|---|----------------|------|-------------|
| 1 | 0 | 1 (value 1) | 5 ↔ 1 | 1 5 4 2 |
| 2 | 1 | 3 (value 2) | 5 ↔ 2 | 1 2 4 5 |
| 3 | 2 | 2 (value 4) | none | 1 2 4 5 |

9. **Sample input / output**

```text
How many numbers? 4
Enter 4 numbers: 5 1 4 2
Sorted (ascending): 1 2 4 5
```

10. **Watch out!** ⚠️
    - The inner loop starts at `i + 1`, not `0`, because everything before `i` is already sorted.
    - Reset `minIndex = i` at the start of each outer round, not just once.
    - Don't forget the swap after the inner loop ends.

11. **Speed (complexity)** — Like bubble sort, we look at roughly `n` numbers `n` times: **O(n squared)** time. But it does at most `n` swaps, so it's handy when swapping is expensive. Space is **O(1)**.

12. **Interview tip** 🎯 — Say "selection sort minimises swaps (one per pass), unlike bubble sort which may swap many times."

---

### Q71 — Binary search

> Companies: Amazon, Deloitte, Capgemini

1. **What is it asking?** — Given a list that is **already sorted** smallest to largest, find the position of a target number quickly. Example: list `1 2 4 5 7`, target `5` → found at index `3`. If the target is missing, say "not found".

2. **Real-life analogy** 💡 — Finding a word in a dictionary: you open the middle, see if your word comes before or after, then throw away the half it can't be in, and repeat. 📖 You never read every page.

3. **New ideas you'll meet here**
   - **Sorted list requirement** — binary search only works if numbers are already in order.
   - **low and high** — two markers for the leftmost and rightmost boxes still being searched.
   - **mid** — the middle box between `low` and `high`, found by `(low + high) / 2`.
   - **while-loop** — repeat as long as a condition is true (here, while there's still a range to search).
   - **Halving** — each step throws away half the remaining boxes.

4. **The plan (in human words)**
   1. Read `n`, the sorted numbers, and the target to find.
   2. Set `low = 0` and `high = n - 1` (the whole list).
   3. Find `mid`, the middle index.
   4. If `arr[mid]` equals the target, we found it — print the index and stop.
   5. If the target is bigger, the answer must be to the right, so set `low = mid + 1`.
   6. If the target is smaller, look left, so set `high = mid - 1`.
   7. Repeat until found or `low` passes `high` (then it's not there).

5. **Diagram**

```mermaid
flowchart TD
    A["Start: low = 0, high = n minus 1"] --> B{"low &lt;= high ?"}
    B -- no --> C["Print not found"]
    B -- yes --> D["mid = low plus high then divide by 2"]
    D --> E{"arr at mid == target ?"}
    E -- yes --> F["Print found at mid, stop"]
    E -- no --> G{"arr at mid &lt; target ?"}
    G -- yes --> H["low = mid plus 1"]
    G -- no --> I["high = mid minus 1"]
    H --> B
    I --> B
```

```text
 values:  1   2   4   5   7      target = 5
 index:   0   1   2   3   4
         low         mid     high   (first step: mid index 2, value 4)
```

6. **Build it step by step**

Set up the two markers and the middle:

```c
    int low = 0;
    int high = n - 1;
    int mid = (low + high) / 2;   /* middle box index */
```

For list `1 2 4 5 7` (n = 5), first `mid = (0 + 4) / 2 = 2`, value `4`:

```text
 low=0  high=4  mid=2  arr[mid]=4
```

Now loop and shrink the range toward the target `5`:

```c
    int found = -1;                 /* -1 means "not found yet" */
    while (low <= high) {
        mid = (low + high) / 2;
        if (arr[mid] == target) {   /* exact match */
            found = mid;
            break;                  /* stop the loop */
        } else if (arr[mid] < target) {
            low = mid + 1;          /* answer is to the right */
        } else {
            high = mid - 1;         /* answer is to the left */
        }
    }
```

Trace for target `5`: `4 < 5` → `low = 3`; new `mid = 3`, value `5` → match at index 3.

```text
 step 1: mid=2 value=4  -> go right, low=3
 step 2: mid=3 value=5  -> found at index 3
```

7. **Full program**

> 📂 Also saved as [`src/day18/q71_binary_search.c`](../src/day18/q71_binary_search.c)

```c
#include <stdio.h>
#define MAX 100              /* most numbers allowed */

/* Binary search: find a target in a SORTED array by halving the range. */
int main(void) {
    int arr[MAX];
    int n;
    int target;

    printf("How many numbers (sorted ascending)? ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Please enter a count between 1 and %d.\n", MAX);
        return 0;
    }

    printf("Enter %d sorted numbers: ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    printf("Number to find: ");
    scanf("%d", &target);

    int low = 0;             /* leftmost box still in play */
    int high = n - 1;        /* rightmost box still in play */
    int found = -1;          /* will hold the index, or stay -1 if missing */

    while (low <= high) {
        int mid = (low + high) / 2;   /* middle box of the current range */
        if (arr[mid] == target) {
            found = mid;              /* hit! remember where */
            break;
        } else if (arr[mid] < target) {
            low = mid + 1;            /* target is bigger, search right half */
        } else {
            high = mid - 1;           /* target is smaller, search left half */
        }
    }

    if (found != -1) {
        printf("Found %d at index %d.\n", target, found);
    } else {
        printf("%d is not in the list.\n", target);
    }
    return 0;
}
```

8. **Dry run** (list `1 2 4 5 7`, target `5`)

| Step | low | high | mid | arr[mid] | action |
|------|-----|------|-----|----------|--------|
| 1 | 0 | 4 | 2 | 4 | 4 < 5, go right, low = 3 |
| 2 | 3 | 4 | 3 | 5 | match! found = 3 |

9. **Sample input / output**

```text
How many numbers (sorted ascending)? 5
Enter 5 sorted numbers: 1 2 4 5 7
Number to find: 5
Found 5 at index 3.
```

10. **Watch out!** ⚠️
    - The list **must be sorted** first, or binary search gives wrong answers.
    - Use `low <= high` (with the `=`), or you can miss a one-element range.
    - Update `low = mid + 1` / `high = mid - 1` (the `+1` / `-1` matters), or the loop can get stuck forever.

11. **Speed (complexity)** — Each step throws away half the boxes, so for `n` numbers it takes only about `log base 2 of n` steps — for a million numbers that's about 20 checks. **O(log n)** time, **O(1)** space. Very fast! ⚡

12. **Interview tip** 🎯 — To avoid overflow on huge inputs, compute `mid = low + (high - low) / 2` instead of `(low + high) / 2`.

---

### Q72 — Sort array in descending order

> Companies: Amazon, Deloitte, Capgemini

1. **What is it asking?** — Sort numbers from biggest to smallest (the opposite of ascending). Example: input `5 1 4 2` → output `5 4 2 1`.

2. **Real-life analogy** 💡 — A game leaderboard: the highest score sits on top, then the next, down to the lowest. We want biggest first. 🏆

3. **New ideas you'll meet here**
   - **Flipping the comparison** — to get biggest-first, swap when the left number is *smaller* than the right (`<` instead of `>`).
   - **Reusing bubble sort** — it's the same loops as Q69, with one sign changed.
   - **Swap** and **temporary variable** — same exchange trick as before.

4. **The plan (in human words)**
   1. Read `n` and the array.
   2. Walk neighbour pairs just like bubble sort.
   3. This time, if the left number is **smaller** than the right, swap them — so big numbers move left.
   4. After each pass the smallest number sinks to the right end.
   5. Repeat for all passes, then print biggest-to-smallest.

5. **Diagram**

```mermaid
flowchart TD
    A["Start: read n and array"] --> B["i goes from 0 to n minus 2"]
    B --> C["j goes from 0 to n minus 2 minus i"]
    C --> D{"arr at j &lt; arr at j plus 1 ?"}
    D -- yes --> E["swap arr at j and arr at j plus 1"]
    D -- no --> F["next j"]
    E --> F
    F --> G{"more j ?"}
    G -- yes --> C
    G -- no --> H{"more i ?"}
    H -- yes --> B
    H -- no --> I["Print descending array"]
```

```text
 before:  5   1   4   2
 index:   0   1   2   3
 after:   5   4   2   1   (biggest first)
```

6. **Build it step by step**

Start from the ascending bubble sort but flip the test to `<`:

```c
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] < arr[j + 1]) {   /* left SMALLER? swap to push big left */
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
```

After the first pass on `5 1 4 2`, the smallest (1) sinks to the right:

```text
 after pass 1: [5][4][2][1]
```

Then print as usual:

```c
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
```

```text
 5 4 2 1
```

7. **Full program**

> 📂 Also saved as [`src/day18/q72_sort_descending.c`](../src/day18/q72_sort_descending.c)

```c
#include <stdio.h>
#define MAX 100              /* most numbers allowed */

/* Descending sort: bubble sort, but swap when the left value is SMALLER. */
int main(void) {
    int arr[MAX];
    int n;

    printf("How many numbers? ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Please enter a count between 1 and %d.\n", MAX);
        return 0;
    }

    printf("Enter %d numbers: ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    /* Same loops as bubble sort, but the comparison is flipped to '<'. */
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] < arr[j + 1]) {   /* smaller on the left? push it right */
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    printf("Sorted (descending): ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}
```

8. **Dry run** (input `5 1 4 2`, first pass `i = 0`)

| Step | j | compare | swap? | array after |
|------|---|---------|-------|-------------|
| 1 | 0 | 5 < 1 ? no | no | 5 1 4 2 |
| 2 | 1 | 1 < 4 ? yes | yes | 5 4 1 2 |
| 3 | 2 | 1 < 2 ? yes | yes | 5 4 2 1 |
| later | — | already ordered | no | 5 4 2 1 |

9. **Sample input / output**

```text
How many numbers? 4
Enter 4 numbers: 5 1 4 2
Sorted (descending): 5 4 2 1
```

10. **Watch out!** ⚠️
    - The only change from ascending bubble sort is `<` instead of `>` — don't accidentally flip the swap too.
    - Keep the inner bound at `n - 1 - i` to avoid reading past the last box.
    - Still need the `temp` box for the swap.

11. **Speed (complexity)** — Same as bubble sort: **O(n squared)** time, **O(1)** space.

12. **Interview tip** 🎯 — Point out that any ascending sort becomes descending by just reversing the comparison sign — show you understand *why*, not just memorising.

---

## ✅ Recap

- **Bubble sort** and **selection sort** both sort in **O(n squared)** time; bubble swaps neighbours, selection picks the smallest each round (fewer swaps).
- **Binary search** finds a value in a **sorted** list in **O(log n)** time by halving the range — super fast, but the list must be sorted first.
- To sort **descending**, take an ascending sort and just flip the comparison sign.
- The same toolbox keeps coming back: arrays, indexes, for-loops, nested loops, comparisons, and the `temp`-box swap.

Next: [Day 19](../docs/day19.md) →
