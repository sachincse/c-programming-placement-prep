# Day 17 — Two arrays together: merge, union, intersection

Welcome back, friend! 🎉 So far we have played with *one* list of numbers at a time. Today we level up and work with **two lists side by side**: we will glue them together (merge), find all the different values across both (union), and find the values they share (intersection). These "two-array" tricks show up constantly in placement tests because they teach you to compare lists — a skill you will reuse for years.

## 🎯 What you'll learn today

- **Merge** — copying two lists one after another into one bigger list.
- **Union** — collecting every value from both lists, but listing each value only once.
- **Intersection** — finding the values that appear in *both* lists.
- **Common elements** — the same idea as intersection, framed the way TCS/Infosys ask it.
- Along the way: arrays, array index, for-loops, helper functions, nested searching, "already seen" guards, and how `&&` / `!` work.

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q65 | Merge arrays | Amazon, Deloitte, Capgemini | [`src/day17/q65_merge_arrays.c`](../src/day17/q65_merge_arrays.c) |
| Q66 | Union of arrays | Amazon, Deloitte, Capgemini | [`src/day17/q66_union_of_arrays.c`](../src/day17/q66_union_of_arrays.c) |
| Q67 | Intersection of arrays | Amazon, Deloitte, Capgemini | [`src/day17/q67_intersection_of_arrays.c`](../src/day17/q67_intersection_of_arrays.c) |
| Q68 | Find common elements | TCS, Infosys, Wipro | [`src/day17/q68_common_elements.c`](../src/day17/q68_common_elements.c) |

---

### Q65 — Merge arrays

> Companies: Amazon, Deloitte, Capgemini

1. **What is it asking?**
We are given two lists (arrays) of numbers. We must build one new list that is the first list followed by the second list — just glued end to end.
Example: list A `[1, 3, 5]` and list B `[2, 4]` → output `1 3 5 2 4`.

2. **Real-life analogy** 💡
Think of two trains of carriages. To merge them, you simply hook the second train onto the back of the first train, making one longer train. No reordering, just join them. 🚂

3. **New ideas you'll meet here**
- **Array** — a row of boxes that holds many values under one name, like `a`.
- **Array index** — the box number; the first box is `0`, the next is `1`, and so on.
- **for-loop** — a way to repeat the same action many times, once for each box.
- **Copying a value** — `merged[k] = a[i]` puts a copy of one box's value into another box.
- **Running pointer (`k`)** — a number that remembers the next empty slot in the new list, growing by one each time we add something.

4. **The plan (in human words)**
   1. Read how many numbers are in the first list (`n`) and read those numbers into array `a`.
   2. Read how many numbers are in the second list (`m`) and read those into array `b`.
   3. Make a memory `k = 0` meaning "the next empty slot in the merged list".
   4. Copy every box of `a` into `merged`, bumping `k` up by one each time.
   5. Then copy every box of `b` into `merged`, bumping `k` again.
   6. Print all `k` boxes of `merged`.

5. **Diagram**

```mermaid
flowchart TD
    A["Read a (n items) and b (m items), set k = 0"] --> B{"copied all of a ?"}
    B -- no --> C["merged at k = a item, k = k + 1"]
    C --> B
    B -- yes --> D{"copied all of b ?"}
    D -- no --> E["merged at k = b item, k = k + 1"]
    E --> D
    D -- yes --> F["print merged (k items)"]
```

```text
 a:  index 0 1 2          b:  index 0 1
        +---+---+---+            +---+---+
        | 1 | 3 | 5 |            | 2 | 4 |
        +---+---+---+            +---+---+

 merged after copying a, then b:
   index:  0   1   2   3   4
         +---+---+---+---+---+
         | 1 | 3 | 5 | 2 | 4 |
         +---+---+---+---+---+
                       ^   ^
                  from a |  from b
```

6. **Build it step by step**

Snippet 1 — read both lists:

```c
#include <stdio.h>

#define MAX 100   /* most numbers each list may hold, keeps arrays safe */

int main(void) {
    int a[MAX], b[MAX];
    int n, m;

    scanf("%d", &n);                 /* how many in first list */
    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);          /* fill array a */
    }
    scanf("%d", &m);                 /* how many in second list */
    for (int i = 0; i < m; i++) {
        scanf("%d", &b[i]);          /* fill array b */
    }
    return 0;
}
```

