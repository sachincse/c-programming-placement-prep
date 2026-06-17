# Day 25 — Mixing arrays & strings

Welcome back, friend! 🎉 Today is a fun "mix-and-match" day. We take the two big toys you already know — **arrays** (a row of boxes that hold many values) and **strings** (a word stored as a row of letters) — and use them *together*. We'll merge two sorted lists, find letters that two words share, and sort whole names and words. These show up again and again in placement tests, so let's go slowly and gently. 🙂

## 🎯 What you'll learn today

- **Merging two sorted arrays** — zipping two already-tidy lists into one tidy list.
- **Common characters** — finding which letters live in *both* words.
- **Sorting names alphabetically** — putting a list of words in dictionary order.
- **Sorting words by length** — putting words in order from shortest to longest.
- Along the way: arrays, array index, for-loops, nested loops, the two-pointer trick, ASCII codes, 2-D character arrays (a list of words), `strcmp`, `strlen`, and swapping.

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q97 | Merge two sorted arrays | Amazon, Deloitte, Capgemini | [`src/day25/q97_merge_sorted_arrays.c`](../src/day25/q97_merge_sorted_arrays.c) |
| Q98 | Find common characters in strings | Microsoft, Adobe, Paytm | [`src/day25/q98_common_characters.c`](../src/day25/q98_common_characters.c) |
| Q99 | Sort names alphabetically | Amazon, Deloitte, Capgemini | [`src/day25/q99_sort_names.c`](../src/day25/q99_sort_names.c) |
| Q100 | Sort words by length | Amazon, Deloitte, Capgemini | [`src/day25/q100_sort_words_by_length.c`](../src/day25/q100_sort_words_by_length.c) |

---

### Q97 — Merge two sorted arrays

> Companies: Amazon, Deloitte, Capgemini

1. **What is it asking?**
We are given two lists of numbers that are *already* sorted (smallest to biggest). We must join them into **one** big list that is also sorted.
Example: list A `[1, 3, 5]` and list B `[2, 4, 6]` → output `[1, 2, 3, 4, 5, 6]`.

2. **Real-life analogy** 💡
Imagine two piles of cards, each pile already sorted from low to high. You look at the top card of each pile, take the smaller one, and place it on a new pile. Keep doing that and the new pile comes out perfectly sorted. 🃏

3. **New ideas you'll meet here**
- **Array** — a row of boxes holding many values under one name, like `a`.
- **Array index** — the box number; the first box is `0`, then `1`, and so on.
- **Sorted array** — a list where each value is greater than or equal to the one before it.
- **Two-pointer trick** — using two little markers (`i` and `j`) that each point at one list and move forward.
- **while-loop** — repeat an action *as long as* a condition is true.
- **Comparison (`&lt;=`)** — asking "is this value less than or equal to that one?".

4. **The plan (in human words)**
   1. Read the size of list A (`n`) and its numbers; read the size of list B (`m`) and its numbers.
   2. Put a marker `i = 0` on list A and a marker `j = 0` on list B. Make an empty result list with a marker `k = 0`.
   3. While *both* markers still point inside their lists: compare `a[i]` and `b[j]`. Copy the smaller one into the result and move that marker forward (and `k` forward).
   4. When one list runs out, copy any leftovers from the other list straight into the result.
   5. Print the result list.

5. **Diagram**

```mermaid
flowchart TD
    A["i = 0, j = 0, k = 0"] --> B{"i &lt; n AND j &lt; m ?"}
    B -- yes --> C{"a at i &lt;= b at j ?"}
    C -- yes --> D["result at k = a at i, i = i + 1"]
    C -- no --> E["result at k = b at j, j = j + 1"]
    D --> F["k = k + 1"]
    E --> F
    F --> B
    B -- no --> G["copy leftovers from A then from B"]
    G --> H["print result"]
```

```text
A:  index: 0  1  2          B:  index: 0  1  2
    value: 1  3  5              value: 2  4  6
            ^ i                          ^ j

result so far:  [ 1, 2, 3, 4, 5, 6 ]
                 index 0 1 2 3 4 5  (k grows left to right)
```

