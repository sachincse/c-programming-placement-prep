# Day 22 — Strings (part 2): palindromes, words, frequencies

Welcome back! 👋 Yesterday we learned what a string is (a row of letters ending with a tiny stop sign called `'\0'`). Today we play with strings in fun ways: we check if a word is the same backwards, we count words in a sentence, we count how often each letter appears, and we squeeze out the spaces. These four little tricks show up again and again in TCS, Infosys, Wipro, Microsoft, Adobe and Paytm interviews — so they are super worth knowing.

## 🎯 What you'll learn today

- **String** — a line of characters (letters/numbers/symbols) stored one after another, ending with `'\0'`.
- **`'\0'` (null terminator)** — an invisible "STOP" mark that tells C where the string ends.
- **`strlen`** — a ready-made tool that tells you how many characters are in a string.
- **Two-pointer trick** — using two fingers, one at the start and one at the end, walking toward the middle.
- **Index** — the position number of a character (the first one is position 0).
- **State flag** — a yes/no variable (1 or 0) that remembers something while we loop.
- **Counting array** — a row of little tally counters, one per character.
- **ASCII code** — the secret number each character has (e.g. `'A'` is 65).
- **`fgets`** — a tool that reads a whole line, spaces and all.
- **Building a new string** — copying only the characters we want into a fresh box.

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q85 | Check palindrome string | Microsoft, Adobe, Paytm | [`src/day22/q85_palindrome_string.c`](../src/day22/q85_palindrome_string.c) |
| Q86 | Count words in a sentence | TCS, Infosys, Wipro | [`src/day22/q86_count_words.c`](../src/day22/q86_count_words.c) |
| Q87 | Character frequency | Microsoft, Adobe, Paytm | [`src/day22/q87_character_frequency.c`](../src/day22/q87_character_frequency.c) |
| Q88 | Remove spaces from string | Microsoft, Adobe, Paytm | [`src/day22/q88_remove_spaces.c`](../src/day22/q88_remove_spaces.c) |

---

### Q85 — Check palindrome string

> Companies: Microsoft, Adobe, Paytm

1. **What is it asking?**
A **palindrome** is a word that reads the same forwards and backwards. We are asked: given a word, say YES if it is a palindrome and NO if it is not.
Example: input `madam` → output `is a palindrome`. Input `hello` → output `is NOT a palindrome`.

2. **Real-life analogy** 💡
Imagine two friends standing at opposite ends of a hallway, each reading the name on the wall toward the middle. If they always say the same letter at the same time and meet happily in the middle, the word is a palindrome.

3. **New ideas you'll meet here**
- **String** — a row of characters ending with the invisible stop mark `'\0'`. Think of it as a word written in a row of boxes.
- **`strlen`** — a helper that counts how many characters are in the string (so we know where the last letter is).
- **Index** — the box number of a character; counting starts at 0, so the first letter lives at index 0.
- **Two-pointer trick** — two markers, `left` and `right`, that walk toward each other.
- **`while` loop** — "keep doing this as long as a condition is true."
- **State flag** — a variable like `is_palindrome` that holds 1 (yes) or 0 (no) to remember the answer.

4. **The plan (in human words)**
1. Read the word from the user.
2. Find its length so we know the last box number.
3. Put one finger `left` at box 0 and another finger `right` at the last box.
4. While `left` is still before `right`: compare the two letters.
5. If they are different, it is NOT a palindrome — stop early.
6. If they match, move `left` one step right and `right` one step left.
7. If the fingers meet without any mismatch, it IS a palindrome.

5. **Diagram**

```mermaid
flowchart TD
    A["Start: read word"] --> B["left = 0, right = length minus 1"]
    B --> C{"left &lt; right ?"}
    C -- no --> G["It is a palindrome"]
    C -- yes --> D{"letter at left equals letter at right ?"}
    D -- no --> E["Not a palindrome"]
    D -- yes --> F["left = left plus 1, right = right minus 1"]
    F --> C
    E --> H["Print answer"]
    G --> H
```

Here is the word `madam` in its boxes. The arrows show the two fingers moving inward:

```text
index:    0     1     2     3     4
        +-----+-----+-----+-----+-----+
chars   |  m  |  a  |  d  |  a  |  m  | '\0'
        +-----+-----+-----+-----+-----+
          ^                       ^
        left                    right     (step 1: 'm' == 'm')
                ^           ^
              left        right           (step 2: 'a' == 'a')
                      ^                    (left meets right -> done, palindrome)
```