State after input `3` then `1 3 5`, then `2` then `2 4`:

```text
n = 3,  a = [1, 3, 5]
m = 2,  b = [2, 4]
```

Snippet 2 — copy both lists into `merged`:

```c
    int merged[2 * MAX];
    int k = 0;                       /* next empty slot in merged */

    for (int i = 0; i < n; i++) {    /* copy all of a */
        merged[k] = a[i];
        k++;
    }
    for (int i = 0; i < m; i++) {    /* then copy all of b */
        merged[k] = b[i];
        k++;
    }
```

State after copying (k has grown to 5):

```text
merged = [1, 3, 5, 2, 4],  k = 5
```

7. **Full program**

> 📂 Also saved as [`src/day17/q65_merge_arrays.c`](../src/day17/q65_merge_arrays.c)

```c
/* Q65 — Merge arrays
 * Read two lists of numbers, copy them one after another into a
 * third (bigger) list, and print that combined list.
 */
#include <stdio.h>

#define MAX 100   /* most numbers each list may hold, keeps arrays safe */

int main(void) {
    int a[MAX], b[MAX], merged[2 * MAX];
    int n, m;

    /* --- read the first list --- */
    printf("Size of first array: ");
    scanf("%d", &n);
    printf("Enter %d numbers: ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
    }

    /* --- read the second list --- */
    printf("Size of second array: ");
    scanf("%d", &m);
    printf("Enter %d numbers: ", m);
    for (int i = 0; i < m; i++) {
        scanf("%d", &b[i]);
    }

    /* --- copy a, then copy b, into merged --- */
    int k = 0;                       /* k = next empty slot in merged */
    for (int i = 0; i < n; i++) {
        merged[k] = a[i];
        k++;
    }
    for (int i = 0; i < m; i++) {
        merged[k] = b[i];
        k++;
    }

    /* --- print the combined list (k items now) --- */
    printf("Merged array: ");
    for (int i = 0; i < k; i++) {
        printf("%d ", merged[i]);
    }
    printf("\n");

    return 0;
}
```

8. **Dry run** (lists `a = [1, 3, 5]`, `b = [2, 4]`)

| Step | What we do | k | merged so far |
|------|------------|---|---------------|
| 1 | copy a[0]=1 | 0→1 | [1] |
| 2 | copy a[1]=3 | 1→2 | [1, 3] |
| 3 | copy a[2]=5 | 2→3 | [1, 3, 5] |
| 4 | copy b[0]=2 | 3→4 | [1, 3, 5, 2] |
| 5 | copy b[1]=4 | 4→5 | [1, 3, 5, 2, 4] |
| 6 | print | — | output below |

9. **Sample input / output**

```text
Size of first array: 3
Enter 3 numbers: 1 3 5
Size of second array: 2
Enter 2 numbers: 2 4
Merged array: 1 3 5 2 4 
```

10. **Watch out!** ⚠️
- Do **not** reset `k` to `0` before copying `b` — that would overwrite the values from `a`.
- The merged array must be big enough; here it is `2 * MAX` so both lists always fit.
- Loop conditions are `i < n` and `i < m` (not `i <= n`) — going one past the end reads garbage.

11. **Speed (complexity)**
We copy each number exactly once, so the work is `n + m` steps → **O(n + m)** time (in plain words: fast, it just touches every box once). We use one extra array of size `n + m` → **O(n + m)** space.

12. **Interview tip** 🎯
Mention that if both inputs are already sorted, you can "merge" them in sorted order in one pass — that exact trick powers merge sort.

---

### Q66 — Union of arrays

> Companies: Amazon, Deloitte, Capgemini

1. **What is it asking?**
The **union** is every value that appears in *either* list, but each value written only **once** (no repeats).
Example: A `[1, 2, 2, 3]` and B `[2, 4]` → output `1 2 3 4`.

2. **Real-life analogy** 💡
Imagine two friends each hand you their guest list for a party. You want one master list with no duplicates — if both invited the same person, that person appears only once. That master list is the union. 🎟️

