# Day 24 — Strings (part 4): rotation, compression, cleaning

Welcome back! 👋 Today we keep playing with **strings** (a string is just a row of letters stored in the computer, like the word `"hello"`). We will learn how to check if one word is a *rotation* of another, how to *squeeze* repeated letters to make text shorter, how to find the *longest word* in a sentence, and how to *remove duplicate letters*. These four tricks show up again and again in placement interviews, so getting comfy with them is a real superpower.

## 🎯 What you'll learn today
- How to check if a string is a **rotation** of another (using a clever "double the string" trick).
- How to do **run-length compression** (turning `aaabb` into `a3b2`).
- How to scan a sentence and find the **longest word**.
- How to **remove duplicate characters** so each letter appears only once.
- Helper tools along the way: `strlen`, `strstr`, `strcmp`, loops, counters, ASCII, and a simple "seen before?" tracker.

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q93 | Check string rotation | Microsoft, Adobe, Paytm | [`src/day24/q93_string_rotation.c`](../src/day24/q93_string_rotation.c) |
| Q94 | Compress a string (run-length) | Microsoft, Adobe, Paytm | [`src/day24/q94_compress_string.c`](../src/day24/q94_compress_string.c) |
| Q95 | Find longest word | TCS, Infosys, Wipro | [`src/day24/q95_longest_word.c`](../src/day24/q95_longest_word.c) |
| Q96 | Remove duplicate characters | Microsoft, Adobe, Paytm | [`src/day24/q96_remove_duplicate_chars.c`](../src/day24/q96_remove_duplicate_chars.c) |

---

### Q93 — Check string rotation
> Companies: Microsoft, Adobe, Paytm

1. **What is it asking?**
   A *rotation* means taking some letters from the front of a word and moving them to the back, without changing their order. We are given two words and must answer: is the second word just a rotated version of the first?
   Example: `"abcde"` rotated becomes `"cdeab"` (we moved `ab` to the back). So input `"abcde"` and `"cdeab"` → output `YES`. But `"abcde"` and `"abced"` → output `NO`.

2. **Real-life analogy** 💡
   Think of beads on a *closed loop* of string (a bracelet). If you just slide the beads around the loop without removing any, the necklace is the "same" — only the starting point changed. Rotation is sliding the start point.

3. **New ideas you'll meet here**
   - **String** — a row of characters ending with a hidden "stop" marker called the null character `'\0'`.
   - **`strlen`** — a ready-made tool that counts how many letters are in a string (not counting the stop marker).
   - **Concatenation (joining)** — gluing two strings end to end, like `"ab" + "cd"` = `"abcd"`. In C we use `strcat`.
   - **`strstr`** — a ready-made tool that searches for a small string *inside* a bigger string and tells you if it is there.
   - **The doubling trick** — if you glue a word to itself (`s + s`), every possible rotation of that word hides somewhere inside the result.

4. **The plan (in human words)**
   1. Read both words, call them `a` and `b`.
   2. If they have different lengths, they can never be rotations → answer `NO`.
   3. Make a new string `temp = a + a` (the first word stuck to itself).
   4. Search for `b` inside `temp`.
   5. If `b` is found inside `temp`, answer `YES`, otherwise `NO`.

5. **Diagram**

```mermaid
flowchart TD
    A["Read words a and b"] --> B{"length of a equals length of b ?"}
    B -- no --> C["Print NO"]
    B -- yes --> D["temp = a joined with a"]
    D --> E{"is b found inside temp ?"}
    E -- yes --> F["Print YES"]
    E -- no --> C
```

Here is the doubling trick drawn out for `a = "abcde"` and `b = "cdeab"`:

```text
temp = a + a:

index:  0 1 2 3 4 5 6 7 8 9
value:  a b c d e a b c d e
                ^---------^
                c d e a b   <-- b lives here, so YES!
```

6. **Build it step by step**

Step A — read the two words and compare their lengths:

```c
#include <stdio.h>
#include <string.h>   /* gives us strlen, strcat, strstr */

int main(void) {
    char a[101], b[101];      /* room for up to 100 letters + stop marker */
    scanf("%100s", a);        /* %s reads one word (stops at a space) */
    scanf("%100s", b);

    /* strlen counts the letters in each word */
    if (strlen(a) != strlen(b)) {
        printf("NO\n");       /* different sizes can never match */
        return 0;
    }
    return 0;
}
```

For input `abcde abcd` the lengths are 5 and 4, so it prints:

```text
NO
```

Step B — build `temp = a + a` and search:

```c
    char temp[202];           /* two copies need double the room */
    strcpy(temp, a);          /* copy a into temp */
    strcat(temp, a);          /* glue another a onto the end */

    /* strstr returns a real address if b is inside temp,
       or NULL (nothing) if it is not */
    if (strstr(temp, b) != NULL) {
        printf("YES\n");
    } else {
        printf("NO\n");
    }
```

For `a = "abcde"`, `temp` becomes `"abcdeabcde"`, and `b = "cdeab"` is found inside, so it prints:

```text
YES
```

7. **Full program**

> 📂 Also saved as [`src/day24/q93_string_rotation.c`](../src/day24/q93_string_rotation.c)

```c
#include <stdio.h>
#include <string.h>   /* strlen, strcpy, strcat, strstr */

int main(void) {
    char a[101], b[101];   /* each word: up to 100 letters + '\0' */
    char temp[202];        /* a + a needs double the space */

    /* Read two words. %100s guards against overflow. */
    if (scanf("%100s", a) != 1) return 0;
    if (scanf("%100s", b) != 1) return 0;

    /* Different lengths => cannot be rotations of each other. */
    if (strlen(a) != strlen(b)) {
        printf("NO\n");
        return 0;
    }

    /* Special case: two empty words are trivially rotations.
       (strlen 0 == strlen 0 already handled above, but strstr
        on empty b also returns YES, so we are safe.) */

    strcpy(temp, a);   /* temp = a            */
    strcat(temp, a);   /* temp = a + a        */

    /* If b hides anywhere inside a+a, b is a rotation of a. */
    if (strstr(temp, b) != NULL) {
        printf("YES\n");
    } else {
        printf("NO\n");
    }

    return 0;
}
```

8. **Dry run** (for `a = "abcde"`, `b = "cdeab"`)

| Step | What we do | Values | Output |
|------|------------|--------|--------|
| 1 | read words | a = "abcde", b = "cdeab" | |
| 2 | compare lengths | 5 == 5, keep going | |
| 3 | temp = a | temp = "abcde" | |
| 4 | temp = a + a | temp = "abcdeabcde" | |
| 5 | search b in temp | found at index 2 | |
| 6 | print result | | `YES` |

9. **Sample input / output**

```text
Input:
abcde
cdeab

Output:
YES
```

10. **Watch out!** ⚠️
    - Forgetting the length check first — `strstr` could give a wrong YES if `b` is shorter than `a`.
    - Making `temp` too small. It must hold *two* copies plus the stop marker (`2 * 100 + 1 = 201`, so we use 202).
    - Using `==` to compare strings (that compares addresses, not letters). Use the tools above instead.

11. **Speed (complexity)**
    We glue the string once and search once. The search looks through about `2n` letters, so it is fast — roughly **O(n)** time (a little more in the worst case for the search) and **O(n)** extra space for `temp`.

12. **Interview tip** 🎯
    Say the magic line: "A string `b` is a rotation of `a` if and only if `b` is a substring of `a + a` (and they are the same length)."

---

### Q94 — Compress a string (run-length)
> Companies: Microsoft, Adobe, Paytm

1. **What is it asking?**
   We squeeze a string by replacing each *run* (a group of the same letter repeated next to each other) with that letter followed by how many times it repeated.
   Example: input `"aaabb"` → output `"a3b2"`. Input `"abc"` → output `"a1b1c1"`.