6. **Build it step by step**

First, let's just read the two lists.

```c
#include <stdio.h>
#define MAX 100

int main(void) {
    int a[MAX], b[MAX];
    int n, m;

    printf("Size of list A: ");
    scanf("%d", &n);              /* how many numbers in A */
    for (int i = 0; i < n; i++)   /* read each number of A */
        scanf("%d", &a[i]);

    printf("Size of list B: ");
    scanf("%d", &m);
    for (int j = 0; j < m; j++)
        scanf("%d", &b[j]);
    return 0;
}
```

```text
If we type:  3   1 3 5   3   2 4 6
Then a = [1, 3, 5] and b = [2, 4, 6] are sitting in memory. (nothing printed yet)
```

Now the heart: the two-pointer merge while both lists still have items.

```c
    int result[MAX];
    int i = 0, j = 0, k = 0;      /* markers for A, B, and result */

    while (i < n && j < m) {
        if (a[i] <= b[j]) {       /* A's current is smaller or equal */
            result[k] = a[i];
            i++;                  /* move A's marker forward */
        } else {
            result[k] = b[j];
            j++;                  /* move B's marker forward */
        }
        k++;                      /* result always grows by one */
    }
```

```text
Step trace for a=[1,3,5], b=[2,4,6]:
  compare 1 vs 2 -> take 1 (i=1)   result=[1]
  compare 3 vs 2 -> take 2 (j=1)   result=[1,2]
  compare 3 vs 4 -> take 3 (i=2)   result=[1,2,3]
  compare 5 vs 4 -> take 4 (j=2)   result=[1,2,3,4]
  compare 5 vs 6 -> take 5 (i=3)   result=[1,2,3,4,5]   (A is now empty)
```

Finally, copy any leftovers (here only `6` from B is left).

```c
    while (i < n) { result[k++] = a[i++]; }   /* leftovers from A */
    while (j < m) { result[k++] = b[j++]; }   /* leftovers from B */
```

```text
B still had 6 -> result=[1,2,3,4,5,6]   Done! k = 6 items total.
```

7. **Full program**

> 📂 Also saved as [`src/day25/q97_merge_sorted_arrays.c`](../src/day25/q97_merge_sorted_arrays.c)

```c
#include <stdio.h>

#define MAX 100  /* biggest list size we allow for each array */

int main(void) {
    int a[MAX], b[MAX], result[2 * MAX];
    int n, m;

    /* Read list A */
    printf("Size of list A: ");
    if (scanf("%d", &n) != 1 || n < 0 || n > MAX) return 0;  /* guard bounds */
    printf("Enter %d sorted numbers for A: ", n);
    for (int x = 0; x < n; x++)
        scanf("%d", &a[x]);

    /* Read list B */
    printf("Size of list B: ");
    if (scanf("%d", &m) != 1 || m < 0 || m > MAX) return 0;  /* guard bounds */
    printf("Enter %d sorted numbers for B: ", m);
    for (int y = 0; y < m; y++)
        scanf("%d", &b[y]);

    /* Two-pointer merge */
    int i = 0, j = 0, k = 0;
    while (i < n && j < m) {
        if (a[i] <= b[j]) {     /* pick the smaller front value */
            result[k++] = a[i++];
        } else {
            result[k++] = b[j++];
        }
    }
    /* Copy whatever is left over (only one of these loops will run) */
    while (i < n) result[k++] = a[i++];
    while (j < m) result[k++] = b[j++];

    /* Print the merged sorted list */
    printf("Merged sorted array: ");
    for (int p = 0; p < k; p++)
        printf("%d ", result[p]);
    printf("\n");

    return 0;
}
```

8. **Dry run** (for `a=[1,3,5]`, `b=[2,4,6]`)

