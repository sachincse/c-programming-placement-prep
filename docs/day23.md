# Day 23 — Strings (part 3): repeating characters & anagrams

Welcome back, friend! 👋 Today we play detective with **strings** (a string is just a row of letters, like the word `"hello"`). We will hunt for letters that show up only once, letters that show up first, words that are secret twins (anagrams), and the letter that appears the most. These four puzzles are super common in interviews because they teach you to **count things** — a skill you'll use forever.

## 🎯 What you'll learn today
- How to **count how many times each letter appears** using a small counting box (an array used like a tally sheet).
- The trick of looping over a string **twice**: once to count, once to decide.
- What an **ASCII code** is and how a letter can be used as a number to pick an array slot.
- How to check if two words are **anagrams** (same letters, shuffled order).
- How to find the **most frequent** letter.

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q89 | Find first non-repeating character | Microsoft, Adobe, Paytm | [`src/day23/q89_first_non_repeating_char.c`](../src/day23/q89_first_non_repeating_char.c) |
| Q90 | Find first repeating character | Microsoft, Adobe, Paytm | [`src/day23/q90_first_repeating_char.c`](../src/day23/q90_first_repeating_char.c) |
| Q91 | Check anagram strings | Microsoft, Adobe, Paytm | [`src/day23/q91_check_anagram.c`](../src/day23/q91_check_anagram.c) |
| Q92 | Find maximum occurring character | Microsoft, Adobe, Paytm | [`src/day23/q92_max_occurring_char.c`](../src/day23/q92_max_occurring_char.c) |

---

### Q89 — Find first non-repeating character
> Companies: Microsoft, Adobe, Paytm

**1. What is it asking?**
We are given a word. We must find the **first letter that appears exactly once** in the whole word (a letter that has no twin). "First" means the one that comes earliest as we read left to right.
Example: input `"swiss"` → the letter `w` appears only once and it is the earliest such letter, so output → `w`.

**2. Real-life analogy** 💡
Imagine a line of kids at school. Some kids brought a twin sibling, some came alone. You walk down the line from the start and point at the **first kid who came alone** (no twin anywhere in the line). That lonely-but-first kid is our answer.

**3. New ideas you'll meet here**
- **String / character array** — a row of letters stored in a box, like `"swiss"`. Each letter sits in its own little slot.
- **`char`** — a data type (a kind of value) that holds exactly one single letter, like `'a'`.
- **ASCII code** — every letter secretly has a number. `'a'` is the number 97, `'b'` is 98, and so on. The computer stores letters as these numbers.
- **Array as a counting box** — an array is a row of numbered boxes. We will keep one box per letter to write down how many times we saw it (a tally sheet).
- **for-loop** — a way to repeat steps, like saying "do this for each letter from start to end."
- **`strlen`** — a ready-made helper that tells us how long the string is (how many letters).
- **array index using a letter** — we turn a letter into a box number by doing `letter - 'a'`, which gives 0 for `'a'`, 1 for `'b'`, etc.

**4. The plan (in human words)**
1. Make a counting box with 26 slots, one for each lowercase letter `a`–`z`, all starting at 0.
2. **First pass:** walk through the word once. For each letter, add 1 to its slot (tally it).
3. **Second pass:** walk through the word again from the start. The first letter whose slot equals exactly 1 is our answer — print it and stop.
4. If no letter has a count of 1, say there is no such letter.

**5. Diagram**

```mermaid
flowchart TD
    A["Start with the word"] --> B["Make 26 count slots all zero"]
    B --> C["First pass: for each letter add 1 to its slot"]
    C --> D["Second pass: look at letters left to right"]
    D --> E{"Is this letter count equal to 1 ?"}
    E -- yes --> F["Print this letter and stop"]
    E -- no --> G{"More letters left ?"}
    G -- yes --> D
    G -- no --> H["Print no unique letter found"]
```