6. **Build it step by step**

Step A — read the word and find its length:

```c
#include <stdio.h>
#include <string.h>

int main(void)
{
    char text[100];
    scanf("%99s", text);          /* read one word */
    int n = (int) strlen(text);   /* count its letters */
    printf("length = %d\n", n);
    return 0;
}
```

For the word `madam` this prints:

```text
length = 5
```

Step B — set up the two fingers and compare them in a loop:

```c
int left = 0;
int right = n - 1;
int is_palindrome = 1;        /* assume YES to begin with */

while (left < right) {
    if (text[left] != text[right]) {
        is_palindrome = 0;    /* mismatch found */
        break;
    }
    left = left + 1;
    right = right - 1;
}
```

After this loop runs on `madam`, the state is:

```text
left = 2, right = 2, is_palindrome = 1   (fingers met, no mismatch)
```

Step C — print the friendly answer:

```c
if (is_palindrome == 1)
    printf("\"%s\" is a palindrome.\n", text);
else
    printf("\"%s\" is NOT a palindrome.\n", text);
```

7. **Full program**

> 📂 Also saved as [`src/day22/q85_palindrome_string.c`](../src/day22/q85_palindrome_string.c)

```c
/* Day 22 - Q85: Check if a string is a palindrome.
 * A palindrome reads the same forwards and backwards (e.g. "madam").
 * Companies: Microsoft, Adobe, Paytm
 */
#include <stdio.h>
#include <string.h>   /* for strlen */

#define MAX 100       /* biggest string we will store */

int main(void)
{
    char text[MAX];   /* a box to hold the typed word */

    printf("Enter a string: ");
    /* %99s reads one word (no spaces) and leaves room for the '\0' end marker */
    if (scanf("%99s", text) != 1) {
        printf("No input given.\n");
        return 0;
    }

    int n = (int) strlen(text);   /* how many letters the word has */

    int left = 0;          /* finger pointing at the first letter */
    int right = n - 1;     /* finger pointing at the last letter  */
    int is_palindrome = 1; /* 1 means "yes" until we find a mismatch */

    /* Walk the two fingers toward the middle, comparing letters */
    while (left < right) {
        if (text[left] != text[right]) {
            is_palindrome = 0;  /* found a mismatch, so it is NOT a palindrome */
            break;              /* no need to keep checking */
        }
        left = left + 1;
        right = right - 1;
    }

    if (is_palindrome == 1)
        printf("\"%s\" is a palindrome.\n", text);
    else
        printf("\"%s\" is NOT a palindrome.\n", text);

    return 0;
}
```

8. **Dry run** (word = `madam`, length n = 5)

| Step | left | right | text[left] | text[right] | match? | is_palindrome |
|------|------|-------|------------|-------------|--------|---------------|
| start | 0 | 4 | m | m | yes | 1 |
| after move | 1 | 3 | a | a | yes | 1 |
| after move | 2 | 2 | — | — | loop stops (left not &lt; right) | 1 |
| done | — | — | — | — | — | print "is a palindrome" |

9. **Sample input / output**

```text
Enter a string: madam
"madam" is a palindrome.
```

```text
Enter a string: hello
"hello" is NOT a palindrome.
```

10. **Watch out!** ⚠️
- Remember boxes start at **0**, so the last letter is at index `n - 1`, not `n`.
- `scanf("%99s", ...)` reads only **one word** — typing `nurses run` would only grab `nurses`. Use `fgets` if you need spaces.
- Use `!=` (not equal) to compare letters; do not accidentally write `=` (which assigns instead of comparing).
- A single letter or an empty string counts as a palindrome — the loop simply never runs, leaving the answer YES.

11. **Speed (complexity)**
We touch each letter at most once as the two fingers walk inward, so it is fast — **O(n)** time (n = length). We use no extra boxes that grow with the word, so it is **O(1)** extra space.

12. **Interview tip** 🎯
Say "I use the two-pointer technique from both ends" — interviewers love that phrase because it shows you avoid reversing the whole string just to compare.

---

### Q86 — Count words in a sentence

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
Given a sentence, count how many **words** it has. A word is a chunk of letters separated by spaces.
Example: input `I love C language` → output `4`.