| Step | i | j | compare | took | k | result |
|------|---|---|---------|------|---|--------|
| 1 | 0 | 0 | 1 <= 2 | 1 | 1 | [1] |
| 2 | 1 | 0 | 3 <= 2? no | 2 | 2 | [1,2] |
| 3 | 1 | 1 | 3 <= 4 | 3 | 3 | [1,2,3] |
| 4 | 2 | 1 | 5 <= 4? no | 4 | 4 | [1,2,3,4] |
| 5 | 2 | 2 | 5 <= 6 | 5 | 5 | [1,2,3,4,5] |
| 6 | 3 | 2 | A empty → copy leftover | 6 | 6 | [1,2,3,4,5,6] |

9. **Sample input / output**

```text
Size of list A: 3
Enter 3 sorted numbers for A: 1 3 5
Size of list B: 3
Enter 3 sorted numbers for B: 2 4 6
Merged sorted array: 1 2 3 4 5 6
```

10. **Watch out!** ⚠️
- Don't forget the **leftover loops**. If you stop after the main while-loop, the tail of the longer list goes missing.
- Use a separate `k` for the result. Reusing `i` or `j` will overwrite your own data.
- The input lists must *already* be sorted — merge does not sort an unsorted list.
- Make the result big enough: it must hold `n + m` numbers.

11. **Speed (complexity)**
We touch each number from both lists exactly once, so it's fast — **O(n + m)** time. We use one extra list of size `n + m`, so **O(n + m)** space.

12. **Interview tip** 🎯
Say the magic words "two-pointer merge in O(n+m)" — this is literally the merge half of merge sort, and interviewers love hearing you connect the dots.

---

### Q98 — Find common characters in strings

> Companies: Microsoft, Adobe, Paytm

1. **What is it asking?**
Given two words (strings), find the letters that appear in **both** words. List each shared letter once.
Example: `"hello"` and `"world"` → the shared letters are `l` and `o` → output `l o`.

2. **Real-life analogy** 💡
You and a friend each write your list of favourite fruits. The "common" fruits are the ones that appear on *both* lists — like finding the overlap between two circles. 🍎

3. **New ideas you'll meet here**
- **String** — a word stored as a row of letters ending with a hidden stop sign `\0`.
- **ASCII code** — every letter secretly has a number; for example `a` is 97 and `b` is 98.
- **Frequency / seen array** — a row of 26 boxes, one per letter, used to mark "this letter showed up".
- **strlen** — a ready-made helper that tells you how many letters are in a string.
- **for-loop** — repeat once for each letter.
- **Index from a letter** — `ch - 'a'` turns a letter into a box number from 0 to 25.

4. **The plan (in human words)**
   1. Read the two words.
   2. Make a 26-box checklist `seenA`, all zeros. Walk through word A; for each lowercase letter, mark its box as 1 ("seen in A").
   3. Make a second 26-box checklist `result`, all zeros. Walk through word B; if a letter is marked in `seenA` **and** not yet printed, mark it in `result`.
   4. Print every letter whose `result` box is 1, from `a` to `z`.

5. **Diagram**

```mermaid
flowchart TD
    A["zero out seenA and result"] --> B["walk word A: mark seenA at each letter"]
    B --> C["walk word B"]
    C --> D{"letter is in seenA ?"}
    D -- yes --> E["mark result for that letter"]
    D -- no --> F["skip it"]
    E --> G{"more letters in B ?"}
    F --> G
    G -- yes --> C
    G -- no --> H["print letters where result is 1"]
```

```text
26 boxes (one per letter), index 0 = 'a' ... index 25 = 'z'

word A = "hello"  -> seenA marks h, e, l, o as 1
                     a b c d e f g h i j k l m n o ...
                     0 0 0 0 1 0 0 1 0 0 0 1 0 0 1 ...

word B = "world"  -> letters o and l are also in seenA -> common = l, o
```

6. **Build it step by step**

First, read both words and make the checklists.

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char a[100], b[100];
    int seenA[26] = {0};      /* 0 = not seen in A, 1 = seen in A */
    int result[26] = {0};     /* 0 = not common, 1 = common */

    printf("Word A: ");
    scanf("%99s", a);         /* %99s stops at space and is safe */
    printf("Word B: ");
    scanf("%99s", b);
    return 0;
}
```

```text
If we type:  hello   world
Then a = "hello", b = "world". Both checklists are all zeros for now.
```

Now mark every lowercase letter of word A.

```c
    for (int i = 0; a[i] != '\0'; i++) {
        if (a[i] >= 'a' && a[i] <= 'z')
            seenA[a[i] - 'a'] = 1;   /* 'h'-'a' = 7, so box 7 = 1 */
    }