3. **New ideas you'll meet here**
- **Helper function** — a small named mini-program (here `already_present`) we can call to do one job, keeping `main` tidy.
- **return value** — a function can hand back an answer; here it hands back `1` (yes) or `0` (no).
- **"already seen" guard** — before adding a value, we check whether it is already in our result so we never add it twice.
- **`!` (not)** — flips yes/no; `!already_present(...)` means "it is NOT already there".
- **`const` parameter** — a promise that the function will only *read* the array, never change it.

4. **The plan (in human words)**
   1. Read both lists into arrays `a` and `b`.
   2. Start an empty result list with `len = 0` (how many values it holds).
   3. For each value in `a`: if it is **not** already in `result`, add it and grow `len`.
   4. For each value in `b`: do the same check-then-add.
   5. Print all `len` values of `result`.

5. **Diagram**

```mermaid
flowchart TD
    A["result empty, len = 0"] --> B{"more values in a ?"}
    B -- yes --> C{"value already in result ?"}
    C -- no --> D["add value, len = len + 1"]
    C -- yes --> B
    D --> B
    B -- no --> E{"more values in b ?"}
    E -- yes --> F{"value already in result ?"}
    F -- no --> G["add value, len = len + 1"]
    F -- yes --> E
    G --> E
    E -- no --> H["print result"]
```

```text
 a: [1, 2, 2, 3]      b: [2, 4]

 building result (skip a value if already inside):
   see 1 -> new  -> result = [1]
   see 2 -> new  -> result = [1, 2]
   see 2 -> dup  -> result = [1, 2]
   see 3 -> new  -> result = [1, 2, 3]
   see 2 -> dup  -> result = [1, 2, 3]
   see 4 -> new  -> result = [1, 2, 3, 4]
```

6. **Build it step by step**

Snippet 1 — the helper that checks "is this value already saved?":

```c
#include <stdio.h>

#define MAX 100

/* Look through result[0..len-1]. Return 1 if v is there, else 0. */
int already_present(const int result[], int len, int v) {
    for (int i = 0; i < len; i++) {
        if (result[i] == v) {
            return 1;            /* found it -> already present */
        }
    }
    return 0;                    /* never matched -> it is new */
}
```

If `result = [1, 2]` and we ask about `2`, it returns `1`. About `5`, it returns `0`.

Snippet 2 — add values from a, skipping repeats:

```c
    int result[2 * MAX];
    int len = 0;                 /* values in result so far */

    for (int i = 0; i < n; i++) {
        if (!already_present(result, len, a[i])) {  /* only if NEW */
            result[len] = a[i];
            len++;
        }
    }
```

State after processing `a = [1, 2, 2, 3]`:

```text
result = [1, 2, 3],  len = 3   (the second 2 was skipped)
```

7. **Full program**

> 📂 Also saved as [`src/day17/q66_union_of_arrays.c`](../src/day17/q66_union_of_arrays.c)

```c
/* Q66 — Union of arrays
 * The union is every value that appears in EITHER list,
 * but each value listed only ONCE (no repeats).
 */
#include <stdio.h>

#define MAX 100

/* helper: is value v already inside result[0..len-1] ? */
int already_present(const int result[], int len, int v) {
    for (int i = 0; i < len; i++) {
        if (result[i] == v) {
            return 1;            /* yes, found it */
        }
    }
    return 0;                    /* no, it is new */
}

int main(void) {
    int a[MAX], b[MAX], result[2 * MAX];
    int n, m;
    int len = 0;                 /* how many values are in result so far */

    printf("Size of first array: ");
    scanf("%d", &n);
    printf("Enter %d numbers: ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
    }

    printf("Size of second array: ");
    scanf("%d", &m);
    printf("Enter %d numbers: ", m);
    for (int i = 0; i < m; i++) {
        scanf("%d", &b[i]);
    }

    /* add every value from a, skipping repeats */
    for (int i = 0; i < n; i++) {
        if (!already_present(result, len, a[i])) {
            result[len] = a[i];
            len++;
        }
    }
    /* add every value from b, skipping repeats */
    for (int i = 0; i < m; i++) {
        if (!already_present(result, len, b[i])) {
            result[len] = b[i];
            len++;
        }
    }

    printf("Union: ");
    for (int i = 0; i < len; i++) {
        printf("%d ", result[i]);
    }
    printf("\n");

    return 0;
}
```

8. **Dry run** (A `[1, 2, 2, 3]`, B `[2, 4]`)

