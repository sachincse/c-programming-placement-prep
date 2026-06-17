# Day 21 — Strings (part 1): text is an array of characters

Hello again, friend! 🎉 Today we open a brand-new toy box: **strings**. A *string* is just a fancy word for "a piece of text" — like a name, a word, or a whole sentence. The big secret you'll learn today is that the computer stores text as a **row of single letters**, one letter per box, with a tiny hidden marker at the end so it knows where the text stops. Once you understand that, four of the most-loved interview questions (length, reverse, count vowels, change case) become easy. Let's go! 🚀

## 🎯 What you'll learn today

- **What a string really is** — a row of `char` boxes ending in a hidden `'\0'` marker.
- **Finding length by hand** — walking the boxes and counting until the end marker.
- **Reversing text** — swapping the front and back characters, moving inward.
- **Counting vowels and consonants** — checking each letter and bucketing it.
- **Changing lowercase to UPPERCASE** — using the secret number trick of ASCII.
- Along the way: `char`, `char` arrays, the null terminator `'\0'`, `while`-loop, `for`-loop, array index, swap, ASCII codes, and the helpers `tolower` / `isalpha`.

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q81 | Find string length without strlen() | Microsoft, Adobe, Paytm | [`src/day21/q81_string_length.c`](../src/day21/q81_string_length.c) |
| Q82 | Reverse a string | Microsoft, Adobe, Paytm | [`src/day21/q82_reverse_string.c`](../src/day21/q82_reverse_string.c) |
| Q83 | Count vowels and consonants | TCS, Infosys, Wipro | [`src/day21/q83_count_vowels_consonants.c`](../src/day21/q83_count_vowels_consonants.c) |
| Q84 | Convert lowercase to uppercase | TCS, Infosys, Wipro | [`src/day21/q84_lowercase_to_uppercase.c`](../src/day21/q84_lowercase_to_uppercase.c) |

> First, a tiny picture to keep in your head all day. The word `"CAT"` is stored like this:

```text
 index:   0    1    2    3
        +----+----+----+----+
  text: | C  | A  | T  | \0 |
        +----+----+----+----+
                          ^
                          hidden "end of string" marker
```

That `\0` (called the **null terminator** — a special invisible character whose number is zero) is how every string function knows where to stop. Remember it and today is a breeze. 🙂

---

### Q81 — Find string length without strlen()

> Companies: Microsoft, Adobe, Paytm

1. **What is it asking?**
We are given a piece of text and must count how many real characters it has — but we are **not allowed** to use the ready-made `strlen()` helper. We have to count by hand.
Example: input `"hello"` → output `5`. Input `"hi there"` → output `8` (the space counts too).

2. **Real-life analogy** 💡
Imagine a train where each coach holds one letter and the very last coach is painted bright red ("the end"). To count passengers' coaches you walk from the front, ticking each coach, and stop the moment you reach the red one. The red coach is the `'\0'` marker.

3. **New ideas you'll meet here**
- **char** — a box that holds exactly one character, like the letter `'h'`.
- **string** — a row of `char` boxes that together form text.
- **null terminator `'\0'`** — the hidden "end of text" marker sitting after the last real character; its numeric value is 0.
- **array index** — the box number; the first box is `0`, the next `1`, and so on.
- **while-loop** — a way to repeat an action again and again *as long as* a condition stays true.
- **counter variable** — a number we keep adding 1 to so we can tally things (here `length`).

4. **The plan (in human words)**
   1. Read the text into a row of boxes called `text`.
   2. Start a counter `length = 0` and look at box `0`.
   3. Is this box the end marker `'\0'`? If **yes**, stop.
   4. If **no**, add 1 to `length` and move to the next box.
   5. When we stop, `length` holds the answer.

5. **Diagram**

```mermaid
flowchart TD
    A["length = 0"] --> B{"text at length is end marker ?"}
    B -- yes --> E["Print length"]
    B -- no --> C["length = length + 1"]
    C --> B
```

```text
 Counting "hello":

 index:   0    1    2    3    4    5
        +----+----+----+----+----+----+
  text: | h  | e  | l  | l  | o  | \0 |
        +----+----+----+----+----+----+
          ^1   ^2   ^3   ^4   ^5   STOP
 length grows 0 -> 1 -> 2 -> 3 -> 4 -> 5, then box 5 is \0 so we stop.
```

