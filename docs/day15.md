# Day 15 — Arrays (part 3): rearranging elements

Welcome to Day 15! 🎉 Today we learn how to **rearrange** the numbers that live inside an array — flipping them around, sliding them sideways, and pushing some of them to the back. These tricks come up *all the time* in interviews at Amazon, TCS, Infosys, Wipro and more, because they test whether you can move data around **without wasting extra memory**.

An **array** is just a row of labelled boxes that all hold the same kind of thing (here, whole numbers). Each box has an **index** — its position number, starting at `0`. By the end of today you'll be able to reverse a row, spin it left or right, and sweep all the zeroes to the end. Let's go! 🚀

## 🎯 What you'll learn today

- **Two-pointer trick** — using two markers that walk toward each other from both ends.
- **Swap** — exchanging the contents of two boxes using a temporary helper box.
- **Rotation** — sliding every element sideways, with the one that falls off wrapping around.
- **Modulo `%` (remainder)** — using "the leftover after division" to keep a rotation count small.
- **The "write pointer" pattern** — one marker remembers where the next good value should land.
- **Keeping order stable** — rearranging while not shuffling the elements we keep.

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q57 | Reverse array | Amazon, Deloitte, Capgemini | [`src/day15/q57_reverse_array.c`](../src/day15/q57_reverse_array.c) |
| Q58 | Rotate array left | Amazon, Deloitte, Capgemini | [`src/day15/q58_rotate_array_left.c`](../src/day15/q58_rotate_array_left.c) |
| Q59 | Rotate array right | Amazon, Deloitte, Capgemini | [`src/day15/q59_rotate_array_right.c`](../src/day15/q59_rotate_array_right.c) |
| Q60 | Move zeroes to end | TCS, Infosys, Wipro | [`src/day15/q60_move_zeroes_to_end.c`](../src/day15/q60_move_zeroes_to_end.c) |

---

### Q57 — Reverse array

> Companies: Amazon, Deloitte, Capgemini

1. **What is it asking?** — Take a row of numbers and flip it back-to-front so the last number becomes first and the first becomes last. Example: input `1 2 3 4 5` → output `5 4 3 2 1`.

2. **Real-life analogy** 💡 — Imagine a line of kids holding hands for a photo. To reverse the line, the kid at the very front and the kid at the very back swap places, then the next pair from each end swap, and so on until you reach the middle.

3. **New ideas you'll meet here**
   - **Array index** — the position number of a box; the first box is index `0`, the last is index `n - 1`.
   - **Two pointers** — two little markers (we call them `left` and `right`) that start at the two ends and walk toward each other.
   - **Swap** — trading what's in two boxes; you need a **temporary** box so nothing gets lost while trading.
   - **while-loop** — repeat a block of steps as long as a condition is still true.

4. **The plan (in human words)**
   1. Put a marker `left` on the first box (index `0`).
   2. Put a marker `right` on the last box (index `n - 1`).
   3. While `left` is still before `right`: swap the two boxes they point at.
   4. Move `left` one step forward and `right` one step backward.
   5. When the markers meet (or cross), the array is fully reversed.

5. **Diagram**

```mermaid
flowchart TD
    A["left = 0 and right = n minus 1"] --> B{"left &lt; right ?"}
    B -- no --> F["Done, print array"]
    B -- yes --> C["swap arr at left with arr at right"]
    C --> D["left = left plus 1"]
    D --> E["right = right minus 1"]
    E --> B
```

```text
Index:   0    1    2    3    4
Value:  [1]  [2]  [3]  [4]  [5]
         ^                   ^
       left                right     swap these two ends, then step inward
```

6. **Build it step by step**

Snippet 1 — read how many numbers, then read them into boxes:

```c
int arr[MAX];
int n;
scanf("%d", &n);              /* how many numbers */
for (int i = 0; i < n; i++) {
    scanf("%d", &arr[i]);     /* fill each box */
}
```

```text
After reading n = 5 and the numbers:
arr = [1, 2, 3, 4, 5]
```

Snippet 2 — set the two markers and swap the ends once:

```c
int left = 0;
int right = n - 1;
int temp = arr[left];     /* save the left value so it is not lost */
arr[left] = arr[right];   /* copy right value into left box */
arr[right] = temp;        /* put the saved value into right box */
```