Here is how the word `"swiss"` sits in memory, with index (box number) on top and the letter inside:

```text
index:   0    1    2    3    4
value:  's'  'w'  'i'  's'  's'
```

And the counting box after the first pass (only non-zero slots shown):

```text
letter:  i  s  w
count:   1  3  1
```

**6. Build it step by step**

Step A — read the word and set up the empty counting box.

```c
#include <stdio.h>
#include <string.h>   // gives us strlen

#define MAX 100        // biggest word we will allow

int main(void) {
    char word[MAX];
    int count[26] = {0};   // 26 slots, all zero (one per a..z)

    printf("Enter a word (lowercase): ");
    scanf("%99s", word);   // %99s stops before overflowing word[100]

    int len = (int) strlen(word);  // how many letters
    printf("You typed %d letters\n", len);
    return 0;
}
```

For input `swiss`, the state right now:

```text
word = "swiss", len = 5, count = all zeros
```

Step B — first pass: tally each letter into its slot.

```c
    for (int i = 0; i < len; i++) {
        // word[i] - 'a' turns 'a'->0, 'b'->1 ... so the right slot gets +1
        count[word[i] - 'a']++;
    }
```

After this loop for `swiss`:

```text
count['s'-'a'] = 3, count['w'-'a'] = 1, count['i'-'a'] = 1
```

Step C — second pass: find the first letter whose count is 1.

```c
    int foundIndex = -1;          // -1 means "not found yet"
    for (int i = 0; i < len; i++) {
        if (count[word[i] - 'a'] == 1) {  // appears exactly once
            foundIndex = i;        // remember WHERE we found it
            break;                 // stop at the first one
        }
    }
```

For `swiss`, the loop checks `s`(count 3, no), then `w`(count 1, yes!) → `foundIndex = 1`.

**7. Full program**

> 📂 Also saved as [`src/day23/q89_first_non_repeating_char.c`](../src/day23/q89_first_non_repeating_char.c)

```c
#include <stdio.h>
#include <string.h>   // strlen

#define MAX 100        // biggest word we allow (guards array bounds)

int main(void) {
    char word[MAX];
    int count[26] = {0};   // tally sheet: one slot per letter a..z

    printf("Enter a word (lowercase a-z): ");
    if (scanf("%99s", word) != 1) {   // read safely, check it worked
        printf("No input.\n");
        return 0;
    }

    int len = (int) strlen(word);

    // First pass: count how many times each letter appears.
    for (int i = 0; i < len; i++) {
        count[word[i] - 'a']++;   // letter -> slot number, add 1
    }

    // Second pass: the first letter with a count of exactly 1 wins.
    int foundIndex = -1;
    for (int i = 0; i < len; i++) {
        if (count[word[i] - 'a'] == 1) {
            foundIndex = i;
            break;   // first one only, so we leave immediately
        }
    }

    if (foundIndex == -1) {
        printf("No non-repeating character found.\n");
    } else {
        printf("First non-repeating character: %c\n", word[foundIndex]);
    }

    return 0;
}
```

**8. Dry run** (input `"swiss"`)

| Step | i | letter | count of letter | foundIndex | output |
|------|---|--------|-----------------|------------|--------|
| count s | 0 | s | becomes 1 | -1 | — |
| count w | 1 | w | becomes 1 | -1 | — |
| count i | 2 | i | becomes 1 | -1 | — |
| count s | 3 | s | becomes 2 | -1 | — |
| count s | 4 | s | becomes 3 | -1 | — |
| check s | 0 | s | 3 (not 1) | -1 | — |
| check w | 1 | w | 1 (yes!) | 1 | stop |
| print | — | — | — | 1 | `w` |

**9. Sample input / output**

```text
Enter a word (lowercase a-z): swiss
First non-repeating character: w
```