6. **Build it step by step**

Step A — read the text into boxes. `%99[^\n]` means "read up to 99 characters, including spaces, until you hit the Enter key".

```c
#include <stdio.h>
#define MAX 100

int main(void)
{
    char text[MAX];                 /* a row of 100 character boxes */
    printf("Enter a string: ");
    if (scanf("%99[^\n]", text) != 1) {
        text[0] = '\0';             /* nothing typed? make it empty */
    }
    return 0;
}
```

If the user types `hello`, the boxes now hold `h e l l o \0`.

```text
text = [h][e][l][l][o][\0]...
```

Step B — walk and count with a `while`-loop.

```c
    int length = 0;                 /* counter starts at zero */
    while (text[length] != '\0') {  /* stop when we reach the end marker */
        length = length + 1;        /* one more real character */
    }
    printf("Length = %d\n", length);
```

For `"hello"` the loop ticks 5 times, then box 5 is `'\0'` so it stops.

```text
Length = 5
```

7. **Full program**

> 📂 Also saved as [`src/day21/q81_string_length.c`](../src/day21/q81_string_length.c)

```c
/* Q81 — Find the length of a string WITHOUT using strlen().
 * A C string is a row of characters ending with the hidden marker '\0'.
 * We walk box by box and count until we hit that marker.
 */
#include <stdio.h>

#define MAX 100  /* the most characters we will store */

int main(void)
{
    char text[MAX];  /* a row of boxes that holds our characters */

    printf("Enter a string: ");
    /* %99[^\n] reads up to 99 characters INCLUDING spaces, stopping at newline.
     * We leave room for the hidden '\0' marker, so 99 not 100. */
    if (scanf("%99[^\n]", text) != 1) {
        text[0] = '\0';  /* if nothing was read, make it an empty string */
    }

    int length = 0;  /* our counter starts at zero */

    /* Keep walking while the current box is NOT the end marker '\0'. */
    while (text[length] != '\0') {
        length = length + 1;  /* one more real character seen */
    }

    printf("Length = %d\n", length);
    return 0;
}
```

8. **Dry run** (input `"hi"`)

| Step | length | text[length] | end marker? | action |
|------|--------|--------------|-------------|--------|
| 1 | 0 | `'h'` | no | length becomes 1 |
| 2 | 1 | `'i'` | no | length becomes 2 |
| 3 | 2 | `'\0'` | yes | stop loop |
| 4 | 2 | — | — | print `Length = 2` |

9. **Sample input / output**

```text
Enter a string: hello world
Length = 11
```

10. **Watch out!** ⚠️
- Don't forget the space and punctuation **do count** — only the hidden `'\0'` is not counted.
- The end marker is `'\0'` (a single character, backslash-zero), **not** the digit `'0'` or the number `0` written as text.
- Use `%99[^\n]` (not plain `%s`) if you want to read sentences with spaces; `%s` stops at the first space.

11. **Speed (complexity)**
We touch each character exactly once until the end, so the time grows in step with the text length — that's **O(n)** time, fast. We use just one counter, so **O(1)** extra space.

12. **Interview tip** 🎯
Say it out loud: "A C string is null-terminated, so length is just walking to `'\0'` — O(n)." Interviewers love hearing the words "null-terminated".

---

### Q82 — Reverse a string

> Companies: Microsoft, Adobe, Paytm

1. **What is it asking?**
Flip the text back-to-front so the last character becomes first.
Example: input `"abc"` → output `"cba"`. Input `"hello"` → output `"olleh"`.

2. **Real-life analogy** 💡
Picture a line of kids holding cards. The first kid and the last kid trade cards, then the second and second-last trade, and so on. They keep swapping toward the middle until they meet — now the whole line reads backward.

3. **New ideas you'll meet here**
- **swap** — exchanging the contents of two boxes (we borrow a `temp` box so nothing gets lost).
- **temporary variable (`temp`)** — a spare box used to hold one value during a swap.
- **two pointers** — two markers, one starting at the front (`left`) and one at the back (`right`), moving toward each other.
- **string length** — found the same way as Q81, by walking to `'\0'`.
- **while-loop** — repeats the swapping until the two markers meet.