| Step | Value seen | Already in result? | Action | result |
|------|------------|--------------------|--------|--------|
| 1 | a:1 | no | add | [1] |
| 2 | a:2 | no | add | [1, 2] |
| 3 | a:2 | yes | skip | [1, 2] |
| 4 | a:3 | no | add | [1, 2, 3] |
| 5 | b:2 | yes | skip | [1, 2, 3] |
| 6 | b:4 | no | add | [1, 2, 3, 4] |

9. **Sample input / output**

```text
Size of first array: 4
Enter 4 numbers: 1 2 2 3
Size of second array: 2
Enter 2 numbers: 2 4
Union: 1 2 3 4 
```

10. **Watch out!** ⚠️
- You must check duplicates against the **result** list, not just against the other input — a value can repeat inside one list too.
- Pass the *current* `len` to the helper, not `MAX`, so it only checks the filled part.
- The result array needs room for `n + m` in the worst case (no overlaps), so size it `2 * MAX`.

11. **Speed (complexity)**
For each of the `n + m` values we scan the result list (up to its size), so it is roughly **O((n + m)²)** time (in plain words: a bit slow because every new value re-checks all kept values). Extra space is **O(n + m)**.

12. **Interview tip** 🎯
Say the O((n+m)²) version is clear and correct, then offer the speed-up: sort both arrays (or use a hash set / boolean count array) to get the union in O(n + m) or O(n log n).

---

### Q67 — Intersection of arrays

> Companies: Amazon, Deloitte, Capgemini

1. **What is it asking?**
The **intersection** is every value that appears in *both* lists, each printed only once.
Example: A `[1, 2, 3, 4]` and B `[2, 4, 6]` → output `2 4`.

2. **Real-life analogy** 💡
Two kids list the toys they own. The intersection is the toys they *both* have — the toys you could find in either room. 🧸

3. **New ideas you'll meet here**
- **Helper function `contains`** — a mini-program that answers "is this value somewhere in this array?".
- **`&&` (and)** — both conditions must be true; here "is it in b?" **and** "is it not already saved?".
- **Membership test** — checking whether a value belongs to a list by looking through every box.
- **Empty result handling** — if nothing is common, we say so instead of printing a blank line.

4. **The plan (in human words)**
   1. Read both lists into arrays `a` and `b`.
   2. Start an empty `result` list with `len = 0`.
   3. For each value in `a`: if that value is also inside `b` **and** is not already in `result`, add it.
   4. If `result` ended up empty, print "(none)"; otherwise print every value in `result`.

5. **Diagram**

```mermaid
flowchart TD
    A["result empty, len = 0"] --> B{"more values in a ?"}
    B -- yes --> C{"value also in b ?"}
    C -- no --> B
    C -- yes --> D{"already in result ?"}
    D -- yes --> B
    D -- no --> E["add value, len = len + 1"]
    E --> B
    B -- no --> F["print result or none"]
```

```text
 a: [1, 2, 3, 4]      b: [2, 4, 6]

 check each value of a against b:
   1 in b? no  -> skip
   2 in b? yes -> keep -> result = [2]
   3 in b? no  -> skip
   4 in b? yes -> keep -> result = [2, 4]
```

6. **Build it step by step**

Snippet 1 — the `contains` helper:

```c
#include <stdio.h>

#define MAX 100

/* Does value v appear anywhere in arr[0..len-1]? */
int contains(const int arr[], int len, int v) {
    for (int i = 0; i < len; i++) {
        if (arr[i] == v) {
            return 1;            /* yes */
        }
    }
    return 0;                    /* no */
}
```

For `b = [2, 4, 6]`: `contains(b, 3, 4)` is `1`, `contains(b, 3, 5)` is `0`.

Snippet 2 — keep values that live in both lists:

```c
    int result[MAX];
    int len = 0;

    for (int i = 0; i < n; i++) {
        /* keep a[i] only if it is in b AND not already saved */
        if (contains(b, m, a[i]) && !contains(result, len, a[i])) {
            result[len] = a[i];
            len++;
        }
    }
```

State for `a = [1, 2, 3, 4]`, `b = [2, 4, 6]`:

```text
result = [2, 4],  len = 2
```

7. **Full program**

> 📂 Also saved as [`src/day17/q67_intersection_of_arrays.c`](../src/day17/q67_intersection_of_arrays.c)