```text
After ONE swap (left=0, right=4):
arr = [5, 2, 3, 4, 1]
```

Snippet 3 — wrap the swap in a loop that walks inward:

```c
while (left < right) {
    int t = arr[left];
    arr[left] = arr[right];
    arr[right] = t;
    left = left + 1;
    right = right - 1;
}
```

```text
Loop finishes (markers meet at index 2):
arr = [5, 4, 3, 2, 1]
```

7. **Full program**

> 📂 Also saved as [`src/day15/q57_reverse_array.c`](../src/day15/q57_reverse_array.c)

```c
/* Q57 - Reverse an array
 * Idea: two fingers, one at each end, swap and walk inward.
 */
#include <stdio.h>

#define MAX 100   /* the most numbers we will ever store */

int main(void)
{
    int arr[MAX];
    int n;

    printf("How many numbers? ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Please enter a count between 1 and %d.\n", MAX);
        return 0;
    }

    /* Read the numbers into the boxes */
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    /* left starts at the front, right starts at the back */
    int left = 0;
    int right = n - 1;
    while (left < right) {
        /* swap the two ends using a temporary helper box */
        int temp = arr[left];
        arr[left] = arr[right];
        arr[right] = temp;
        left = left + 1;    /* move left finger forward  */
        right = right - 1;  /* move right finger backward */
    }

    printf("Reversed: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}
```

8. **Dry run** (example `arr = [1, 2, 3, 4, 5]`, `n = 5`)

| Step | left | right | action | array now |
|------|------|-------|--------|-----------|
| start | 0 | 4 | — | 1 2 3 4 5 |
| 1 | 0 | 4 | swap arr[0],arr[4] | 5 2 3 4 1 |
| after | 1 | 3 | step inward | 5 2 3 4 1 |
| 2 | 1 | 3 | swap arr[1],arr[3] | 5 4 3 2 1 |
| after | 2 | 2 | step inward | 5 4 3 2 1 |
| 3 | 2 | 2 | left &lt; right is false → stop | 5 4 3 2 1 |

9. **Sample input / output**

```text
How many numbers? 5
1 2 3 4 5
Reversed: 5 4 3 2 1
```

10. **Watch out!** ⚠️
    - If you forget the **temporary** box and write `arr[left] = arr[right];` first, you lose the left value forever — both boxes end up the same.
    - The loop must stop at `left < right`, **not** `left <= right`. With `<=` you would swap the middle element with itself and, on even sizes, undo your own work.
    - Remember the last index is `n - 1`, not `n` — reading `arr[n]` reaches outside the array.

11. **Speed (complexity)** — We touch each box about once (each pair is swapped a single time), so the time is **O(n)** — fast and grows in a straight line with the number of boxes. We use just one helper box, so extra space is **O(1)** — basically nothing.

12. **Interview tip** 🎯 — Say "I reverse **in place** with two pointers — O(n) time, O(1) space" to show you didn't waste a second array.

---

### Q58 — Rotate array left

> Companies: Amazon, Deloitte, Capgemini

1. **What is it asking?** — Shift every number toward the **front** by `k` places; the numbers that fall off the front wrap around to the back. Example: `1 2 3 4 5` rotated left by `2` → `3 4 5 1 2`.

2. **Real-life analogy** 💡 — Think of people sitting in a circle passing a parcel to the **left**. After everyone passes once, each person is holding the parcel that started one seat to their right; the leftmost person's parcel wraps all the way around to the rightmost seat.

3. **New ideas you'll meet here**
   - **Rotation** — shifting all elements sideways while the one that drops off wraps to the other end.
   - **Modulo `%` (remainder)** — `k % n` gives the leftover after removing whole loops; rotating by `n` lands you exactly where you started, so only the leftover matters.
   - **Saving and shifting** — keep the front value safe, slide everyone left, then drop the saved value at the back.
   - **Nested loop** — a loop inside a loop: the outer loop counts rotations, the inner loop does the sliding.