4. **The plan (in human words)**
   1. Read the text and find its `length` (walk to `'\0'`).
   2. Put one marker `left` at box 0 and another `right` at the last box (`length - 1`).
   3. While `left` is to the *left* of `right`: swap the two characters.
   4. Move `left` one step right and `right` one step left.
   5. Stop when they meet or cross. Print the now-reversed text.

5. **Diagram**

```mermaid
flowchart TD
    A["left = 0, right = length minus 1"] --> B{"left &lt; right ?"}
    B -- no --> F["Print reversed text"]
    B -- yes --> C["swap text at left and text at right"]
    C --> D["left = left + 1, right = right - 1"]
    D --> B
```

```text
 Reversing "abcd":

 index:   0    1    2    3
        +----+----+----+----+
  text: | a  | b  | c  | d  |
        +----+----+----+----+
          ^left          ^right    swap a<->d  =>  d b c a
              ^left  ^right         swap b<->c  =>  d c b a
                  meet -> stop
```

6. **Build it step by step**

Step A — read text and measure length.

```c
#include <stdio.h>
#define MAX 100

int main(void)
{
    char text[MAX];
    printf("Enter a string: ");
    if (scanf("%99[^\n]", text) != 1) {
        text[0] = '\0';
    }
    int length = 0;
    while (text[length] != '\0') {
        length = length + 1;
    }
    return 0;
}
```

For `"abc"`, `length` ends up as 3.

```text
length = 3
```

Step B — set up the two markers and swap inward.

```c
    int left = 0;
    int right = length - 1;
    while (left < right) {
        char temp = text[left];   /* save the left character */
        text[left] = text[right]; /* copy right into left */
        text[right] = temp;       /* put saved left into right */
        left = left + 1;
        right = right - 1;
    }
    printf("Reversed = %s\n", text);
```

For `"abc"`: swap box 0 and box 2 → `"cba"`, then `left=1`, `right=1`, they meet, stop.

```text
Reversed = cba
```

7. **Full program**

> 📂 Also saved as [`src/day21/q82_reverse_string.c`](../src/day21/q82_reverse_string.c)

```c
/* Q82 — Reverse a string.
 * Swap the first character with the last, the second with the second-last,
 * and keep walking inward until the two markers meet.
 */
#include <stdio.h>

#define MAX 100

int main(void)
{
    char text[MAX];

    printf("Enter a string: ");
    if (scanf("%99[^\n]", text) != 1) {
        text[0] = '\0';
    }

    /* First, find the length by walking to the '\0' marker. */
    int length = 0;
    while (text[length] != '\0') {
        length = length + 1;
    }

    /* Two markers: left starts at the front, right at the back. */
    int left = 0;
    int right = length - 1;

    while (left < right) {
        /* swap the two characters using a temporary helper box */
        char temp = text[left];
        text[left] = text[right];
        text[right] = temp;

        left = left + 1;   /* move inward from the left */
        right = right - 1; /* move inward from the right */
    }

    printf("Reversed = %s\n", text);
    return 0;
}
```

8. **Dry run** (input `"abcd"`, length 4)

| Step | left | right | text before | swap | text after |
|------|------|-------|-------------|------|------------|
| 1 | 0 | 3 | `abcd` | a ↔ d | `dbca` |
| 2 | 1 | 2 | `dbca` | b ↔ c | `dcba` |
| 3 | 2 | 1 | `dcba` | left ≥ right, stop | `dcba` |
| 4 | — | — | — | print | `Reversed = dcba` |

9. **Sample input / output**

```text
Enter a string: hello
Reversed = olleh
```

10. **Watch out!** ⚠️
- The loop condition must be `left < right`, **not** `left <= right`; otherwise the middle character of an odd-length word gets swapped with itself (harmless) but going further re-swaps everything back.
- Use a `temp` box for the swap — if you just do `text[left] = text[right]` first, you lose the left character forever.
- `right` starts at `length - 1`, not `length` (the last real character, not the `'\0'`).