```

```text
After scanning "hello": seenA has 1 at e(4), h(7), l(11), o(14).
(Notice the two l's just set box 11 to 1 again — that's fine.)
```

Now walk word B and mark the shared letters.

```c
    for (int i = 0; b[i] != '\0'; i++) {
        if (b[i] >= 'a' && b[i] <= 'z') {
            int box = b[i] - 'a';
            if (seenA[box] == 1)
                result[box] = 1;     /* it is in BOTH words */
        }
    }
```

```text
Scanning "world": w(no), o(yes!), r(no), l(yes!), d(no)
result now has 1 at l(11) and o(14).
```

7. **Full program**

> 📂 Also saved as [`src/day25/q98_common_characters.c`](../src/day25/q98_common_characters.c)

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char a[100], b[100];
    int seenA[26] = {0};   /* which lowercase letters appear in word A */
    int result[26] = {0};  /* which letters appear in BOTH words */

    printf("Word A: ");
    if (scanf("%99s", a) != 1) return 0;
    printf("Word B: ");
    if (scanf("%99s", b) != 1) return 0;

    /* Step 1: mark every lowercase letter found in A */
    for (int i = 0; a[i] != '\0'; i++) {
        if (a[i] >= 'a' && a[i] <= 'z')
            seenA[a[i] - 'a'] = 1;
    }

    /* Step 2: a letter of B that is also in A is a common letter */
    for (int i = 0; b[i] != '\0'; i++) {
        if (b[i] >= 'a' && b[i] <= 'z') {
            int box = b[i] - 'a';
            if (seenA[box] == 1)
                result[box] = 1;
        }
    }

    /* Step 3: print common letters in a..z order, each once */
    printf("Common characters: ");
    int found = 0;
    for (int c = 0; c < 26; c++) {
        if (result[c] == 1) {
            printf("%c ", 'a' + c);   /* box 11 -> 'a'+11 = 'l' */
            found = 1;
        }
    }
    if (!found)
        printf("(none)");
    printf("\n");

    return 0;
}
```

8. **Dry run** (for `a="hello"`, `b="world"`)

| Step | reading | action | seenA / result |
|------|---------|--------|----------------|
| 1 | A: h e l l o | mark in seenA | seenA: e,h,l,o |
| 2 | B: w | not in seenA | result unchanged |
| 3 | B: o | in seenA → mark | result: o |
| 4 | B: r | not in seenA | result unchanged |
| 5 | B: l | in seenA → mark | result: l, o |
| 6 | B: d | not in seenA | result: l, o |
| 7 | print a..z | result l,o set | output: `l o` |

9. **Sample input / output**

```text
Word A: hello
Word B: world
Common characters: l o
```

10. **Watch out!** ⚠️
- Printing straight from word B without a checklist gives **duplicates**. The 26-box `result` keeps each letter once.
- `b[i] - 'a'` only makes sense for lowercase `a`–`z`. Guard with the `if` so other characters don't crash you.
- A string ends at `\0` (the hidden stop sign), so loop `while (s[i] != '\0')` — not past it.
- This version handles lowercase letters; mention to the interviewer you could lowercase the input first to handle capitals.

11. **Speed (complexity)**
We scan each word once, plus a tiny fixed loop of 26 boxes. So it's **O(lenA + lenB)** time and **O(1)** extra space (just two fixed 26-box arrays).

12. **Interview tip** 🎯
Whenever you hear "letters" or "characters", think of a fixed **26-box counting array** — it turns most string puzzles into one fast pass.

---

### Q99 — Sort names alphabetically

> Companies: Amazon, Deloitte, Capgemini

1. **What is it asking?**
Given a list of names, print them in **dictionary order** (A to Z).
Example: `["Ravi", "Amit", "Charu"]` → output `Amit, Charu, Ravi`.