4. **The plan (in human words)**
   1. Trim `k` with `k = k % n` so a huge `k` becomes a small, equal one.
   2. Repeat the following `k` times (outer loop):
   3. Remember the **first** number in a variable.
   4. Slide every number one step to the left: box `i` takes the value of box `i + 1`.
   5. Put the remembered first number into the **last** box.
   6. After `k` rounds, print the array.

5. **Diagram**

```mermaid
flowchart TD
    A["k = k mod n"] --> B["step = 0"]
    B --> C{"step &lt; k ?"}
    C -- no --> H["Done, print array"]
    C -- yes --> D["first = arr at 0"]
    D --> E["slide every box one to the left"]
    E --> F["arr at n minus 1 = first"]
    F --> G["step = step plus 1"]
    G --> C
```

```text
Rotate LEFT by 1:
before:  [1][2][3][4][5]
          |
        first = 1  (saved)
slide:   [2][3][4][5][ ]   then place first at the back
after:   [2][3][4][5][1]
```

6. **Build it step by step**

Snippet 1 — trim the count so big values still behave:

```c
k = k % n;   /* rotating by n loops back to start, so keep the leftover */
```

```text
If n = 5 and k = 7, then k becomes 7 % 5 = 2.
```

Snippet 2 — do exactly one left rotation:

```c
int first = arr[0];               /* save the front value */
for (int i = 0; i < n - 1; i++) {
    arr[i] = arr[i + 1];          /* each box copies its right neighbour */
}
arr[n - 1] = first;               /* saved value goes to the back */
```

```text
Start  [1, 2, 3, 4, 5]
After one rotation: [2, 3, 4, 5, 1]
```

Snippet 3 — repeat it `k` times with an outer loop:

```c
for (int step = 0; step < k; step++) {
    int first = arr[0];
    for (int i = 0; i < n - 1; i++) {
        arr[i] = arr[i + 1];
    }
    arr[n - 1] = first;
}
```

```text
k = 2 on [1,2,3,4,5]:
after round 1: [2, 3, 4, 5, 1]
after round 2: [3, 4, 5, 1, 2]
```

7. **Full program**

> 📂 Also saved as [`src/day15/q58_rotate_array_left.c`](../src/day15/q58_rotate_array_left.c)

```c
/* Q58 - Rotate an array to the LEFT by k places
 * Rotating left by 1: first number runs to the back, the rest slide forward.
 */
#include <stdio.h>

#define MAX 100

int main(void)
{
    int arr[MAX];
    int n, k;

    printf("How many numbers? ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Please enter a count between 1 and %d.\n", MAX);
        return 0;
    }

    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    printf("Rotate left by how many? ");
    if (scanf("%d", &k) != 1 || k < 0) {
        printf("Please enter a number that is 0 or more.\n");
        return 0;
    }

    /* If k is bigger than n, rotating n times brings it all back,
     * so only the leftover matters. mod n gives that leftover. */
    k = k % n;

    /* Do one left rotation, k times */
    for (int step = 0; step < k; step++) {
        int first = arr[0];                 /* remember the front number */
        for (int i = 0; i < n - 1; i++) {
            arr[i] = arr[i + 1];            /* slide everyone one step left */
        }
        arr[n - 1] = first;                 /* put the saved number at the back */
    }

    printf("After left rotation: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}
```

8. **Dry run** (example `arr = [1, 2, 3, 4, 5]`, `n = 5`, `k = 2`)

| Step | step | first | array after the slide + place |
|------|------|-------|-------------------------------|
| start | — | — | 1 2 3 4 5 |
| round 1 | 0 | 1 | 2 3 4 5 1 |
| round 2 | 1 | 2 | 3 4 5 1 2 |
| stop | 2 | — | step &lt; k is false → done: 3 4 5 1 2 |

9. **Sample input / output**

```text
How many numbers? 5
1 2 3 4 5
Rotate left by how many? 2
After left rotation: 3 4 5 1 2
```

10. **Watch out!** ⚠️
    - The inner slide loop must stop at `i < n - 1`. If it goes to `i < n`, then `arr[i + 1]` reads box `n`, which is **outside** the array.
    - Don't forget `k = k % n`. Without it, a `k` like `1000000` makes the program crawl for no reason.
    - Save `arr[0]` **before** the slide. If you grab it after, it has already been overwritten.