```c
/* Q67 — Intersection of arrays
 * The intersection is every value that appears in BOTH lists,
 * each printed only once.
 */
#include <stdio.h>

#define MAX 100

/* helper: does value v appear anywhere in arr[0..len-1]? */
int contains(const int arr[], int len, int v) {
    for (int i = 0; i < len; i++) {
        if (arr[i] == v) {
            return 1;
        }
    }
    return 0;
}

int main(void) {
    int a[MAX], b[MAX], result[MAX];
    int n, m;
    int len = 0;                 /* count of values already in result */

    printf("Size of first array: ");
    scanf("%d", &n);
    printf("Enter %d numbers: ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
    }

    printf("Size of second array: ");
    scanf("%d", &m);
    printf("Enter %d numbers: ", m);
    for (int i = 0; i < m; i++) {
        scanf("%d", &b[i]);
    }

    /* for each value in a: keep it if it is also in b AND not already saved */
    for (int i = 0; i < n; i++) {
        if (contains(b, m, a[i]) && !contains(result, len, a[i])) {
            result[len] = a[i];
            len++;
        }
    }

    printf("Intersection: ");
    if (len == 0) {
        printf("(none)");
    }
    for (int i = 0; i < len; i++) {
        printf("%d ", result[i]);
    }
    printf("\n");

    return 0;
}
```

8. **Dry run** (A `[1, 2, 3, 4]`, B `[2, 4, 6]`)

| Step | Value (from a) | In b? | Already kept? | Action | result |
|------|----------------|-------|---------------|--------|--------|
| 1 | 1 | no | — | skip | [] |
| 2 | 2 | yes | no | keep | [2] |
| 3 | 3 | no | — | skip | [2] |
| 4 | 4 | yes | no | keep | [2, 4] |

9. **Sample input / output**

```text
Size of first array: 4
Enter 4 numbers: 1 2 3 4
Size of second array: 3
Enter 3 numbers: 2 4 6
Intersection: 2 4 
```

10. **Watch out!** ⚠️
- The `!contains(result, len, a[i])` part stops duplicates when `a` itself has repeats (e.g. `a = [2, 2, 4]`).
- Order matters in `&&`: we ask "in b?" first; if false, C skips the second check (this is fine here, just good to know).
- Handle the empty case so the user sees "(none)" instead of a confusing blank line.

11. **Speed (complexity)**
For each of the `n` values in `a` we may scan all `m` boxes of `b` (and the kept list), so it is about **O(n × m)** time (in plain words: slow if both lists are large). Extra space is **O(min(n, m))** for the result.

12. **Interview tip** 🎯
Offer the faster route: sort both arrays and walk them with two pointers, or drop one array into a hash set — that turns O(n × m) into O(n + m).

---

### Q68 — Find common elements

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
Print the values that the two lists **share** (their common elements), each only once. This is the same idea as intersection, just phrased the way TCS/Infosys word it.
Example: A `[5, 7, 9, 11]` and B `[7, 11, 13]` → output `7 11`.

2. **Real-life analogy** 💡
Two students compare their class timetables. The "common elements" are the classes they attend *together* — the slots that show up on both timetables. 📚

3. **New ideas you'll meet here**
- **Reusing a pattern** — this is the intersection idea again; recognising a problem you already solved is a real interview skill.
- **`contains` helper** — same membership check: "is this value in that list?".
- **Counter (`count`)** — a number that grows by one each time we find a new common value.
- **Friendly empty message** — print "none" when the lists share nothing.

4. **The plan (in human words)**
   1. Read both lists into `a` and `b`.
   2. Start a `common` list with `count = 0`.
   3. For each value in `a`: if it is also in `b` **and** not already in `common`, add it.
   4. If `count` is `0`, print "none"; otherwise print every value in `common`.

5. **Diagram**

```mermaid
flowchart TD
    A["common empty, count = 0"] --> B{"more values in a ?"}
    B -- yes --> C{"value also in b ?"}
    C -- no --> B
    C -- yes --> D{"already in common ?"}
    D -- yes --> B
    D -- no --> E["add value, count = count + 1"]
    E --> B
    B -- no --> F["print common or none"]
```

```text
 a: [5, 7, 9, 11]      b: [7, 11, 13]

   5  in b? no  -> skip
   7  in b? yes -> keep -> common = [7]
   9  in b? no  -> skip
   11 in b? yes -> keep -> common = [7, 11]
```