**10. Watch out!** ⚠️
- Use **two passes**. If you try to decide while counting, you can't know a letter is unique until you've seen the whole word.
- `count[word[i] - 'a']` only works for **lowercase a–z**. Uppercase or spaces would break it; keep input lowercase or convert first.
- Don't forget `break;` — without it you'd keep scanning and might overwrite your answer.
- Always start the count array at `{0}`; an uninitialised array holds garbage numbers.

**11. Speed (complexity)**
We walk the word twice and the counting box has a fixed 26 slots. Two walks over `n` letters is still just "look at each box a couple of times," so it's fast — **O(n) time**, and **O(1) extra space** (26 slots never grows).

**12. Interview tip** 🎯
Say out loud: "I'll use a frequency array of size 26, count in one pass, then scan again for the first letter with count 1." Interviewers love the two-pass phrasing.

---

### Q90 — Find first repeating character
> Companies: Microsoft, Adobe, Paytm

**1. What is it asking?**
Find the **first letter that appears more than once** in the word. "First" means: as you read left to right, which repeated letter shows up earliest.
Example: input `"geeksforgeeks"` → `e` and `g` and `k` and `s` all repeat, but the earliest one to appear is `g`? Let's check: reading left to right the first letter that has a twin somewhere is `g`… actually `e` comes at index 1 and repeats — so output → `e`. (We'll dry-run this carefully below.)

**2. Real-life analogy** 💡
You're checking guests at a party. You walk down the guest list from the top and point at the **first name that you notice was invited twice** (a duplicate). That earliest duplicate is the answer.

**3. New ideas you'll meet here**
- **Frequency array** — same counting box idea from Q89: 26 slots holding "how many times seen."
- **"More than once" check** — instead of `== 1`, we now look for a slot whose count is `> 1` (greater than 1).
- **Two-pass loop** — count first, then scan to find the earliest repeated letter.
- **char and ASCII** — again we turn each letter into a slot number with `letter - 'a'`.
- **`break`** — leave the loop the moment we find our answer.

**4. The plan (in human words)**
1. Make 26 count slots, all zero.
2. First pass: count every letter.
3. Second pass: walk left to right; the first letter whose count is greater than 1 is the answer. Print it and stop.
4. If nothing repeats, say so.

**5. Diagram**

```mermaid
flowchart TD
    A["Start with the word"] --> B["Make 26 count slots all zero"]
    B --> C["First pass: count every letter"]
    C --> D["Second pass: read letters left to right"]
    D --> E{"Is this letter count greater than 1 ?"}
    E -- yes --> F["Print this letter and stop"]
    E -- no --> G{"More letters left ?"}
    G -- yes --> D
    G -- no --> H["Print no repeating letter found"]
```

The word `"geeks"` in memory:

```text
index:   0    1    2    3    4
value:  'g'  'e'  'e'  'k'  's'
```

Counting box after first pass (non-zero slots):

```text
letter:  e  g  k  s
count:   2  1  1  1
```

**6. Build it step by step**

Step A — read the word and count every letter.

```c
#include <stdio.h>
#include <string.h>

#define MAX 100

int main(void) {
    char word[MAX];
    int count[26] = {0};

    printf("Enter a word (lowercase a-z): ");
    if (scanf("%99s", word) != 1) { printf("No input.\n"); return 0; }

    int len = (int) strlen(word);
    for (int i = 0; i < len; i++) {
        count[word[i] - 'a']++;   // tally each letter
    }
    return 0;
}
```

For `geeks` the box becomes: `e=2, g=1, k=1, s=1`.

Step B — scan again for the first letter with count greater than 1.

```c
    int foundIndex = -1;
    for (int i = 0; i < len; i++) {
        if (count[word[i] - 'a'] > 1) {  // appears 2 or more times
            foundIndex = i;
            break;
        }
    }
```

For `geeks`: `g`(count 1, no), `e`(count 2, yes!) → `foundIndex = 1`, answer `e`.

**7. Full program**