11. **Speed (complexity)** — Each rotation slides about `n` boxes, and we do `k` rotations, so this is **O(n × k)**. Space is **O(1)** (just one saved value). For interviews you can mention a faster O(n) "reverse three times" trick, but this version is the clearest to understand.

12. **Interview tip** 🎯 — Mention that left-rotating by `k` is the same as right-rotating by `n - k` — a neat way to reuse one routine for both directions.

---

### Q59 — Rotate array right

> Companies: Amazon, Deloitte, Capgemini

1. **What is it asking?** — Shift every number toward the **back** by `k` places; numbers that fall off the back wrap around to the front. Example: `1 2 3 4 5` rotated right by `2` → `4 5 1 2 3`.

2. **Real-life analogy** 💡 — Same circle of people, but now the parcel is passed to the **right**. The person at the far right end hands their parcel all the way around to the far left.

3. **New ideas you'll meet here**
   - **Reverse direction sliding** — this time we copy from the **left** neighbour, walking the inner loop **backwards**.
   - **Modulo `%`** — again `k % n` keeps the rotation count small (same reason as before).
   - **Save-the-last** — we keep the **last** value safe instead of the first.
   - **Counting-down loop** — a `for` loop that starts high and decreases (`i--`) so we don't overwrite a box before we've copied it.

4. **The plan (in human words)**
   1. Trim `k` with `k = k % n`.
   2. Repeat `k` times (outer loop):
   3. Remember the **last** number in a variable.
   4. Slide every number one step to the right: box `i` takes the value of box `i - 1`, working from the back toward the front.
   5. Put the remembered last number into the **first** box.
   6. After `k` rounds, print the array.

5. **Diagram**

```mermaid
flowchart TD
    A["k = k mod n"] --> B["step = 0"]
    B --> C{"step &lt; k ?"}
    C -- no --> H["Done, print array"]
    C -- yes --> D["last = arr at n minus 1"]
    D --> E["slide every box one to the right"]
    E --> F["arr at 0 = last"]
    F --> G["step = step plus 1"]
    G --> C
```

```text
Rotate RIGHT by 1:
before:  [1][2][3][4][5]
                        |
                   last = 5 (saved)
slide:   [ ][1][2][3][4]   then place last at the front
after:   [5][1][2][3][4]
```

6. **Build it step by step**

Snippet 1 — trim the count:

```c
k = k % n;   /* same wrap-around idea as the left rotation */
```

```text
If n = 5 and k = 12, then k becomes 12 % 5 = 2.
```

Snippet 2 — do exactly one right rotation (note the loop counts **down**):

```c
int last = arr[n - 1];            /* save the back value */
for (int i = n - 1; i > 0; i--) {
    arr[i] = arr[i - 1];          /* each box copies its left neighbour */
}
arr[0] = last;                    /* saved value goes to the front */
```

```text
Start  [1, 2, 3, 4, 5]
After one rotation: [5, 1, 2, 3, 4]
```

Snippet 3 — repeat it `k` times:

```c
for (int step = 0; step < k; step++) {
    int last = arr[n - 1];
    for (int i = n - 1; i > 0; i--) {
        arr[i] = arr[i - 1];
    }
    arr[0] = last;
}
```

```text
k = 2 on [1,2,3,4,5]:
after round 1: [5, 1, 2, 3, 4]
after round 2: [4, 5, 1, 2, 3]
```

7. **Full program**

> 📂 Also saved as [`src/day15/q59_rotate_array_right.c`](../src/day15/q59_rotate_array_right.c)

```c
/* Q59 - Rotate an array to the RIGHT by k places
 * Rotating right by 1: last number jumps to the front, the rest slide back.
 */
#include <stdio.h>

#define MAX 100

int main(void)
{
    int arr[MAX];
    int n, k;

    printf("How many numbers? ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Please enter a count between 1 and %d.\n", MAX);
        return 0;
    }

    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    printf("Rotate right by how many? ");
    if (scanf("%d", &k) != 1 || k < 0) {
        printf("Please enter a number that is 0 or more.\n");
        return 0;
    }

    k = k % n;   /* trim away whole loops */

    /* Do one right rotation, k times */
    for (int step = 0; step < k; step++) {
        int last = arr[n - 1];              /* remember the back number */
        for (int i = n - 1; i > 0; i--) {
            arr[i] = arr[i - 1];            /* slide everyone one step right */
        }
        arr[0] = last;                      /* put the saved number at the front */
    }

    printf("After right rotation: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}
```