2. **Real-life analogy** 💡
Like a teacher arranging the attendance register so all the names are in alphabetical order — easy to find anyone. 📒

3. **New ideas you'll meet here**
- **2-D character array** — a list of words; `names[i]` is one whole word, like a shelf of strips of paper.
- **strcmp** — a ready-made helper: it returns a negative number if the first word comes before the second in the dictionary, zero if equal, positive if after.
- **strcpy** — copies one word into another spot (we use it to swap whole words).
- **Bubble sort** — repeatedly compare neighbours and swap the out-of-order pair until everything is sorted.
- **nested loop** — a loop inside a loop, needed to compare many pairs.

4. **The plan (in human words)**
   1. Read how many names (`n`), then read each name into row `i` of the 2-D array.
   2. Use bubble sort: go through the list again and again. Each pass, compare neighbour `names[j]` with `names[j+1]`.
   3. If `strcmp(names[j], names[j+1])` is positive (left word comes *after* right word), swap the two words using a temporary word and `strcpy`.
   4. After all passes the list is sorted; print every name.

5. **Diagram**

```mermaid
flowchart TD
    A["read n names"] --> B["i = 0 (pass number)"]
    B --> C{"i &lt; n - 1 ?"}
    C -- no --> H["print all names"]
    C -- yes --> D["j = 0"]
    D --> E{"j &lt; n - 1 - i ?"}
    E -- no --> G["i = i + 1"]
    G --> C
    E -- yes --> F{"strcmp left right &gt; 0 ?"}
    F -- yes --> I["swap the two names, j = j + 1"]
    F -- no --> J["j = j + 1"]
    I --> E
    J --> E
```

```text
names (each row is one word):
  row 0: "Ravi"
  row 1: "Amit"
  row 2: "Charu"

strcmp("Ravi","Amit") > 0  -> R after A -> swap
After sorting rows: "Amit", "Charu", "Ravi"
```

6. **Build it step by step**

First, read the names into a 2-D array.

```c
#include <stdio.h>
#include <string.h>
#define MAX 50    /* up to 50 names */
#define LEN 50    /* each name up to 49 letters */

int main(void) {
    char names[MAX][LEN];
    int n;

    printf("How many names? ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++)
        scanf("%49s", names[i]);   /* read one whole word per row */
    return 0;
}
```

```text
If we type:  3  Ravi Amit Charu
Then names[0]="Ravi", names[1]="Amit", names[2]="Charu".
```

Now the bubble sort using `strcmp` to compare and `strcpy` to swap.

```c
    char temp[LEN];
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (strcmp(names[j], names[j + 1]) > 0) {  /* left after right */
                strcpy(temp, names[j]);                /* swap whole words */
                strcpy(names[j], names[j + 1]);
                strcpy(names[j + 1], temp);
            }
        }
    }
```

```text
Pass 1: compare Ravi,Amit -> swap -> [Amit, Ravi, Charu]
        compare Ravi,Charu -> swap -> [Amit, Charu, Ravi]
Pass 2: compare Amit,Charu -> in order -> no swap
Sorted: [Amit, Charu, Ravi]
```

7. **Full program**

> 📂 Also saved as [`src/day25/q99_sort_names.c`](../src/day25/q99_sort_names.c)

```c
#include <stdio.h>
#include <string.h>

#define MAX 50   /* how many names we can hold */
#define LEN 50   /* longest name (49 letters + stop sign) */

int main(void) {
    char names[MAX][LEN];
    char temp[LEN];
    int n;

    printf("How many names? ");
    if (scanf("%d", &n) != 1 || n < 0 || n > MAX) return 0;  /* guard bounds */

    printf("Enter %d names:\n", n);
    for (int i = 0; i < n; i++)
        scanf("%49s", names[i]);     /* one word per row, safe width */

    /* Bubble sort: swap neighbours that are out of dictionary order */
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (strcmp(names[j], names[j + 1]) > 0) {
                strcpy(temp, names[j]);
                strcpy(names[j], names[j + 1]);
                strcpy(names[j + 1], temp);
            }
        }
    }

    printf("Sorted names:\n");
    for (int i = 0; i < n; i++)
        printf("%s\n", names[i]);

    return 0;
}
```