11. **Speed (complexity)**
Each swap handles two characters, and we do about half the boxes — that's still **O(n)** time. We reverse the text right inside its own boxes (in-place) with only one `temp`, so **O(1)** extra space.

12. **Interview tip** 🎯
Mention "in-place reversal with two pointers, O(n) time and O(1) space" — that single sentence shows you know both the trick and its cost.

---

### Q83 — Count vowels and consonants

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
Look at a piece of text and count how many letters are **vowels** (a, e, i, o, u) and how many are **consonants** (every other English letter). Ignore spaces, digits and punctuation.
Example: input `"Hello"` → vowels `2` (e, o), consonants `3` (H, l, l).

2. **Real-life analogy** 💡
Imagine sorting a basket of fruit into two bowls: one bowl for apples (vowels) and one for everything-else-fruit (consonants), while tossing aside stones and leaves (spaces, numbers, symbols) that are not fruit at all.

3. **New ideas you'll meet here**
- **for-loop walking a string** — repeating once for each character until `'\0'`.
- **two counters** — `vowels` and `consonants`, each starting at 0.
- **`isalpha`** — a ready helper (from `<ctype.h>`) that answers "is this character an English letter?".
- **`tolower`** — a helper that turns an uppercase letter into lowercase so we only compare small letters.
- **logical OR (`||`)** — "this OR that OR the other"; true if any part is true.
- **cast `(unsigned char)`** — a small safety wrapper so the helpers behave on every system.

4. **The plan (in human words)**
   1. Read the text; set `vowels = 0` and `consonants = 0`.
   2. Walk each character until `'\0'`.
   3. If the character is **not** a letter, skip it.
   4. If it is a letter, make a lowercase copy `c`.
   5. If `c` is a, e, i, o, or u → add 1 to `vowels`; otherwise add 1 to `consonants`.
   6. Print both counts.

5. **Diagram**

```mermaid
flowchart TD
    A["vowels = 0, consonants = 0, i = 0"] --> B{"text at i is end marker ?"}
    B -- yes --> G["Print vowels and consonants"]
    B -- no --> C{"is it a letter ?"}
    C -- no --> F["i = i + 1"]
    C -- yes --> D{"is it a e i o or u ?"}
    D -- yes --> E1["vowels = vowels + 1"]
    D -- no --> E2["consonants = consonants + 1"]
    E1 --> F
    E2 --> F
    F --> B
```

```text
 Checking "Hi 9!":

 index:   0    1    2    3    4    5
        +----+----+----+----+----+----+
  text: | H  | i  | sp | 9  | !  | \0 |
        +----+----+----+----+----+----+
          cons vow  skip skip skip stop
 vowels = 1 (i), consonants = 1 (H)
```

6. **Build it step by step**

Step A — read text and prepare the two counters.

```c
#include <stdio.h>
#include <ctype.h>      /* for isalpha() and tolower() */
#define MAX 100

int main(void)
{
    char text[MAX];
    printf("Enter a string: ");
    if (scanf("%99[^\n]", text) != 1) {
        text[0] = '\0';
    }
    int vowels = 0;
    int consonants = 0;
    return 0;
}
```

```text
vowels = 0, consonants = 0
```

Step B — walk each character and sort it.

```c
    for (int i = 0; text[i] != '\0'; i++) {
        if (isalpha((unsigned char)text[i])) {            /* a letter? */
            char c = (char)tolower((unsigned char)text[i]); /* make it small */
            if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
                vowels = vowels + 1;
            } else {
                consonants = consonants + 1;
            }
        }
    }
    printf("Vowels = %d\n", vowels);
    printf("Consonants = %d\n", consonants);
```

For `"Hello"`: H→cons, e→vowel, l→cons, l→cons, o→vowel.

```text
Vowels = 2
Consonants = 3
```

7. **Full program**

> 📂 Also saved as [`src/day21/q83_count_vowels_consonants.c`](../src/day21/q83_count_vowels_consonants.c)