8. **Dry run** (example `arr = [1, 2, 3, 4, 5]`, `n = 5`, `k = 2`)

| Step | step | last | array after the slide + place |
|------|------|------|-------------------------------|
| start | — | — | 1 2 3 4 5 |
| round 1 | 0 | 5 | 5 1 2 3 4 |
| round 2 | 1 | 4 | 4 5 1 2 3 |
| stop | 2 | — | step &lt; k is false → done: 4 5 1 2 3 |

9. **Sample input / output**

```text
How many numbers? 5
1 2 3 4 5
Rotate right by how many? 2
After right rotation: 4 5 1 2 3
```

10. **Watch out!** ⚠️
    - The inner loop must go **downward** (`i--`) and stop at `i > 0`. Going upward would overwrite a box before its value gets copied.
    - `arr[i - 1]` when `i` is `0` would read box `-1`, which is outside the array — that's exactly why the loop stops at `i > 0`.
    - Save `arr[n - 1]` **before** sliding, or the back value is gone.

11. **Speed (complexity)** — Like the left rotation, it's **O(n × k)** time and **O(1)** space. A right rotation by `k` equals a left rotation by `n - k`, so the two problems are mirror images.

12. **Interview tip** 🎯 — If the interviewer says "k can be a billion," lead with `k = k % n` first — it shows you spotted the wrap-around before writing the loop.

---

### Q60 — Move zeroes to end

> Companies: TCS, Infosys, Wipro

1. **What is it asking?** — Push every `0` to the back of the array, while the non-zero numbers keep their original order. Example: `0 1 0 3 12` → `1 3 12 0 0`.

2. **Real-life analogy** 💡 — Imagine a shelf of books where some slots are empty boxes (the zeroes). You slide all the real books to the left, keeping their order, and the empty boxes naturally pile up on the right.

3. **New ideas you'll meet here**
   - **Write pointer (`pos`)** — a marker that remembers the next slot where a "good" (non-zero) number should be placed.
   - **Stable order** — we keep the non-zero numbers in the same order they appeared.
   - **Two passes / fill step** — first copy all non-zeroes forward, then fill the leftover slots with zeroes.
   - **Condition check `!= 0`** — `!=` means "not equal to"; we act only when a number is not zero.

4. **The plan (in human words)**
   1. Start a write marker `pos` at `0` — that's where the first good number belongs.
   2. Walk through every box with index `i` from front to back.
   3. If box `i` is **not** zero, copy it into box `pos`, then move `pos` one step forward.
   4. After the walk, every slot from `pos` to the end is left over — fill each of those with `0`.
   5. Print the array.

5. **Diagram**

```mermaid
flowchart TD
    A["pos = 0 and i = 0"] --> B{"i &lt; n ?"}
    B -- no --> F["fill boxes from pos to end with 0"]
    B -- yes --> C{"arr at i not equal 0 ?"}
    C -- no --> E["i = i plus 1"]
    C -- yes --> D["arr at pos = arr at i, then pos = pos plus 1"]
    D --> E
    E --> B
    F --> G["Done, print array"]
```

```text
Index:   0    1    2    3    4
Value:  [0]  [1]  [0]  [3]  [12]
pos starts at 0; copy each non-zero forward:
 1 -> arr[0], 3 -> arr[1], 12 -> arr[2]   (pos becomes 3)
Then fill index 3 and 4 with 0:
Result: [1] [3] [12] [0] [0]
```

6. **Build it step by step**

Snippet 1 — set the write marker and walk, copying non-zeroes:

```c
int pos = 0;                  /* next slot for a good number */
for (int i = 0; i < n; i++) {
    if (arr[i] != 0) {        /* only act on non-zero numbers */
        arr[pos] = arr[i];    /* place it at the write marker */
        pos = pos + 1;        /* advance the write marker */
    }
}
```