2. **Real-life analogy** 💡
Imagine walking along a road where words are houses and spaces are empty gaps. Every time you step out of a gap and onto a fresh house, you click a counter. The number of clicks is the number of houses (words).

3. **New ideas you'll meet here**
- **`fgets`** — reads the whole line including spaces, unlike `scanf("%s")` which stops at the first space.
- **`for` loop** — repeats an action a known way: start, check, step.
- **State flag (`inside_word`)** — remembers whether we are currently standing on letters (1) or in a gap (0).
- **Whitespace** — invisible "gap" characters: space `' '`, tab `'\t'`, and newline `'\n'`.
- **Character comparison** — checking if a character equals a space or tab.

4. **The plan (in human words)**
1. Read the full sentence with `fgets` (so spaces survive).
2. Start a counter `words = 0` and a flag `inside_word = 0`.
3. Look at each character one by one.
4. If the character is a gap (space/tab/newline), set `inside_word = 0`.
5. If it is a real letter AND we were NOT already inside a word, that means a new word just started — add 1 to `words` and set `inside_word = 1`.
6. After the loop, `words` holds the answer.

5. **Diagram**

```mermaid
flowchart TD
    A["Read sentence, words = 0, inside_word = 0"] --> B{"more characters ?"}
    B -- no --> F["Print words"]
    B -- yes --> C{"is it a space or tab or newline ?"}
    C -- yes --> D["inside_word = 0"]
    C -- no --> E{"inside_word equals 0 ?"}
    E -- yes --> G["words = words plus 1, inside_word = 1"]
    E -- no --> H["do nothing"]
    D --> B
    G --> B
    H --> B
```

Here is the sentence `I love C` walked character by character (`_` shows a space):

```text
index:   0   1   2   3   4   5   6   7
        +---+---+---+---+---+---+---+---+
chars   | I | _ | l | o | v | e | _ | C |
        +---+---+---+---+---+---+---+---+
          ^new word(1)   ^new word(2)        ^new word(3)
```

6. **Build it step by step**

Step A — read the whole line:

```c
#include <stdio.h>

int main(void)
{
    char line[1000];
    fgets(line, 1000, stdin);   /* keeps spaces, unlike scanf %s */
    printf("You typed: %s", line);
    return 0;
}
```

For input `I love C` this prints:

```text
You typed: I love C
```

Step B — count using the flag:

```c
int words = 0;
int inside_word = 0;

for (int i = 0; line[i] != '\0'; i++) {
    char c = line[i];
    if (c == ' ' || c == '\t' || c == '\n') {
        inside_word = 0;            /* we are in a gap */
    } else if (inside_word == 0) {  /* fresh word begins */
        words = words + 1;
        inside_word = 1;
    }
}
```

Walking `I love C`, the counter changes like this:

```text
'I'   -> words becomes 1
' '   -> gap, inside_word = 0
'l'   -> words becomes 2
...
'C'   -> words becomes 3
final: words = 3
```

7. **Full program**

> 📂 Also saved as [`src/day22/q86_count_words.c`](../src/day22/q86_count_words.c)

```c
/* Day 22 - Q86: Count how many words are in a sentence.
 * A word is a chunk of letters with spaces around it.
 * Companies: TCS, Infosys, Wipro
 */
#include <stdio.h>

#define MAX 1000   /* longest sentence we can read */

int main(void)
{
    char line[MAX];

    printf("Enter a sentence: ");
    /* fgets reads the WHOLE line, spaces and all, until Enter */
    if (fgets(line, MAX, stdin) == NULL) {
        printf("No input given.\n");
        return 0;
    }

    int words = 0;       /* how many words we have found so far */
    int inside_word = 0; /* are we currently standing on letters? 1 = yes */

    /* Look at every character one by one */
    for (int i = 0; line[i] != '\0'; i++) {
        char c = line[i];

        /* Treat space, tab and newline as "gaps" between words */
        if (c == ' ' || c == '\t' || c == '\n') {
            inside_word = 0;          /* we stepped into a gap */
        } else {
            if (inside_word == 0) {   /* we just entered a brand-new word */
                words = words + 1;    /* so count it once */
                inside_word = 1;
            }
        }
    }

    printf("Number of words: %d\n", words);
    return 0;
}
```

8. **Dry run** (sentence = `I love C`)