6. **Build it step by step**

Snippet 1 — same `contains` helper, doing the membership check:

```c
#include <stdio.h>

#define MAX 100

/* Does value v appear in arr[0..len-1]? */
int contains(const int arr[], int len, int v) {
    for (int i = 0; i < len; i++) {
        if (arr[i] == v) {
            return 1;
        }
    }
    return 0;
}
```

Snippet 2 — collect the shared values:

```c
    int common[MAX];
    int count = 0;

    for (int i = 0; i < n; i++) {
        if (contains(b, m, a[i]) && !contains(common, count, a[i])) {
            common[count] = a[i];
            count++;
        }
    }
```

State for `a = [5, 7, 9, 11]`, `b = [7, 11, 13]`:

```text
common = [7, 11],  count = 2
```

7. **Full program**

> 📂 Also saved as [`src/day17/q68_common_elements.c`](../src/day17/q68_common_elements.c)

```c
/* Q68 — Find common elements
 * Print the values the two lists share (the common ones), each once.
 * Same core idea as intersection.
 */
#include <stdio.h>

#define MAX 100

/* helper: does value v appear in arr[0..len-1]? */
int contains(const int arr[], int len, int v) {
    for (int i = 0; i < len; i++) {
        if (arr[i] == v) {
            return 1;
        }
    }
    return 0;
}

int main(void) {
    int a[MAX], b[MAX], common[MAX];
    int n, m;
    int count = 0;               /* how many common values found so far */

    printf("Size of first array: ");
    scanf("%d", &n);
    printf("Enter %d numbers: ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
    }

    printf("Size of second array: ");
    scanf("%d", &m);
    printf("Enter %d numbers: ", m);
    for (int i = 0; i < m; i++) {
        scanf("%d", &b[i]);
    }

    /* walk a; keep a value if it is in b and not saved already */
    for (int i = 0; i < n; i++) {
        if (contains(b, m, a[i]) && !contains(common, count, a[i])) {
            common[count] = a[i];
            count++;
        }
    }

    printf("Common elements: ");
    if (count == 0) {
        printf("none");
    }
    for (int i = 0; i < count; i++) {
        printf("%d ", common[i]);
    }
    printf("\n");

    return 0;
}
```

8. **Dry run** (A `[5, 7, 9, 11]`, B `[7, 11, 13]`)

| Step | Value (from a) | In b? | Already kept? | Action | common |
|------|----------------|-------|---------------|--------|--------|
| 1 | 5 | no | — | skip | [] |
| 2 | 7 | yes | no | keep | [7] |
| 3 | 9 | no | — | skip | [7] |
| 4 | 11 | yes | no | keep | [7, 11] |

9. **Sample input / output**

```text
Size of first array: 4
Enter 4 numbers: 5 7 9 11
Size of second array: 3
Enter 3 numbers: 7 11 13
Common elements: 7 11 
```

10. **Watch out!** ⚠️
- "Common elements" and "intersection" mean the same thing — don't let the wording confuse you in an interview.
- Keep the `!contains(common, count, ...)` guard so repeated values in `a` are not printed twice.
- Always print a clear "none" when there is nothing in common, so the output is never an empty line.

11. **Speed (complexity)**
For each of the `n` values in `a` we may scan all of `b`, so it is **O(n × m)** time (in plain words: fine for small lists, slows down for big ones). Extra space is **O(min(n, m))** for the `common` list.

12. **Interview tip** 🎯
Tell the interviewer up front: "Common elements is just the set intersection." Then mention the sort-or-hash speed-up to show you know the optimal answer too.

---

## ✅ Recap

- **Merge** glues two lists end to end with a running slot counter `k` — one easy pass, O(n + m).
- **Union** collects every value from both lists but skips repeats using an "already present?" check — each value appears once.
- **Intersection** keeps values that live in **both** lists, using a `contains` helper plus `&&` and a no-duplicate guard.
- **Common elements** is the exact same idea as intersection — recognising that saves you time in the interview.
- Big idea for the day: a **`contains` helper** lets you ask "is this value in that list?" cleanly, and an **"already saved?" guard** keeps your answers duplicate-free. Master these and any two-array problem becomes friendly. 💪

Next: [Day 18](../docs/day18.md)