```c
/* Q83 — Count vowels and consonants in a string.
 * Vowels are a, e, i, o, u (any case). Any other English letter is a
 * consonant. Spaces, digits and punctuation are ignored.
 */
#include <stdio.h>
#include <ctype.h>  /* gives us tolower() and isalpha() */

#define MAX 100

int main(void)
{
    char text[MAX];

    printf("Enter a string: ");
    if (scanf("%99[^\n]", text) != 1) {
        text[0] = '\0';
    }

    int vowels = 0;
    int consonants = 0;

    /* Walk every box until the end marker '\0'. */
    for (int i = 0; text[i] != '\0'; i++) {
        /* isalpha() is true only for letters A-Z or a-z. */
        if (isalpha((unsigned char)text[i])) {
            /* tolower() turns 'A' into 'a' so we only check small letters. */
            char c = (char)tolower((unsigned char)text[i]);
            if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
                vowels = vowels + 1;
            } else {
                consonants = consonants + 1;
            }
        }
        /* if it is not a letter (space, digit, comma...) we just skip it */
    }

    printf("Vowels = %d\n", vowels);
    printf("Consonants = %d\n", consonants);
    return 0;
}
```

8. **Dry run** (input `"Cat 1"`)

| Step | i | char | letter? | lower c | vowels | consonants |
|------|---|------|---------|---------|--------|------------|
| start | — | — | — | — | 0 | 0 |
| 1 | 0 | `C` | yes | `c` | 0 | 1 |
| 2 | 1 | `a` | yes | `a` | 1 | 1 |
| 3 | 2 | `t` | yes | `t` | 1 | 2 |
| 4 | 3 | space | no | — | 1 | 2 |
| 5 | 4 | `1` | no | — | 1 | 2 |
| end | 5 | `\0` | stop | — | 1 | 2 |

9. **Sample input / output**

```text
Enter a string: Hello World
Vowels = 3
Consonants = 7
```

10. **Watch out!** ⚠️
- Remember to check **both** cases. Using `tolower` first means you only list the five lowercase vowels — much shorter and less error-prone.
- Don't count spaces, digits, or punctuation as consonants — guard with `isalpha` first.
- Wrap the character in `(unsigned char)` before `isalpha`/`tolower`; passing a raw negative `char` is undefined behavior on some systems.

11. **Speed (complexity)**
One pass over the text, one cheap check per character → **O(n)** time. Just two counters → **O(1)** extra space.

12. **Interview tip** 🎯
"I normalize case with `tolower` so I only compare five lowercase vowels, and `isalpha` filters out non-letters." Clean and bug-proof.

---

### Q84 — Convert lowercase to uppercase

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
Take a piece of text and turn every small (lowercase) letter into a big (uppercase) letter. Leave capitals, spaces, digits and symbols exactly as they are.
Example: input `"Hello, world!"` → output `"HELLO, WORLD!"`.

2. **Real-life analogy** 💡
Think of a row of stamps. Each lowercase stamp has a matching uppercase stamp sitting a fixed number of shelves above it. To shout a word, you swap each small stamp for the big one on the shelf exactly 32 places up.

3. **New ideas you'll meet here**
- **ASCII** — a chart that gives every character a number; `'a'` is 97, `'A'` is 65, `'b'` is 98, and so on.
- **the magic gap 32** — every lowercase letter's number is exactly 32 more than its uppercase twin (`'a' - 'A'` equals 32).
- **character range check** — testing `text[i] >= 'a' && text[i] <= 'z'` to ask "is this a small letter?".
- **subtraction on a char** — doing `text[i] - 32` shifts a character to a different one.
- **cast `(char)`** — telling the compiler "store this number back as a character".

4. **The plan (in human words)**
   1. Read the text.
   2. Walk each character until `'\0'`.
   3. If the character is between `'a'` and `'z'` (a small letter), subtract 32 to get its capital twin and store it back.
   4. Otherwise leave it untouched.
   5. Print the changed text.

5. **Diagram**

```mermaid
flowchart TD
    A["i = 0"] --> B{"text at i is end marker ?"}
    B -- yes --> F["Print uppercase text"]
    B -- no --> C{"is text at i between a and z ?"}
    C -- yes --> D["text at i = text at i minus 32"]
    C -- no --> E["i = i + 1"]
    D --> E
    E --> B
```

```text
 ASCII shelf trick (gap is 32):

   'a' = 97   ->  'A' = 65   (97 - 32 = 65)
   'b' = 98   ->  'B' = 66
   'z' = 122  ->  'Z' = 90

 Converting "cat":
   c(99) -> C(67),  a(97) -> A(65),  t(116) -> T(84)   =>  "CAT"
```