| Step | char | is gap? | inside_word before | action | words |
|------|------|---------|--------------------|--------|-------|
| 1 | I | no | 0 | new word | 1 |
| 2 | (space) | yes | 1 | set flag 0 | 1 |
| 3 | l | no | 0 | new word | 2 |
| 4 | o,v,e | no | 1 | inside, skip | 2 |
| 5 | (space) | yes | 1 | set flag 0 | 2 |
| 6 | C | no | 0 | new word | 3 |
| 7 | (newline) | yes | 1 | set flag 0 | 3 |

9. **Sample input / output**

```text
Enter a sentence: I love C language
Number of words: 4
```

```text
Enter a sentence:    extra   spaces   here
Number of words: 3
```

10. **Watch out!** ⚠️
- Counting on every space is wrong — two spaces in a row would over-count. The flag fixes this by only counting at the START of a word.
- `fgets` keeps the newline `'\n'` at the end; we treat it as a gap so it does not become an extra word.
- Use `scanf("%s")` and you will only ever read one word — that is why we use `fgets` here.
- An empty line gives 0 words, which is correct.

11. **Speed (complexity)**
We look at each character exactly once, so it is fast — **O(n)** time. We only keep a couple of counters, so **O(1)** extra space.

12. **Interview tip** 🎯
Mention the "transition from gap to non-gap" idea — counting word-starts (not spaces) handles multiple/leading/trailing spaces correctly.

---

### Q87 — Character frequency

> Companies: Microsoft, Adobe, Paytm

1. **What is it asking?**
Given a string, tell how many times **each character** appears.
Example: input `hello` → `h`:1, `e`:1, `l`:2, `o`:1.

2. **Real-life analogy** 💡
Picture a row of jars labelled with every possible letter. As you read the word, you drop one bead into the jar that matches each letter. At the end, the bead count in each jar is that letter's frequency.

3. **New ideas you'll meet here**
- **Counting array** — a row of 256 little counters, one shelf for each possible character.
- **Array initialised to zero (`= {0}`)** — all shelves start empty (count 0).
- **ASCII code** — every character secretly has a number (e.g. `'a'` is 97); we use that number as the shelf address.
- **`unsigned char`** — a character read as a plain 0..255 number so it is always a safe shelf index.
- **`continue`** — "skip the rest of this loop turn and go to the next character."

4. **The plan (in human words)**
1. Read the line.
2. Make 256 counters, all starting at 0.
3. For each character, find its ASCII number and add 1 to that counter.
4. Skip the newline so it does not get counted.
5. At the end, walk all 256 counters and print only the ones bigger than 0.

5. **Diagram**

```mermaid
flowchart TD
    A["Read line, make count array all zeros"] --> B{"more characters ?"}
    B -- no --> F["Walk all 256 counters"]
    B -- yes --> C{"is it a newline ?"}
    C -- yes --> B
    C -- no --> D["index = character code"]
    D --> E["count at index = count plus 1"]
    E --> B
    F --> G{"counter bigger than 0 ?"}
    G -- yes --> H["Print character and its count"]
    G -- no --> I["skip"]
    H --> F
    I --> F
```

Here is how the `count` shelves look after reading `hello`:

```text
shelf (char):   h    e    l    o
              +----+----+----+----+
count:        | 1  | 1  | 2  | 1  |
              +----+----+----+----+
(all other shelves stay 0)
```

6. **Build it step by step**

Step A — make the counters and read input:

```c
#include <stdio.h>

int main(void)
{
    char line[1000];
    int count[256] = {0};   /* 256 shelves, all empty */
    fgets(line, 1000, stdin);
    printf("ready\n");
    return 0;
}
```

```text
ready
```

Step B — fill the counters:

```c
for (int i = 0; line[i] != '\0'; i++) {
    char c = line[i];
    if (c == '\n')
        continue;                       /* ignore the Enter key */
    unsigned char index = (unsigned char) c;
    count[index] = count[index] + 1;    /* one more of this character */
}
```

After reading `hello`:

```text
count['h'] = 1, count['e'] = 1, count['l'] = 2, count['o'] = 1
```

Step C — print only the used shelves:

```c
for (int code = 0; code < 256; code++) {
    if (count[code] > 0) {
        if (code == ' ')
            printf("'space' -> %d\n", count[code]);
        else
            printf("'%c' -> %d\n", code, count[code]);
    }
}
```