2. **Real-life analogy** 💡
   Imagine counting sheep jumping a fence: "white, white, white, black, black". Instead of saying each one, you shout "3 white, 2 black". That short summary is run-length compression.

3. **New ideas you'll meet here**
   - **Run** — a stretch of the *same* character sitting side by side, like the `aaa` in `aaabb`.
   - **Counter variable** — a number we keep adding 1 to, to count repeats.
   - **`while` loop** — repeat steps while a condition is still true.
   - **Comparing neighbours** — checking if the current letter equals the next letter `s[i] == s[i+1]`.
   - **Printing a number with `%d`** — `%d` is the printf code that prints a whole number.

4. **The plan (in human words)**
   1. Read the string `s`.
   2. Start at the first letter, index `i = 0`.
   3. Set a `count = 1` for the current letter.
   4. While the next letter is the same as the current one, add 1 to `count` and step forward.
   5. Print the letter, then print `count`.
   6. Move to the first letter of the next run and repeat until the string ends.

5. **Diagram**

```mermaid
flowchart TD
    A["i = 0"] --> B{"i &lt; length ?"}
    B -- no --> Z["Done"]
    B -- yes --> C["count = 1"]
    C --> D{"next letter equals current ?"}
    D -- yes --> E["count = count + 1 and i = i + 1"]
    E --> D
    D -- no --> F["Print letter then print count"]
    F --> G["i = i + 1"]
    G --> B
```

Walking through `"aaabb"`:

```text
index:  0 1 2 3 4
value:  a a a b b
        |-----| |-|
        run of   run of
        a (3)    b (2)

output: a 3 b 2  -> "a3b2"
```

6. **Build it step by step**

Step A — read the string and set up the outer loop:

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char s[101];
    scanf("%100s", s);

    int n = (int)strlen(s);   /* how many letters */
    int i = 0;
    while (i < n) {
        /* we will handle one run here */
        i++;                  /* placeholder for now */
    }
    return 0;
}
```

This skeleton just walks across the string. For `"aaabb"` it would loop 5 times (no output yet).

Step B — count each run and print it:

```c
    while (i < n) {
        int count = 1;                 /* current letter seen once */
        /* keep counting while the NEXT letter is the same */
        while (i + 1 < n && s[i] == s[i + 1]) {
            count++;
            i++;
        }
        printf("%c%d", s[i], count);   /* letter, then how many */
        i++;                           /* jump to the next run */
    }
    printf("\n");
```

For `"aaabb"` this prints:

```text
a3b2
```

7. **Full program**

> 📂 Also saved as [`src/day24/q94_compress_string.c`](../src/day24/q94_compress_string.c)

```c
#include <stdio.h>
#include <string.h>   /* strlen */

int main(void) {
    char s[101];      /* up to 100 letters + '\0' */

    if (scanf("%100s", s) != 1) return 0;

    int n = (int)strlen(s);
    int i = 0;

    /* Walk run by run. Each pass handles one group of equal letters. */
    while (i < n) {
        int count = 1;  /* we have already "seen" s[i] once */

        /* While the next letter is the same, grow the count. */
        while (i + 1 < n && s[i] == s[i + 1]) {
            count++;
            i++;
        }

        /* Print this letter and how many times it repeated. */
        printf("%c%d", s[i], count);

        i++;            /* move past this run to the next one */
    }

    printf("\n");
    return 0;
}
```

8. **Dry run** (for `s = "aaabb"`, `n = 5`)

| Step | i | count | s[i] | output so far |
|------|---|-------|------|---------------|
| start | 0 | 1 | a | "" |
| inner: a==a | 1 | 2 | a | "" |
| inner: a==a | 2 | 3 | a | "" |
| a!=b, print | 2 | 3 | a | "a3" |
| i++ | 3 | 1 | b | "a3" |
| inner: b==b | 4 | 2 | b | "a3" |
| end of string, print | 4 | 2 | b | "a3b2" |
| i++ | 5 | - | - | "a3b2" (loop ends) |

9. **Sample input / output**

```text
Input:
aaabbbcccd