> 📂 Also saved as [`src/day23/q90_first_repeating_char.c`](../src/day23/q90_first_repeating_char.c)

```c
#include <stdio.h>
#include <string.h>   // strlen

#define MAX 100

int main(void) {
    char word[MAX];
    int count[26] = {0};   // frequency of each letter a..z

    printf("Enter a word (lowercase a-z): ");
    if (scanf("%99s", word) != 1) {
        printf("No input.\n");
        return 0;
    }

    int len = (int) strlen(word);

    // First pass: count each letter.
    for (int i = 0; i < len; i++) {
        count[word[i] - 'a']++;
    }

    // Second pass: first letter whose count is greater than 1.
    int foundIndex = -1;
    for (int i = 0; i < len; i++) {
        if (count[word[i] - 'a'] > 1) {
            foundIndex = i;
            break;   // earliest repeated letter, so stop now
        }
    }

    if (foundIndex == -1) {
        printf("No repeating character found.\n");
    } else {
        printf("First repeating character: %c\n", word[foundIndex]);
    }

    return 0;
}
```

**8. Dry run** (input `"geeks"`)

| Step | i | letter | count of letter | foundIndex | output |
|------|---|--------|-----------------|------------|--------|
| count g | 0 | g | becomes 1 | -1 | — |
| count e | 1 | e | becomes 1 | -1 | — |
| count e | 2 | e | becomes 2 | -1 | — |
| count k | 3 | k | becomes 1 | -1 | — |
| count s | 4 | s | becomes 1 | -1 | — |
| check g | 0 | g | 1 (not > 1) | -1 | — |
| check e | 1 | e | 2 (> 1, yes!) | 1 | stop |
| print | — | — | — | 1 | `e` |

**9. Sample input / output**

```text
Enter a word (lowercase a-z): geeks
First repeating character: e
```

**10. Watch out!** ⚠️
- The condition is `> 1`, **not** `== 2`. A letter might appear 3 or 4 times and should still count.
- "First repeating" means earliest **in the original word order**, so the second-pass scan must start from index 0.
- Same lowercase-only limit applies (the `- 'a'` trick).
- Initialise `foundIndex = -1` so you can tell "nothing found" apart from index 0.

**11. Speed (complexity)**
Count once, scan once — that's two passes over `n` letters with a fixed 26-slot box. So **O(n) time** and **O(1) extra space**.

**12. Interview tip** 🎯
Mention it's the mirror of "first non-repeating": same frequency array, just flip the check from `== 1` to `> 1`.

---

### Q91 — Check anagram strings
> Companies: Microsoft, Adobe, Paytm

**1. What is it asking?**
Given two words, decide if they are **anagrams** — that means they use the **exact same letters the same number of times**, just possibly in a different order.
Example: input `"listen"` and `"silent"` → same letters rearranged → output → `Anagram`. But `"hello"` and `"world"` → different letters → `Not anagram`.

**2. Real-life analogy** 💡
Imagine two bags of alphabet fridge magnets. Pour each bag out and sort the magnets into piles by letter. If both bags have the **same piles with the same heights**, they're anagrams — same magnets, just packed differently.