6. **Build it step by step**

Step A — read the text into boxes.

```c
#include <stdio.h>
#define MAX 100

int main(void)
{
    char text[MAX];
    printf("Enter a string: ");
    if (scanf("%99[^\n]", text) != 1) {
        text[0] = '\0';
    }
    return 0;
}
```

If the user types `cat`, the boxes hold `c a t \0`.

```text
text = [c][a][t][\0]
```

Step B — walk and shift each small letter up by 32.

```c
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] >= 'a' && text[i] <= 'z') {   /* a small letter? */
            text[i] = (char)(text[i] - 32);       /* shift to its capital */
        }
    }
    printf("Uppercase = %s\n", text);
```

For `"cat"`: c→C, a→A, t→T.

```text
Uppercase = CAT
```

7. **Full program**

> 📂 Also saved as [`src/day21/q84_lowercase_to_uppercase.c`](../src/day21/q84_lowercase_to_uppercase.c)

```c
/* Q84 — Convert every lowercase letter in a string to UPPERCASE.
 * Trick: in the ASCII chart, lowercase letters sit exactly 32 numbers
 * after their uppercase twins ('a' is 97, 'A' is 65, and 97 - 65 = 32).
 * So subtracting 32 from a lowercase letter gives its uppercase version.
 */
#include <stdio.h>

#define MAX 100

int main(void)
{
    char text[MAX];

    printf("Enter a string: ");
    if (scanf("%99[^\n]", text) != 1) {
        text[0] = '\0';
    }

    /* Walk every box until the end marker '\0'. */
    for (int i = 0; text[i] != '\0'; i++) {
        /* Only change real lowercase letters; leave everything else alone. */
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - 32);  /* shift down to uppercase */
        }
    }

    printf("Uppercase = %s\n", text);
    return 0;
}
```

8. **Dry run** (input `"aB1"`)

| Step | i | char | between a and z? | action | text now |
|------|---|------|------------------|--------|----------|
| 1 | 0 | `a` (97) | yes | 97 − 32 = 65 → `A` | `AB1` |
| 2 | 1 | `B` (66) | no | leave it | `AB1` |
| 3 | 2 | `1` (49) | no | leave it | `AB1` |
| 4 | 3 | `\0` | stop | print | `Uppercase = AB1` |

9. **Sample input / output**

```text
Enter a string: Hello, world!
Uppercase = HELLO, WORLD!
```

10. **Watch out!** ⚠️
- Only shift characters that are **already lowercase**; subtracting 32 from a digit or symbol would scramble it.
- The gap is `'a' - 'A'` = 32. Writing `text[i] - 'a' + 'A'` is an equally safe way and reads more clearly to some interviewers.
- A simpler real-world option is `toupper()` from `<ctype.h>` — but interviewers often want to see you know the ASCII math, which is why we do it by hand here.

11. **Speed (complexity)**
One pass over the text, one tiny check-and-shift per character → **O(n)** time. We change the text in its own boxes with no extra storage → **O(1)** space.

12. **Interview tip** 🎯
Drop the line: "Lowercase and uppercase differ by 32 in ASCII, so `c - 32` (or `c - 'a' + 'A'`) capitalizes in O(1) per char." That one fact impresses fast.

---

## ✅ Recap

- A **string** in C is a row of `char` boxes ending in the hidden **null terminator** `'\0'` — that marker is how we know where text stops.
- **Length (Q81):** walk to `'\0'` with a `while`-loop, counting as you go — O(n).
- **Reverse (Q82):** two pointers (`left`, `right`) swap inward until they meet — in-place, O(n) time, O(1) space.
- **Count vowels/consonants (Q83):** filter letters with `isalpha`, normalize with `tolower`, then bucket into two counters.
- **Lowercase → uppercase (Q84):** ASCII letters differ by 32, so `c - 32` capitalizes; only touch characters in `'a'..'z'`.
- Big idea for all four: **loop over the characters until `'\0'`** and do one small job per character.

Next: [Day 22](../docs/day22.md) — we keep going with strings (part 2). See you there! 👋