Output:
a3b3c3d1
```

10. **Watch out!** ⚠️
    - Reading past the end: always check `i + 1 < n` *before* peeking at `s[i + 1]`.
    - Resetting `count` to `1` (not `0`) at the start of each run, because you have already seen the current letter once.
    - Forgetting the final `i++` after printing — you would loop forever on the same letter.

11. **Speed (complexity)**
    Each letter is looked at once as we slide across, so it is fast — **O(n)** time. We only use a few small variables, so **O(1)** extra space (we print directly).

12. **Interview tip** 🎯
    Mention the edge case: real-world compression often only keeps the compressed version if it is actually *shorter* (e.g. `"abc"` → `"a1b1c1"` is longer, so you might return the original).

---

### Q95 — Find longest word
> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
   Given a sentence (words separated by spaces), find and print the longest single word.
   Example: input `"the quick brown fox"` → output `"quick"` (it has 5 letters; if there is a tie, we keep the first one).

2. **Real-life analogy** 💡
   Imagine kids standing in a line and you want to find the tallest one. You walk down the line, remembering the tallest height seen so far, and update your memory whenever someone taller appears.

3. **New ideas you'll meet here**
   - **Sentence with spaces** — to read a whole line (with spaces) we use `fgets` instead of `%s` (which stops at a space).
   - **`fgets`** — a tool that reads a full line of text, including spaces, up to a size limit.
   - **Tokenizing (splitting)** — chopping a sentence into separate words. `strtok` does this using spaces as the "cut here" marks.
   - **`strtok`** — a tool that hands you one word at a time from a string.
   - **"Best so far" pattern** — keep a memory of the best answer found while scanning.
   - **`strcpy`** — copies one string into another (so we can save the current best word).

4. **The plan (in human words)**
   1. Read the whole line into `line`.
   2. Get the first word using `strtok`.
   3. Keep a `longest` word; start it as the first word.
   4. For every next word, if it is longer than `longest`, copy it into `longest`.
   5. When there are no more words, print `longest`.

5. **Diagram**

```mermaid
flowchart TD
    A["Read line"] --> B["word = first token"]
    B --> C["longest = word"]
    C --> D{"another word ?"}
    D -- no --> Z["Print longest"]
    D -- yes --> E["word = next token"]
    E --> F{"length of word &gt; length of longest ?"}
    F -- yes --> G["longest = word"]
    F -- no --> D
    G --> D
```

For `"the quick brown fox"`:

```text
words:   the   quick   brown   fox
lengths:  3      5       5       3
                 ^ first 5-letter word wins on ties
longest -> "quick"
```

6. **Build it step by step**

Step A — read the line and grab the first word:

```c
#include <stdio.h>
#include <string.h>   /* strtok, strlen, strcpy */

int main(void) {
    char line[201];
    char longest[101] = "";   /* start empty */

    fgets(line, sizeof(line), stdin);   /* read the whole line */

    /* strtok cuts the line at spaces and newlines.
       " \n" means: treat space and newline as separators. */
    char *word = strtok(line, " \n");
    if (word != NULL) {
        strcpy(longest, word);   /* first word is our first "best" */
    }
    return 0;
}
```

After this, for `"the quick brown fox"`, `longest` holds `"the"`.

Step B — loop through the rest and keep the longest:

```c
    while (word != NULL) {
        if (strlen(word) > strlen(longest)) {
            strcpy(longest, word);   /* found a longer word, remember it */
        }
        word = strtok(NULL, " \n");  /* NULL means: continue same line */
    }
    printf("%s\n", longest);
```

This walks through `the`, `quick`, `brown`, `fox` and ends with:

```text
quick
```

7. **Full program**

> 📂 Also saved as [`src/day24/q95_longest_word.c`](../src/day24/q95_longest_word.c)

```c
#include <stdio.h>
#include <string.h>   /* strtok, strlen, strcpy */