**3. New ideas you'll meet here**
- **Two strings** — we now read and store two words instead of one.
- **Two counting boxes** — one tally sheet per word, so we can compare them.
- **Comparing arrays slot by slot** — we loop over all 26 slots and check the counts match.
- **Early exit / flag** — a `flag` is a yes/no marker (a variable that's 1 for "still anagram" or 0 for "no"). We can stop early if a length differs.
- **`strlen` for length check** — if the two words have different lengths, they can't be anagrams; we can answer instantly.

**4. The plan (in human words)**
1. Read both words.
2. If their lengths differ, they're **not** anagrams — answer right away.
3. Make two count boxes (26 slots each). Tally word 1 into box 1 and word 2 into box 2.
4. Compare the two boxes slot by slot. If every slot matches, it's an anagram; if any slot differs, it's not.

**5. Diagram**

```mermaid
flowchart TD
    A["Read two words"] --> B{"Same length ?"}
    B -- no --> C["Print Not anagram"]
    B -- yes --> D["Count letters of word1 into box1"]
    D --> E["Count letters of word2 into box2"]
    E --> F["Compare all 26 slots of box1 and box2"]
    F --> G{"All slots equal ?"}
    G -- yes --> H["Print Anagram"]
    G -- no --> C
```

The two boxes for `"listen"` and `"silent"` (non-zero slots):

```text
letter:  e  i  l  n  s  t
box1:    1  1  1  1  1  1     (from "listen")
box2:    1  1  1  1  1  1     (from "silent")
```

They match in every slot → anagram.

**6. Build it step by step**

Step A — read both words and check lengths.

```c
#include <stdio.h>
#include <string.h>

#define MAX 100

int main(void) {
    char a[MAX], b[MAX];

    printf("Enter first word:  ");
    if (scanf("%99s", a) != 1) { printf("No input.\n"); return 0; }
    printf("Enter second word: ");
    if (scanf("%99s", b) != 1) { printf("No input.\n"); return 0; }

    if (strlen(a) != strlen(b)) {
        printf("Not anagram\n");   // different size -> impossible
        return 0;
    }
    return 0;
}
```

For `listen` / `silent`, both have length 6, so we continue.

Step B — tally both words into two boxes.

```c
    int c1[26] = {0};
    int c2[26] = {0};
    int len = (int) strlen(a);   // same as strlen(b) here

    for (int i = 0; i < len; i++) {
        c1[a[i] - 'a']++;   // count letters of first word
        c2[b[i] - 'a']++;   // count letters of second word
    }
```

After this, both boxes hold `e:1 i:1 l:1 n:1 s:1 t:1`.

Step C — compare the boxes slot by slot.

```c
    int isAnagram = 1;   // start hopeful: assume yes (1 = true)
    for (int i = 0; i < 26; i++) {
        if (c1[i] != c2[i]) {   // any mismatch ruins it
            isAnagram = 0;       // 0 = false
            break;
        }
    }
```

All 26 slots match → `isAnagram` stays 1.

**7. Full program**

> 📂 Also saved as [`src/day23/q91_check_anagram.c`](../src/day23/q91_check_anagram.c)

```c
#include <stdio.h>
#include <string.h>   // strlen

#define MAX 100

int main(void) {
    char a[MAX], b[MAX];
    int c1[26] = {0};   // letter counts for word a
    int c2[26] = {0};   // letter counts for word b

    printf("Enter first word:  ");
    if (scanf("%99s", a) != 1) { printf("No input.\n"); return 0; }
    printf("Enter second word: ");
    if (scanf("%99s", b) != 1) { printf("No input.\n"); return 0; }

    // Different lengths can never be anagrams.
    if (strlen(a) != strlen(b)) {
        printf("Not anagram\n");
        return 0;
    }

    int len = (int) strlen(a);

    // Count letters of both words.
    for (int i = 0; i < len; i++) {
        c1[a[i] - 'a']++;
        c2[b[i] - 'a']++;
    }

    // Compare the two frequency boxes slot by slot.
    int isAnagram = 1;   // 1 = true, 0 = false
    for (int i = 0; i < 26; i++) {
        if (c1[i] != c2[i]) {
            isAnagram = 0;
            break;
        }
    }

    if (isAnagram) {
        printf("Anagram\n");
    } else {
        printf("Not anagram\n");
    }

    return 0;
}
```

**8. Dry run** (inputs `"listen"` and `"silent"`)

| Step | what we check | result | isAnagram |
|------|---------------|--------|-----------|
| length | 6 vs 6 | equal, continue | 1 |
| count both | tally listen + silent | both boxes equal | 1 |
| compare slot a..d | all 0 == 0 | match | 1 |
| compare slot e | 1 == 1 | match | 1 |
| compare slots i,l,n,s,t | each 1 == 1 | match | 1 |
| compare rest | all 0 == 0 | match | 1 |
| print | — | — | `Anagram` |

**9. Sample input / output**

```text
Enter first word:  listen
Enter second word: silent
Anagram
```

**10. Watch out!** ⚠️
- Check **lengths first** — it's a quick early "no" and saves work.
- You need **two** counting boxes (or one box where you `++` for word A and `--` for word B, then check all zeros). Don't reuse one box by counting only.
- Lowercase-only again: `"Listen"` with a capital `L` would break the `- 'a'` slot trick unless you convert case.
- Comparing must cover **all 26 slots**, not just the letters you saw.

**11. Speed (complexity)**
We count each word once (`O(n)`) and compare a fixed 26 slots (`O(1)`). Total **O(n) time** and **O(1) extra space**. Much faster than sorting both words and comparing.

**12. Interview tip** 🎯
Say: "Frequency-count both strings and compare — O(n), beating the O(n log n) sort-and-compare approach."

---

### Q92 — Find maximum occurring character
> Companies: Microsoft, Adobe, Paytm

**1. What is it asking?**
Find the letter that appears the **most times** in the word (the "winner" by count). If there's a tie, we'll pick the one that appears earliest in the alphabet (smallest slot).
Example: input `"test"` → `t` appears 2 times, more than any other letter → output → `t`.

**2. Real-life analogy** 💡
Think of an election. Each letter is a candidate, and every time the letter shows up it gets one vote. At the end, the candidate with the **most votes** wins. If two tie, the one whose name comes first alphabetically takes it.

**3. New ideas you'll meet here**
- **Frequency array** — the trusty 26-slot counting box again.
- **Finding the maximum** — we keep a "best so far" value and update it whenever we see something bigger.
- **Tracking the winner's index** — we remember which slot holds the biggest count.
- **Turning a slot back into a letter** — slot 0 is `'a'`, slot 1 is `'b'`; we do `'a' + slot` to rebuild the letter.
- **char and ASCII** — letters and numbers are two sides of the same coin.

**4. The plan (in human words)**
1. Make 26 count slots, all zero.
2. Walk the word and tally each letter.
3. Walk the 26 slots and find the slot with the highest count. Remember that slot.
4. Turn the winning slot back into a letter (`'a' + slot`) and print it.

**5. Diagram**

```mermaid
flowchart TD
    A["Start with the word"] --> B["Make 26 count slots all zero"]
    B --> C["Tally every letter into its slot"]
    C --> D["Set best to slot 0"]
    D --> E["Look at slots 1 to 25 one by one"]
    E --> F{"This slot count greater than best count ?"}
    F -- yes --> G["Remember this slot as best"]
    F -- no --> H{"More slots left ?"}
    G --> H
    H -- yes --> E
    H -- no --> I["Turn best slot into a letter and print it"]
```

The word `"test"` in memory and its counting box:

```text
index:   0    1    2    3
value:  't'  'e'  's'  't'

letter:  e  s  t
count:   1  1  2     <- 't' has the highest count
```

**6. Build it step by step**

Step A — read the word and tally letters.

```c
#include <stdio.h>
#include <string.h>

#define MAX 100

int main(void) {
    char word[MAX];
    int count[26] = {0};

    printf("Enter a word (lowercase a-z): ");
    if (scanf("%99s", word) != 1) { printf("No input.\n"); return 0; }

    int len = (int) strlen(word);
    for (int i = 0; i < len; i++) {
        count[word[i] - 'a']++;
    }
    return 0;
}
```

For `test`: `e=1, s=1, t=2`.

Step B — scan the 26 slots to find the biggest count.

```c
    int best = 0;   // assume slot 0 ('a') is the winner to start
    for (int i = 1; i < 26; i++) {
        if (count[i] > count[best]) {  // strictly bigger -> new winner
            best = i;                  // ties keep the earlier letter
        }
    }
```

For `test`, `best` ends at slot 19 (which is `'t'`).

Step C — turn the winning slot back into a letter.

```c
    char winner = (char) ('a' + best);   // slot 19 -> 'a'+19 = 't'
    printf("Maximum occurring character: %c (appears %d times)\n",
           winner, count[best]);
```

**7. Full program**

> 📂 Also saved as [`src/day23/q92_max_occurring_char.c`](../src/day23/q92_max_occurring_char.c)

```c
#include <stdio.h>
#include <string.h>   // strlen

#define MAX 100

int main(void) {
    char word[MAX];
    int count[26] = {0};   // votes for each letter a..z

    printf("Enter a word (lowercase a-z): ");
    if (scanf("%99s", word) != 1) {
        printf("No input.\n");
        return 0;
    }

    int len = (int) strlen(word);

    // Tally each letter into its slot.
    for (int i = 0; i < len; i++) {
        count[word[i] - 'a']++;
    }

    // Find the slot with the highest count.
    // Start at slot 0; a strict ">" keeps the earliest letter on ties.
    int best = 0;
    for (int i = 1; i < 26; i++) {
        if (count[i] > count[best]) {
            best = i;
        }
    }

    if (count[best] == 0) {
        printf("No letters counted.\n");   // word had no a-z letters
    } else {
        char winner = (char) ('a' + best);   // slot number back to letter
        printf("Maximum occurring character: %c (appears %d times)\n",
               winner, count[best]);
    }

    return 0;
}
```

**8. Dry run** (input `"test"`)

| Step | i | count[i] | count[best] | best | note |
|------|---|----------|-------------|------|------|
| tally | — | e=1 s=1 t=2 | — | — | box filled |
| start | — | — | count[0]=0 | 0 | best = 'a' slot |
| scan | 4 (e) | 1 | 0 | 4 | 1 > 0, new best 'e' |
| scan | 18 (s) | 1 | 1 | 4 | 1 not > 1, keep 'e' |
| scan | 19 (t) | 2 | 1 | 19 | 2 > 1, new best 't' |
| scan | rest | 0 | 2 | 19 | none bigger |
| print | — | — | 2 | 19 | `t (appears 2 times)` |

**9. Sample input / output**

```text
Enter a word (lowercase a-z): test
Maximum occurring character: t (appears 2 times)
```

**10. Watch out!** ⚠️
- Use a **strict** `>` (not `>=`) so that on a tie you keep the earlier alphabet letter, which is the common interview rule.
- Start `best` at slot 0 and scan from slot 1 — don't scan from 0 against itself unnecessarily.
- Remember to convert the slot number **back** to a letter with `'a' + best` before printing with `%c`.
- Lowercase a–z only; mixing cases or punctuation breaks the slot math.

**11. Speed (complexity)**
We tally `n` letters once, then scan a fixed 26 slots. So **O(n) time** and **O(1) extra space** — quick and tiny.

**12. Interview tip** 🎯
Clarify the tie-breaking rule out loud ("on a tie I return the lexicographically smallest letter") — it shows care about edge cases.

---

## ✅ Recap
- A **frequency array** of 26 slots is your best friend for letter-counting puzzles — count once, then decide.
- **First non-repeating** = first letter with count `== 1`; **first repeating** = first letter with count `> 1`. Same array, opposite check.
- **Anagram** = two words whose frequency boxes match exactly (check lengths first for a fast no).
- **Maximum occurring** = scan the 26 slots for the biggest count, using strict `>` to break ties toward the earlier letter.
- The magic trick everywhere: `letter - 'a'` turns a letter into a slot number, and `'a' + slot` turns it back.

Next: [Day 24](../docs/day24.md) 🚀