7. **Full program**

> 📂 Also saved as [`src/day22/q87_character_frequency.c`](../src/day22/q87_character_frequency.c)

```c
/* Day 22 - Q87: Count how many times each character appears in a string.
 * Companies: Microsoft, Adobe, Paytm
 */
#include <stdio.h>

#define MAX 1000   /* longest line we can read */

int main(void)
{
    char line[MAX];

    printf("Enter a string: ");
    if (fgets(line, MAX, stdin) == NULL) {
        printf("No input given.\n");
        return 0;
    }

    /* 256 little counters, one for every possible character code.
     * They all start at 0 because of the "= {0}". */
    int count[256] = {0};

    /* Walk the string and bump the counter for each character */
    for (int i = 0; line[i] != '\0'; i++) {
        char c = line[i];
        if (c == '\n')          /* ignore the Enter key at the end */
            continue;
        /* turn the character into a number 0..255 used as a shelf number */
        unsigned char index = (unsigned char) c;
        count[index] = count[index] + 1;
    }

    printf("Character frequencies:\n");
    /* Print only the characters that actually showed up */
    for (int code = 0; code < 256; code++) {
        if (count[code] > 0) {
            if (code == ' ')
                printf("'space' -> %d\n", count[code]);
            else
                printf("'%c' -> %d\n", code, count[code]);
        }
    }

    return 0;
}
```

8. **Dry run** (string = `hello`)

| Step | char | index (ASCII) | count change |
|------|------|---------------|--------------|
| 1 | h | 104 | count[104] = 1 |
| 2 | e | 101 | count[101] = 1 |
| 3 | l | 108 | count[108] = 1 |
| 4 | l | 108 | count[108] = 2 |
| 5 | o | 111 | count[111] = 1 |
| print | — | — | h:1 e:1 l:2 o:1 |

9. **Sample input / output**

```text
Enter a string: hello
Character frequencies:
'e' -> 1
'h' -> 1
'l' -> 2
'o' -> 1
```

(Output is in ASCII order: `e` (101) comes before `h` (104), and so on.)

10. **Watch out!** ⚠️
- A plain `char` can be negative on some compilers; cast to `unsigned char` before using it as an array index so you never reach a negative shelf.
- Remember to skip `'\n'`, or the newline gets counted as a character.
- The counters MUST start at 0 — that is what `= {0}` does. Forgetting it gives garbage counts.
- Uppercase and lowercase are different characters here (`'A'` ≠ `'a'`); mention to the interviewer if they want them merged.

11. **Speed (complexity)**
We read each character once (**O(n)**) then scan 256 fixed shelves, so it is fast and counts as **O(n)** time. The counter array is a fixed 256 boxes, so **O(1)** extra space.

12. **Interview tip** 🎯
Call it a "frequency array" or "hash by ASCII value" — it turns counting into O(n) instead of comparing every pair of characters.

---

### Q88 — Remove spaces from string

> Companies: Microsoft, Adobe, Paytm

1. **What is it asking?**
Given a string, build a new string with all the spaces taken out.
Example: input `a b c` → output `abc`.

2. **Real-life analogy** 💡
Think of pouring soup through a strainer: the broth (real letters) passes through into a new bowl, while the peas (spaces) get caught and thrown away. The new bowl holds only what you want.

3. **New ideas you'll meet here**
- **Two arrays** — one box `line` for the input, one fresh box `result` for the cleaned-up version.
- **Write index (`j`)** — a separate counter that says where to drop the next kept character.
- **Filtering** — keeping only the characters that pass a test (here: "is not a space").
- **`'\0'` terminator** — we must place the stop mark at the end of the new string ourselves.

4. **The plan (in human words)**
1. Read the line.
2. Start a write position `j = 0` for the new string.
3. Look at each character of the input.
4. Skip the newline; skip any space.
5. For every other character, copy it into `result[j]` and move `j` forward by 1.
6. After the loop, put `'\0'` at `result[j]` to close the new string.
7. Print `result`.

5. **Diagram**

```mermaid
flowchart TD
    A["Read line, j = 0"] --> B{"more characters ?"}
    B -- no --> G["result at j = end mark, print result"]
    B -- yes --> C{"is it newline or space ?"}
    C -- yes --> B
    C -- no --> D["result at j = character"]
    D --> E["j = j plus 1"]
    E --> B
```