int main(void) {
    char line[201];           /* the full sentence */
    char longest[201] = "";   /* the best word so far, starts empty */

    /* Read a whole line (spaces included). */
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return 0;             /* no input at all */
    }

    /* Get the first word. " \n" are the cut marks (space, newline). */
    char *word = strtok(line, " \n");

    /* Walk through every word, remembering the longest. */
    while (word != NULL) {
        if (strlen(word) > strlen(longest)) {
            strcpy(longest, word);
        }
        word = strtok(NULL, " \n");   /* NULL = keep reading same line */
    }

    printf("%s\n", longest);
    return 0;
}
```

8. **Dry run** (for `"the quick brown fox"`)

| Step | word | strlen(word) | longest | longest length |
|------|------|--------------|---------|----------------|
| 1 | the | 3 | (empty) → the | 0 → 3 |
| 2 | quick | 5 | the → quick | 3 → 5 |
| 3 | brown | 5 | quick (not >) | 5 |
| 4 | fox | 3 | quick (not >) | 5 |
| 5 | NULL | - | quick | 5 |
| print | | | `quick` | |

9. **Sample input / output**

```text
Input:
i love programming languages

Output:
programming
```

10. **Watch out!** ⚠️
    - Using `%s` to read — it stops at the first space, so you only get one word. Use `fgets`.
    - Calling `strtok(line, ...)` only the first time; every later call must use `strtok(NULL, ...)`.
    - Using `>` (strictly greater) so the *first* word wins on a tie. Using `>=` would keep the last word instead.

11. **Speed (complexity)**
    We look at each letter of the sentence about once while splitting and measuring, so it is **O(n)** time, where `n` is the sentence length. Extra space is **O(1)** beyond the input (just one saved word).

12. **Interview tip** 🎯
    Clarify the tie rule up front: "If two words share the longest length, should I return the first or the last?" Asking shows care.

---

### Q96 — Remove duplicate characters
> Companies: Microsoft, Adobe, Paytm

1. **What is it asking?**
   Go through a string and keep only the *first* time each character appears; throw away later repeats.
   Example: input `"programming"` → output `"progamin"` (the second `r`, `m`, `g`, etc. are dropped).

2. **Real-life analogy** 💡
   Imagine a guest list at a party door. The first time a person arrives you let them in and tick their name. If the same name shows up again, you say "already inside" and skip them.

3. **New ideas you'll meet here**
   - **ASCII** — every character secretly has a number (for example `'a'` is 97, `'b'` is 98). We can use these numbers as positions.
   - **"Seen" array** — a row of 256 boxes (one per possible character) that remembers whether we have met a character before. `0` means "not yet", `1` means "seen".
   - **`(unsigned char)` cast** — turning a character into its plain non-negative number so it is a safe array index.
   - **Building the answer** — we copy kept characters into a fresh result string.
   - **The stop marker `'\0'`** — we must add it at the end so the result is a proper string.

4. **The plan (in human words)**
   1. Read the string `s`.
   2. Make a `seen` row of 256 boxes, all set to `0`.
   3. Walk through each character `c` of `s`.
   4. If `seen[c]` is `0`, it is new: add `c` to the result and set `seen[c] = 1`.
   5. If `seen[c]` is `1`, skip it (already used).
   6. Put the stop marker at the end and print the result.

5. **Diagram**

```mermaid
flowchart TD
    A["seen boxes all 0, i = 0, j = 0"] --> B{"i &lt; length ?"}
    B -- no --> Y["result at j = stop marker"]
    Y --> Z["Print result"]
    B -- yes --> C{"seen of s at i equals 0 ?"}
    C -- yes --> D["result at j = s at i, then j = j + 1, set seen to 1"]
    C -- no --> E["skip this character"]
    D --> F["i = i + 1"]
    E --> F
    F --> B
```

Tracking `"aabbc"`:

```text
input:   a a b b c
seen?:   no yes no yes no
keep?:   Y  -   Y  -   Y
result:  a     b     c   -> "abc"
```

6. **Build it step by step**

Step A — set up the "seen" boxes and the result holder:

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char s[101];
    scanf("%100s", s);

    int seen[256] = {0};   /* one box per character code, all start 0 */
    char result[101];      /* room for the kept letters + '\0' */
    int j = 0;             /* where the next kept letter goes */
    return 0;
}
```