8. **Dry run** (for `["Ravi","Amit","Charu"]`)

| Step | j | compare | result | list |
|------|---|---------|--------|------|
| pass1 | 0 | strcmp(Ravi,Amit) > 0 | swap | [Amit,Ravi,Charu] |
| pass1 | 1 | strcmp(Ravi,Charu) > 0 | swap | [Amit,Charu,Ravi] |
| pass2 | 0 | strcmp(Amit,Charu) > 0? no | keep | [Amit,Charu,Ravi] |
| done | - | - | sorted | [Amit,Charu,Ravi] |

9. **Sample input / output**

```text
How many names? 3
Enter 3 names:
Ravi
Amit
Charu
Sorted names:
Amit
Charu
Ravi
```

10. **Watch out!** ⚠️
- You **cannot** swap strings with `=`. Use `strcpy` to copy whole words.
- `strcmp` is case-sensitive: capital letters come *before* lowercase in ASCII, so `"Zoe"` sorts before `"amit"`. Mention `strcasecmp` if case should be ignored.
- The inner loop must stop at `n - 1 - i` so you never read past the last name.
- Give each name enough room (`LEN`) and read with `%49s` to avoid overflow.

11. **Speed (complexity)**
Bubble sort compares many pairs, so it's **O(n²)** comparisons (n is the number of names). Each compare/swap also costs the word length L, giving **O(n² · L)** in the worst case. Extra space is just one temp word — **O(L)**.

12. **Interview tip** 🎯
Sorting words is "regular sorting, but the comparison is `strcmp`" — once you see that, every sort algorithm you know works on strings too.

---

### Q100 — Sort words by length

> Companies: Amazon, Deloitte, Capgemini

1. **What is it asking?**
Given a list of words, print them ordered from **shortest to longest** (fewest letters first).
Example: `["banana", "fig", "apple"]` → output `fig, apple, banana` (lengths 3, 5, 6).

2. **Real-life analogy** 💡
Like lining up pencils from the shortest to the tallest, regardless of colour — here the "height" is how many letters a word has. ✏️

3. **New ideas you'll meet here**
- **2-D character array** — a list of words; each `words[i]` is one whole word.
- **strlen** — a helper that counts the letters in a word (its length).
- **Key for sorting** — the thing we order by; here it is the *length*, not the spelling.
- **Bubble sort** — compare neighbours and swap if out of order.
- **strcpy** — copies a whole word so we can swap two words.
- **nested loop** — a loop inside a loop to compare many pairs.

4. **The plan (in human words)**
   1. Read how many words (`n`), then read each word into the 2-D array.
   2. Bubble sort, but compare `strlen(words[j])` with `strlen(words[j+1])`.
   3. If the left word is *longer* than the right word, swap them (so shorter floats left).
   4. Print the words; they now go shortest to longest.

5. **Diagram**

```mermaid
flowchart TD
    A["read n words"] --> B["i = 0 (pass number)"]
    B --> C{"i &lt; n - 1 ?"}
    C -- no --> H["print all words"]
    C -- yes --> D["j = 0"]
    D --> E{"j &lt; n - 1 - i ?"}
    E -- no --> G["i = i + 1"]
    G --> C
    E -- yes --> F{"len of left &gt; len of right ?"}
    F -- yes --> I["swap the two words, j = j + 1"]
    F -- no --> J["j = j + 1"]
    I --> E
    J --> E
```

```text
words and their lengths:
  row 0: "banana" (len 6)
  row 1: "fig"    (len 3)
  row 2: "apple"  (len 5)

6 > 3 -> swap banana,fig ... keep going ...
Sorted by length: fig(3), apple(5), banana(6)
```

6. **Build it step by step**

First, read the words.

```c
#include <stdio.h>
#include <string.h>
#define MAX 50
#define LEN 50

int main(void) {
    char words[MAX][LEN];
    int n;

    printf("How many words? ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++)
        scanf("%49s", words[i]);
    return 0;
}
```