Here is `a b c` being copied into `result`, skipping spaces:

```text
input  (line):   a  _  b  _  c
                 |     |     |
                 v     v     v   (spaces dropped)
output (result): a  b  c  '\0'
index of result: 0  1  2   3
```

6. **Build it step by step**

Step A — set up two boxes and read input:

```c
#include <stdio.h>

int main(void)
{
    char line[1000];
    char result[1000];
    fgets(line, 1000, stdin);
    int j = 0;            /* where to write next in result */
    return 0;
}
```

Step B — copy the keepers:

```c
for (int i = 0; line[i] != '\0'; i++) {
    char c = line[i];
    if (c == '\n')
        continue;        /* drop the Enter key */
    if (c != ' ') {      /* keep everything that is not a space */
        result[j] = c;
        j = j + 1;
    }
}
result[j] = '\0';        /* close the new string */
```

For input `a b c`, the new box fills like this:

```text
keep 'a' -> result = "a"     (j = 1)
skip ' '
keep 'b' -> result = "ab"    (j = 2)
skip ' '
keep 'c' -> result = "abc"   (j = 3)
add '\0' -> result = "abc"
```

Step C — print the result:

```c
printf("Without spaces: %s\n", result);
```

7. **Full program**

> 📂 Also saved as [`src/day22/q88_remove_spaces.c`](../src/day22/q88_remove_spaces.c)

```c
/* Day 22 - Q88: Remove all spaces from a string.
 * Companies: Microsoft, Adobe, Paytm
 */
#include <stdio.h>

#define MAX 1000

int main(void)
{
    char line[MAX];
    char result[MAX];   /* a fresh box to build the space-free word */

    printf("Enter a string: ");
    if (fgets(line, MAX, stdin) == NULL) {
        printf("No input given.\n");
        return 0;
    }

    int j = 0;  /* where to drop the next kept character in result */

    for (int i = 0; line[i] != '\0'; i++) {
        char c = line[i];
        if (c == '\n')        /* drop the trailing Enter, not part of the text */
            continue;
        if (c != ' ') {       /* keep everything that is NOT a plain space */
            result[j] = c;
            j = j + 1;
        }
    }
    result[j] = '\0';         /* close the new string with the end marker */

    printf("Without spaces: %s\n", result);
    return 0;
}
```

8. **Dry run** (string = `a b c`)

| Step | i | char | space? | action | j | result so far |
|------|---|------|--------|--------|---|---------------|
| 1 | 0 | a | no | copy | 1 | a |
| 2 | 1 | (space) | yes | skip | 1 | a |
| 3 | 2 | b | no | copy | 2 | ab |
| 4 | 3 | (space) | yes | skip | 2 | ab |
| 5 | 4 | c | no | copy | 3 | abc |
| 6 | 5 | (newline) | — | skip | 3 | abc |
| end | — | — | — | add '\0' | 3 | abc |

9. **Sample input / output**

```text
Enter a string: a b c
Without spaces: abc
```

```text
Enter a string: hello   world
Without spaces: helloworld
```

10. **Watch out!** ⚠️
- Keep TWO indexes: `i` reads the old string, `j` writes the new one. They move at different speeds because spaces are skipped.
- Always add `result[j] = '\0'` at the end, or printing `result` will spill garbage past your text.
- This version removes only plain spaces. To also remove tabs, add a check for `'\t'`.
- Make `result` at least as big as `line` so it never overflows.

11. **Speed (complexity)**
We read each character once and copy at most once, so it is fast — **O(n)** time. The `result` box is the same size as the input, so **O(n)** extra space.

12. **Interview tip** 🎯
Frame it as a "read pointer vs write pointer" filter — this same pattern removes duplicates, vowels, or any unwanted characters in one pass.

---

## ✅ Recap

- **Palindrome (Q85):** two fingers from both ends walking inward — **O(n)**, no extra space.
- **Count words (Q86):** use a flag and count each time you step from a gap into a word.
- **Character frequency (Q87):** a 256-slot counting array indexed by ASCII value counts everything in one pass.
- **Remove spaces (Q88):** a read index plus a write index filters out unwanted characters and rebuilds the string.
- Big lessons: use `fgets` when you need spaces, always end new strings with `'\0'`, and the two-pointer / write-index patterns show up everywhere in string interviews.

Next: [Day 23](../docs/day23.md) 🚀