All 256 boxes start at `0`, meaning "no character has been seen yet".

Step B — keep only first appearances:

```c
    int n = (int)strlen(s);
    for (int i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];   /* safe index 0..255 */
        if (seen[c] == 0) {       /* first time we meet this character */
            result[j] = s[i];     /* keep it */
            j++;
            seen[c] = 1;          /* tick it as seen */
        }
        /* else: already seen, so we just skip it */
    }
    result[j] = '\0';             /* end the result properly */
    printf("%s\n", result);
```

For `"programming"` this prints:

```text
progamin
```

7. **Full program**

> 📂 Also saved as [`src/day24/q96_remove_duplicate_chars.c`](../src/day24/q96_remove_duplicate_chars.c)

```c
#include <stdio.h>
#include <string.h>   /* strlen */

int main(void) {
    char s[101];            /* input: up to 100 letters + '\0' */
    char result[101];       /* output, never longer than input  */
    int seen[256] = {0};    /* seen[c] == 1 means we kept char c */
    int j = 0;              /* next free spot in result          */

    if (scanf("%100s", s) != 1) return 0;

    int n = (int)strlen(s);
    for (int i = 0; i < n; i++) {
        /* Cast to unsigned char so the index is always 0..255,
           even for characters with high codes. */
        unsigned char c = (unsigned char)s[i];

        if (seen[c] == 0) {     /* brand new character */
            result[j] = s[i];   /* keep it in the answer */
            j++;
            seen[c] = 1;        /* remember we have used it */
        }
        /* If already seen, do nothing (skip the duplicate). */
    }

    result[j] = '\0';           /* finish the string with a stop marker */
    printf("%s\n", result);
    return 0;
}
```

8. **Dry run** (for `s = "aabbc"`)

| Step | i | s[i] | seen[s[i]] before | action | result | j |
|------|---|------|-------------------|--------|--------|---|
| 1 | 0 | a | 0 | keep, set seen | "a" | 1 |
| 2 | 1 | a | 1 | skip | "a" | 1 |
| 3 | 2 | b | 0 | keep, set seen | "ab" | 2 |
| 4 | 3 | b | 1 | skip | "ab" | 2 |
| 5 | 4 | c | 0 | keep, set seen | "abc" | 3 |
| end | - | - | - | add '\0' | "abc" | 3 |

9. **Sample input / output**

```text
Input:
mississippi

Output:
misp
```

10. **Watch out!** ⚠️
    - Forgetting `result[j] = '\0';` — without the stop marker, `printf("%s", ...)` prints garbage.
    - Using `int` as the index without the `(unsigned char)` cast — some characters could become negative and crash.
    - Mixing up `i` (reads input) and `j` (writes output). They move at different speeds.

11. **Speed (complexity)**
    We look at each character once, and each box check is instant, so it is **O(n)** time. The `seen` array is a fixed 256 boxes, so extra space is **O(1)** (constant).

12. **Interview tip** 🎯
    Say: "I use a fixed 256-size lookup table so each 'have I seen this?' check is O(1) — that keeps the whole pass linear."

---

## ✅ Recap
- **Rotation (Q93):** `b` is a rotation of `a` when they are the same length and `b` appears inside `a + a`. Tools: `strlen`, `strcat`, `strstr`.
- **Compression (Q94):** count each *run* of identical letters and print `letter + count` (so `aaabb` → `a3b2`).
- **Longest word (Q95):** split the sentence with `strtok`, keep the longest word using the "best so far" pattern.
- **Remove duplicates (Q96):** use a 256-box "seen" array and ASCII codes to keep only the first appearance of each character.
- Big idea of the day: a small helper (a counter, a "seen" table, or a clever trick like doubling) turns a scary string problem into a simple one-pass scan. 🎉

Next: [Day 25](../docs/day25.md)