```text
If we type:  3  banana fig apple
Then words[0]="banana", words[1]="fig", words[2]="apple".
```

Now bubble sort, comparing lengths with `strlen`.

```c
    char temp[LEN];
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (strlen(words[j]) > strlen(words[j + 1])) {  /* left is longer */
                strcpy(temp, words[j]);
                strcpy(words[j], words[j + 1]);
                strcpy(words[j + 1], temp);
            }
        }
    }
```

```text
Pass 1: len(banana)=6 > len(fig)=3 -> swap -> [fig, banana, apple]
        len(banana)=6 > len(apple)=5 -> swap -> [fig, apple, banana]
Pass 2: len(fig)=3 > len(apple)=5? no -> keep
Sorted: [fig, apple, banana]
```

7. **Full program**

> 📂 Also saved as [`src/day25/q100_sort_words_by_length.c`](../src/day25/q100_sort_words_by_length.c)

```c
#include <stdio.h>
#include <string.h>

#define MAX 50   /* how many words we can hold */
#define LEN 50   /* longest word (49 letters + stop sign) */

int main(void) {
    char words[MAX][LEN];
    char temp[LEN];
    int n;

    printf("How many words? ");
    if (scanf("%d", &n) != 1 || n < 0 || n > MAX) return 0;  /* guard bounds */

    printf("Enter %d words:\n", n);
    for (int i = 0; i < n; i++)
        scanf("%49s", words[i]);

    /* Bubble sort by length: longer word sinks to the right */
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (strlen(words[j]) > strlen(words[j + 1])) {
                strcpy(temp, words[j]);
                strcpy(words[j], words[j + 1]);
                strcpy(words[j + 1], temp);
            }
        }
    }

    printf("Words sorted by length:\n");
    for (int i = 0; i < n; i++)
        printf("%s (%zu)\n", words[i], strlen(words[i]));  /* %zu for strlen */

    return 0;
}
```

8. **Dry run** (for `["banana","fig","apple"]`)

| Step | j | lengths | compare | list |
|------|---|---------|---------|------|
| pass1 | 0 | 6 vs 3 | 6 > 3 → swap | [fig,banana,apple] |
| pass1 | 1 | 6 vs 5 | 6 > 5 → swap | [fig,apple,banana] |
| pass2 | 0 | 3 vs 5 | 3 > 5? no | [fig,apple,banana] |
| done | - | - | sorted | [fig,apple,banana] |

9. **Sample input / output**

```text
How many words? 3
Enter 3 words:
banana
fig
apple
Words sorted by length:
fig (3)
apple (5)
banana (6)
```

10. **Watch out!** ⚠️
- Compare the **lengths** (`strlen`), not the words themselves — that is the whole twist of this problem.
- `strlen` returns a `size_t`, so print it with `%zu`, not `%d`.
- Words of equal length keep their original order here (this is fine; mention it is a "stable-looking" result).
- As before, swap with `strcpy`, never with `=`.

11. **Speed (complexity)**
Bubble sort does about **O(n²)** comparisons. Calling `strlen` each time costs the word length, so to be tidy you could store lengths once; as written it is **O(n² · L)** worst case. Extra space is one temp word — **O(L)**.

12. **Interview tip** 🎯
Sorting is always "pick your comparison": spelling → `strcmp`, size → `strlen`. Name the key you sort by and the rest is the same machinery.

---

## ✅ Recap

- **Merge two sorted arrays** with the **two-pointer trick** in one fast pass — O(n + m).
- **Common characters** become easy with a fixed **26-box checklist** per letter (ASCII `ch - 'a'`).
- **Sorting names** is normal sorting where the comparison is **`strcmp`** and the swap uses **`strcpy`**.
- **Sorting words by length** is the same machinery, but the key is **`strlen`** instead of spelling.
- Big lesson: arrays and strings team up all the time — and "what do I compare, and how do I swap?" answers most of these puzzles. 🎉

Next: [Day 26](../docs/day26.md)