```text
Walking [0, 1, 0, 3, 12]:
i=0 -> zero, skip
i=1 -> 1  : arr[0]=1, pos=1
i=2 -> zero, skip
i=3 -> 3  : arr[1]=3, pos=2
i=4 -> 12 : arr[2]=12, pos=3
Front of array is now: 1, 3, 12, (old) 3, 12  -> pos = 3
```

Snippet 2 — fill the leftover slots with zeroes:

```c
while (pos < n) {
    arr[pos] = 0;             /* every remaining slot becomes 0 */
    pos = pos + 1;
}
```

```text
pos = 3, n = 5 -> set arr[3]=0, arr[4]=0
Array is now: [1, 3, 12, 0, 0]
```

7. **Full program**

> 📂 Also saved as [`src/day15/q60_move_zeroes_to_end.c`](../src/day15/q60_move_zeroes_to_end.c)

```c
/* Q60 - Move all zeroes to the end of the array
 * Keep the order of the non-zero numbers the same.
 * A "pos" marker shows where the next non-zero should sit.
 */
#include <stdio.h>

#define MAX 100

int main(void)
{
    int arr[MAX];
    int n;

    printf("How many numbers? ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Please enter a count between 1 and %d.\n", MAX);
        return 0;
    }

    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    int pos = 0;   /* where the next non-zero number belongs */
    for (int i = 0; i < n; i++) {
        if (arr[i] != 0) {
            arr[pos] = arr[i];   /* copy the non-zero number forward */
            pos = pos + 1;       /* the next slot moves one step ahead */
        }
    }

    /* Every slot from pos to the end must now become a zero */
    while (pos < n) {
        arr[pos] = 0;
        pos = pos + 1;
    }

    printf("After moving zeroes: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}
```

8. **Dry run** (example `arr = [0, 1, 0, 3, 12]`, `n = 5`)

| Step | i | arr[i] | pos | action | front of array |
|------|---|--------|-----|--------|----------------|
| start | — | — | 0 | — | 0 1 0 3 12 |
| 1 | 0 | 0 | 0 | zero → skip | 0 1 0 3 12 |
| 2 | 1 | 1 | 0→1 | arr[0]=1 | 1 1 0 3 12 |
| 3 | 2 | 0 | 1 | zero → skip | 1 1 0 3 12 |
| 4 | 3 | 3 | 1→2 | arr[1]=3 | 1 3 0 3 12 |
| 5 | 4 | 12 | 2→3 | arr[2]=12 | 1 3 12 3 12 |
| fill | — | — | 3→5 | arr[3]=0, arr[4]=0 | 1 3 12 0 0 |

9. **Sample input / output**

```text
How many numbers? 5
0 1 0 3 12
After moving zeroes: 1 3 12 0 0
```

10. **Watch out!** ⚠️
    - Don't try to "delete" a zero by shifting everything left each time you see one — that's slow and easy to get wrong. The write-marker method is simpler and faster.
    - Remember the **second** loop that fills zeroes. If you skip it, the tail of the array keeps stale leftover numbers.
    - `!=` means "not equal." Writing `=` (single equals) by mistake would *assign* instead of *compare* — a classic beginner bug.

11. **Speed (complexity)** — We walk the array once to copy, then fill the tail once, so altogether we touch each box a constant number of times: **O(n)** time. We rearrange inside the same array, so extra space is **O(1)**.

12. **Interview tip** 🎯 — Say "I use a write pointer to keep it **stable and in place** — O(n) time, O(1) space, no second array." That's exactly what TCS/Infosys panels want to hear.

---

## ✅ Recap

- **Reverse** an array with **two pointers** swapping from both ends toward the middle — O(n), in place.
- **Rotate left** by saving the **first** element, sliding everyone forward, and dropping it at the back — `k % n` keeps the count small.
- **Rotate right** by saving the **last** element and sliding everyone backward — it's the mirror of left rotation (`right by k` = `left by n - k`).
- **Move zeroes to end** with a **write pointer**: copy non-zeroes forward (keeping order), then fill the rest with zeroes — O(n), stable, in place.
- Big lessons: rearrange **in place** to save memory, always guard your array **bounds**, and reach for the **two-pointer / write-pointer** patterns whenever you shuffle data around.

Next: [Day 16](../docs/day16.md) →
