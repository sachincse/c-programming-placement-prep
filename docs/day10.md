# Day 10 — Pyramids (centered patterns with spaces)

Welcome to Day 10! 🎉 Today we learn to print **pyramids** — pretty triangle shapes that are pushed to the middle of the screen using **spaces** (the blank gaps you make with the spacebar). These patterns show up in almost every fresher interview because they prove you truly understand **loops** (instructions the computer repeats). Master the "spaces first, then symbols" trick once, and you can draw any pyramid forever.

## 🎯 What you'll learn today

- **Spaces** — printing blank gaps to push a shape toward the center.
- **Nested loops** — a loop inside another loop (one for rows, one for spaces, one for symbols).
- **Counting up and counting down** — making rows grow and then shrink.
- **The odd-number trick** — why each pyramid row has 1, 3, 5, 7 symbols.
- Printing **numbers** and **letters** in a centered shape, going up then back down.
- **ASCII** — the secret number behind every letter, which lets us turn numbers into `A`, `B`, `C`.

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q37 | Print star pyramid | TCS, Infosys, Wipro | _(code is in this lesson)_ |
| Q38 | Print reverse pyramid | TCS, Infosys, Wipro | _(code is in this lesson)_ |
| Q39 | Print number pyramid | TCS, Infosys, Wipro | _(code is in this lesson)_ |
| Q40 | Print character pyramid | Microsoft, Adobe, Paytm | _(code is in this lesson)_ |

> Note: Day 10 has no separate `.c` file. The **Full program** inside each section below is complete and ready to compile.

---

### Q37 — Print star pyramid

> Companies: TCS, Infosys, Wipro

**1. What is it asking?**
Draw a triangle made of stars (`*`) that points up and sits in the **middle**, not stuck to the left edge. The top has 1 star, and each row going down adds 2 more stars.

Example — input `n = 5` (n means "how many rows"):

```text
    *
   ***
  *****
 *******
*********
```

**2. Real-life analogy** 💡
Think of stacking glasses for a party tower. The top has 1 glass, the next row has more, the bottom is the widest — and you carefully **center** each row so the tower doesn't lean. The blank table space on the left of each upper row is exactly our "spaces".

**3. New ideas you'll meet here**
- **Variable** — a labelled box that holds a value; here `n` holds how many rows. 📦
- **for-loop** — a way to repeat steps a fixed number of times, like "do this for row 1, 2, 3...".
- **Nested loop** — a loop placed inside another loop; the inside one finishes fully for each step of the outside one.
- **Spaces loop** — an inner loop that prints blank gaps to push the stars toward the center.
- **Stars loop** — an inner loop that prints the `*` symbols for the current row.
- **Newline `\n`** — a special signal that means "go to the next line" (like pressing Enter).
- **Odd-number pattern** — row 1 has 1 star, row 2 has 3, row 3 has 5... the count is `2*row - 1`.

**4. The plan (in human words)**
1. Read `n`, the number of rows.
2. Go through each row, from `row = 1` up to `row = n`.
3. For each row, first print the spaces: `n - row` of them (top rows need more spaces).
4. Then print the stars: `2*row - 1` of them.
5. After the stars, print a newline so the next row starts fresh.
6. Stop when all rows are done.

**5. Diagram**

```mermaid
flowchart TD
    A["Start: read n"] --> B["row = 1"]
    B --> C{"row &lt;= n ?"}
    C -- no --> Z["Done"]
    C -- yes --> D["print n minus row spaces"]
    D --> E["print 2 times row minus 1 stars"]
    E --> F["print newline"]
    F --> G["row = row + 1"]
    G --> C
```

ASCII box drawing of what each row contains for `n = 5` (dots show spaces):

```text
row=1:  ....*          spaces = 4, stars = 1
row=2:  ...***         spaces = 3, stars = 3
row=3:  ..*****        spaces = 2, stars = 5
row=4:  .*******       spaces = 1, stars = 7
row=5:  *********       spaces = 0, stars = 9
```

**6. Build it step by step**

Step A — just loop over the rows and show the row number (no shape yet), so we trust the outer loop:

```c
#include <stdio.h>

int main(void) {
    int n = 5;                 // n = how many rows we want
    for (int row = 1; row <= n; row++) {   // visit each row 1..n
        printf("row %d\n", row);           // \n moves to next line
    }
    return 0;
}
```

State / output for `n = 5`:

```text
row 1
row 2
row 3
row 4
row 5
```

Step B — add the **spaces** loop. For each row we print `n - row` spaces, then a marker `|` so we can SEE where the stars will start:

```c
#include <stdio.h>

int main(void) {
    int n = 5;
    for (int row = 1; row <= n; row++) {
        // inner loop 1: print the leading spaces that center the row
        for (int s = 1; s <= n - row; s++) {
            printf(" ");        // one blank gap each time
        }
        printf("|\n");          // marker shows where stars would begin
    }
    return 0;
}
```

Output for `n = 5` (the `|` marks line up into a slope — perfect):

```text
    |
   |
  |
 |
|
```

Step C — replace the marker with the real **stars** loop (`2*row - 1` stars):

```c
#include <stdio.h>

int main(void) {
    int n = 5;
    for (int row = 1; row <= n; row++) {
        for (int s = 1; s <= n - row; s++) {
            printf(" ");                 // spaces to center
        }
        for (int star = 1; star <= 2 * row - 1; star++) {
            printf("*");                 // the actual stars
        }
        printf("\n");                    // end this row
    }
    return 0;
}
```

Output for `n = 5`:

```text
    *
   ***
  *****
 *******
*********
```

**7. Full program**

```c
#include <stdio.h>

#define MAX 100   // safety cap so a silly huge n cannot misbehave

int main(void) {
    int n;

    printf("Enter number of rows: ");
    // scanf reads what the user types; %d means "read a whole number".
    // We check it returned 1 (read one number) so bad input is caught.
    if (scanf("%d", &n) != 1) {
        printf("Please enter a valid whole number.\n");
        return 0;
    }
    if (n < 1 || n > MAX) {          // guard: keep n sensible
        printf("Please enter a number between 1 and %d.\n", MAX);
        return 0;
    }

    // Outer loop: one turn per row, from the top (1) to the bottom (n).
    for (int row = 1; row <= n; row++) {
        // Inner loop 1: leading spaces. Top rows need more spaces
        // (n - row) so every row stays centered.
        for (int s = 1; s <= n - row; s++) {
            printf(" ");
        }
        // Inner loop 2: the stars. Row 1 -> 1 star, row 2 -> 3 stars,
        // so the count is the odd number 2*row - 1.
        for (int star = 1; star <= 2 * row - 1; star++) {
            printf("*");
        }
        printf("\n");   // move to the next line after each row
    }
    return 0;
}
```

**8. Dry run** (tracing `n = 3`)

| Step | row | spaces (n-row) | stars (2*row-1) | line printed |
|------|-----|----------------|-----------------|--------------|
| 1 | 1 | 2 | 1 | `  *` |
| 2 | 2 | 1 | 3 | ` ***` |
| 3 | 3 | 0 | 5 | `*****` |
| 4 | 4 | loop ends (row > n) | — | nothing |

**9. Sample input / output**

```text
Enter number of rows: 5
    *
   ***
  *****
 *******
*********
```

**10. Watch out!** ⚠️
- Forgetting the spaces loop — then the triangle hugs the left edge instead of centering.
- Printing `row` stars instead of `2*row - 1` — you'd get a right triangle, not a pyramid.
- Forgetting the `\n` after the stars — everything smushes onto one line.
- Mixing up `<=` and `<` in the loops — you'll be off by one star or one row.

**11. Speed (complexity)**
We print roughly `n` rows, and each row prints up to `n` characters, so the total work grows with `n * n`. In plain words: a bit of work for each spot in a square — that's **O(n²)** time. We use only a couple of counter boxes, so it's **O(1)** (constant) space.

**12. Interview tip** 🎯
Say out loud: "spaces = `n - row`, stars = `2*row - 1`" — naming the two formulas instantly shows the interviewer you understand centering.

---

### Q38 — Print reverse pyramid

> Companies: TCS, Infosys, Wipro

**1. What is it asking?**
Draw the same star pyramid but **upside down**: the widest row is on top, and it shrinks down to a single star at the bottom. It still stays centered.

Example — input `n = 5`:

```text
*********
 *******
  *****
   ***
    *
```

**2. Real-life analogy** 💡
Imagine an ice-cream cone tip pointing **down**. The big scoop is at the top and it tapers to a point at the bottom — the reverse of the glass tower from Q37.

**3. New ideas you'll meet here**
- **Counting down** — running the loop from `n` down to `1` instead of up; we use `row--` (subtract one each turn).
- **Same two formulas, flipped order** — spaces and stars still use `n - row` and `2*row - 1`, but now bigger rows come first.
- (Reuses **nested loop**, **spaces loop**, **stars loop**, **newline** from Q37.)

**4. The plan (in human words)**
1. Read `n`.
2. Start the row counter at `n` and go **down** to `1`.
3. For each row, print `n - row` spaces (the bottom rows need more spaces — and the bottom rows have small `row`, so this still works out).
4. Then print `2*row - 1` stars.
5. Print a newline.
6. Stop after the row with a single star.

**5. Diagram**

```mermaid
flowchart TD
    A["Start: read n"] --> B["row = n"]
    B --> C{"row &gt;= 1 ?"}
    C -- no --> Z["Done"]
    C -- yes --> D["print n minus row spaces"]
    D --> E["print 2 times row minus 1 stars"]
    E --> F["print newline"]
    F --> G["row = row - 1"]
    G --> C
```

ASCII box drawing for `n = 5` (dots show spaces):

```text
row=5:  *********       spaces = 0, stars = 9
row=4:  .*******       spaces = 1, stars = 7
row=3:  ..*****        spaces = 2, stars = 5
row=2:  ...***         spaces = 3, stars = 3
row=1:  ....*          spaces = 4, stars = 1
```

**6. Build it step by step**

Step A — count **down** from `n` to `1` and just show the row number:

```c
#include <stdio.h>

int main(void) {
    int n = 5;
    for (int row = n; row >= 1; row--) {   // start at n, subtract 1 each time
        printf("row %d\n", row);
    }
    return 0;
}
```

State / output for `n = 5`:

```text
row 5
row 4
row 3
row 2
row 1
```

Step B — add the spaces and the stars (same formulas as Q37, just the counting direction changed):

```c
#include <stdio.h>

int main(void) {
    int n = 5;
    for (int row = n; row >= 1; row--) {
        for (int s = 1; s <= n - row; s++) {
            printf(" ");                 // center each shrinking row
        }
        for (int star = 1; star <= 2 * row - 1; star++) {
            printf("*");
        }
        printf("\n");
    }
    return 0;
}
```

Output for `n = 5`:

```text
*********
 *******
  *****
   ***
    *
```

**7. Full program**

```c
#include <stdio.h>

#define MAX 100

int main(void) {
    int n;

    printf("Enter number of rows: ");
    if (scanf("%d", &n) != 1) {
        printf("Please enter a valid whole number.\n");
        return 0;
    }
    if (n < 1 || n > MAX) {
        printf("Please enter a number between 1 and %d.\n", MAX);
        return 0;
    }

    // Outer loop counts DOWN: the first row (row = n) is the widest.
    for (int row = n; row >= 1; row--) {
        // Spaces grow as rows get smaller, keeping the shape centered.
        for (int s = 1; s <= n - row; s++) {
            printf(" ");
        }
        // Stars use the same odd-number formula as the upright pyramid.
        for (int star = 1; star <= 2 * row - 1; star++) {
            printf("*");
        }
        printf("\n");
    }
    return 0;
}
```

**8. Dry run** (tracing `n = 3`)

| Step | row | spaces (n-row) | stars (2*row-1) | line printed |
|------|-----|----------------|-----------------|--------------|
| 1 | 3 | 0 | 5 | `*****` |
| 2 | 2 | 1 | 3 | ` ***` |
| 3 | 1 | 2 | 1 | `  *` |
| 4 | 0 | loop ends (row < 1) | — | nothing |

**9. Sample input / output**

```text
Enter number of rows: 4
*******
 *****
  ***
   *
```

**10. Watch out!** ⚠️
- Using `row++` by mistake with a `>= 1` test — the loop never ends (infinite loop). Going down needs `row--`.
- Forgetting to start at `n`; starting at `1` gives you the upright pyramid again.
- Dropping the spaces loop — the shape flushes left and no longer looks like a tapering point.

**11. Speed (complexity)**
Same as Q37: about `n` rows times up to `n` characters each, so **O(n²)** time and **O(1)** space. Counting down does not change the amount of work.

**12. Interview tip** 🎯
"Reverse pyramid is the upright one with the loop direction flipped (`for row = n down to 1`)" — connecting it to Q37 shows pattern thinking.

---

### Q39 — Print number pyramid

> Companies: TCS, Infosys, Wipro

**1. What is it asking?**
Print a centered pyramid of **numbers** where each row counts **up** to the row number and then back **down** to 1.

Example — input `n = 5`:

```text
    1
   121
  12321
 1234321
123454321
```

**2. Real-life analogy** 💡
Like climbing stairs and coming back: 1, 2, 3, then 3, 2, 1. You go up to the top step (the row number) and then walk back down — a mirror in the middle.

**3. New ideas you'll meet here**
- **Two number loops per row** — one counts up `1..row`, the other counts back down `row-1..1`.
- **Printing a number with `%d`** — `%d` is the placeholder that tells `printf` to show a whole number.
- **The mirror point** — the biggest digit (`row`) is printed once in the middle, so the down-loop starts at `row - 1` to avoid printing it twice.
- (Reuses **nested loop**, **spaces loop**, **newline** from Q37.)

**4. The plan (in human words)**
1. Read `n`.
2. For each row from `1` to `n`:
   - Print `n - row` spaces to center it.
   - Count **up**: print `1, 2, ..., up to row`.
   - Count **down**: print `row-1, row-2, ..., down to 1` (start one below the peak so we don't repeat it).
   - Print a newline.
3. Stop after row `n`.

**5. Diagram**

```mermaid
flowchart TD
    A["Start: read n"] --> B["row = 1"]
    B --> C{"row &lt;= n ?"}
    C -- no --> Z["Done"]
    C -- yes --> D["print n minus row spaces"]
    D --> E["count up: print 1 to row"]
    E --> F["count down: print row minus 1 down to 1"]
    F --> G["print newline"]
    G --> H["row = row + 1"]
    H --> C
```

ASCII box drawing for `n = 4`, showing the up part and down part of each row (dots are spaces):

```text
row=1:  ...1          up: 1            down: (none)
row=2:  ..121         up: 1 2          down: 1
row=3:  .12321        up: 1 2 3        down: 2 1
row=4:  1234321       up: 1 2 3 4      down: 3 2 1
```

**6. Build it step by step**

Step A — get the centered spaces and just the **up** count working:

```c
#include <stdio.h>

int main(void) {
    int n = 5;
    for (int row = 1; row <= n; row++) {
        for (int s = 1; s <= n - row; s++) {
            printf(" ");
        }
        for (int up = 1; up <= row; up++) {   // count up 1..row
            printf("%d", up);                 // %d prints a whole number
        }
        printf("\n");
    }
    return 0;
}
```

Output for `n = 5` (half a pyramid so far — only the climbing side):

```text
    1
   12
  123
 1234
12345
```

Step B — add the **down** count. Start at `row - 1` so the peak digit isn't repeated:

```c
#include <stdio.h>

int main(void) {
    int n = 5;
    for (int row = 1; row <= n; row++) {
        for (int s = 1; s <= n - row; s++) {
            printf(" ");
        }
        for (int up = 1; up <= row; up++) {       // climb up to the peak
            printf("%d", up);
        }
        for (int down = row - 1; down >= 1; down--) {  // walk back down
            printf("%d", down);
        }
        printf("\n");
    }
    return 0;
}
```

Output for `n = 5`:

```text
    1
   121
  12321
 1234321
123454321
```

**7. Full program**

```c
#include <stdio.h>

#define MAX 9   // single digits only (1..9) so the pyramid lines up neatly

int main(void) {
    int n;

    printf("Enter number of rows (1 to %d): ", MAX);
    if (scanf("%d", &n) != 1) {
        printf("Please enter a valid whole number.\n");
        return 0;
    }
    if (n < 1 || n > MAX) {
        printf("Please enter a number between 1 and %d.\n", MAX);
        return 0;
    }

    for (int row = 1; row <= n; row++) {
        // Center the row with leading spaces.
        for (int s = 1; s <= n - row; s++) {
            printf(" ");
        }
        // Climbing side: 1, 2, ..., up to row (the peak).
        for (int up = 1; up <= row; up++) {
            printf("%d", up);
        }
        // Descending side: row-1, ..., 1. Start at row-1 so the peak
        // digit is printed only once (no doubled middle number).
        for (int down = row - 1; down >= 1; down--) {
            printf("%d", down);
        }
        printf("\n");
    }
    return 0;
}
```

**8. Dry run** (tracing `n = 3`)

| Step | row | spaces | up part | down part | line printed |
|------|-----|--------|---------|-----------|--------------|
| 1 | 1 | 2 | `1` | (none) | `  1` |
| 2 | 2 | 1 | `12` | `1` | ` 121` |
| 3 | 3 | 0 | `123` | `21` | `12321` |

**9. Sample input / output**

```text
Enter number of rows (1 to 9): 5
    1
   121
  12321
 1234321
123454321
```

**10. Watch out!** ⚠️
- Starting the down-loop at `row` instead of `row - 1` — you print the peak twice (e.g. `1221` instead of `121`).
- Using `n` bigger than 9 — two-digit numbers break the neat centering (that's why we cap at 9).
- Printing a space between digits — the pyramid sides won't line up; print digits with no gaps.

**11. Speed (complexity)**
About `n` rows, each printing up to `2*n` digits, so the work grows with `n * n` — **O(n²)** time. Only counter boxes are used: **O(1)** space.

**12. Interview tip** 🎯
"Each row is a palindrome: count up to `row`, then down from `row-1`" — using the word *palindrome* (reads the same both ways) sounds sharp.

---

### Q40 — Print character pyramid

> Companies: Microsoft, Adobe, Paytm

**1. What is it asking?**
Print a centered pyramid of **letters** where each row goes up the alphabet to a peak letter and then back down — just like the number pyramid, but with `A, B, C...`.

Example — input `n = 5`:

```text
    A
   ABA
  ABCBA
 ABCDCBA
ABCDEDCBA
```

**2. Real-life analogy** 💡
Like singing the alphabet up a hill and back: A-B-C-B-A. You rise to the highest letter for that row, then come back down the same letters.

**3. New ideas you'll meet here**
- **ASCII** — every letter secretly has a number: `A` is 65, `B` is 66, `C` is 67, and so on in order. The computer stores letters as these numbers.
- **char type** — a `char` is a box that holds **one** character, like the letter `A`.
- **`%c`** — the placeholder that tells `printf` to show a single character (a letter), unlike `%d` for numbers.
- **Letter math** — because letters are numbers underneath, `'A' + 1` gives `'B'`, and `'A' + 2` gives `'C'`. We add a small count to `'A'` to get the right letter.
- (Reuses **nested loop**, **spaces loop**, **up/down loops**, **newline**.)

**4. The plan (in human words)**
1. Read `n` (how many rows; capped so we don't run past `Z`).
2. For each row from `1` to `n`:
   - Print `n - row` spaces to center it.
   - Count **up**: for `i = 0, 1, ..., up to row-1`, print the letter `'A' + i` (so A, then B, then C...).
   - Count **down**: for `i = row-2, ..., 0`, print `'A' + i` again going backward.
   - Print a newline.
3. Stop after row `n`.

**5. Diagram**

```mermaid
flowchart TD
    A["Start: read n"] --> B["row = 1"]
    B --> C{"row &lt;= n ?"}
    C -- no --> Z["Done"]
    C -- yes --> D["print n minus row spaces"]
    D --> E["up: i from 0 to row minus 1, print A plus i"]
    E --> F["down: i from row minus 2 to 0, print A plus i"]
    F --> G["print newline"]
    G --> H["row = row + 1"]
    H --> C
```

ASCII box drawing for `n = 4`, showing how the offset `i` maps to a letter (dots are spaces):

```text
i      = 0   1   2   3
letter = A   B   C   D     (because letter = 'A' + i, using ASCII)

row=1:  ...A          up letters: A           down: (none)
row=2:  ..ABA         up letters: A B         down: A
row=3:  .ABCBA        up letters: A B C       down: B A
row=4:  ABCDCBA       up letters: A B C D     down: C B A
```

**6. Build it step by step**

Step A — first SEE the ASCII idea: print a letter by adding to `'A'`. We cast to `char` so `%c` shows a letter, not a number:

```c
#include <stdio.h>

int main(void) {
    // 'A' is really the number 65. Adding moves along the alphabet.
    for (int i = 0; i < 5; i++) {
        printf("%c", (char)('A' + i));   // %c prints ONE character
    }
    printf("\n");
    return 0;
}
```

Output:

```text
ABCDE
```

Step B — add spaces and the **up** letters per row:

```c
#include <stdio.h>

int main(void) {
    int n = 5;
    for (int row = 1; row <= n; row++) {
        for (int s = 1; s <= n - row; s++) {
            printf(" ");
        }
        for (int i = 0; i <= row - 1; i++) {     // up: A, B, ... peak
            printf("%c", (char)('A' + i));
        }
        printf("\n");
    }
    return 0;
}
```

Output for `n = 5` (climbing side only):

```text
    A
   AB
  ABC
 ABCD
ABCDE
```

Step C — add the **down** letters, starting at `row - 2` so the peak letter is not repeated:

```c
#include <stdio.h>

int main(void) {
    int n = 5;
    for (int row = 1; row <= n; row++) {
        for (int s = 1; s <= n - row; s++) {
            printf(" ");
        }
        for (int i = 0; i <= row - 1; i++) {        // climb up
            printf("%c", (char)('A' + i));
        }
        for (int i = row - 2; i >= 0; i--) {        // walk back down
            printf("%c", (char)('A' + i));
        }
        printf("\n");
    }
    return 0;
}
```

Output for `n = 5`:

```text
    A
   ABA
  ABCBA
 ABCDCBA
ABCDEDCBA
```

**7. Full program**

```c
#include <stdio.h>

#define MAX 26   // 26 letters in the alphabet (A..Z), so cap n at 26

int main(void) {
    int n;

    printf("Enter number of rows (1 to %d): ", MAX);
    if (scanf("%d", &n) != 1) {
        printf("Please enter a valid whole number.\n");
        return 0;
    }
    if (n < 1 || n > MAX) {
        printf("Please enter a number between 1 and %d.\n", MAX);
        return 0;
    }

    for (int row = 1; row <= n; row++) {
        // Center the row with spaces, just like the other pyramids.
        for (int s = 1; s <= n - row; s++) {
            printf(" ");
        }
        // Climbing side. i is an offset from 'A':
        //   i = 0 -> 'A', i = 1 -> 'B', ... because letters are stored
        //   as ASCII numbers ('A' is 65), so 'A' + i is the next letter.
        for (int i = 0; i <= row - 1; i++) {
            printf("%c", (char)('A' + i));   // %c prints one character
        }
        // Descending side. Start at row-2 so the peak letter (offset
        // row-1) is printed only once, giving a mirror like ABCBA.
        for (int i = row - 2; i >= 0; i--) {
            printf("%c", (char)('A' + i));
        }
        printf("\n");
    }
    return 0;
}
```

**8. Dry run** (tracing `n = 3`)

| Step | row | spaces | up letters (A+i, i=0..row-1) | down letters (i=row-2..0) | line printed |
|------|-----|--------|------------------------------|---------------------------|--------------|
| 1 | 1 | 2 | `A` | (none) | `  A` |
| 2 | 2 | 1 | `AB` | `A` | ` ABA` |
| 3 | 3 | 0 | `ABC` | `BA` | `ABCBA` |

**9. Sample input / output**

```text
Enter number of rows (1 to 26): 5
    A
   ABA
  ABCBA
 ABCDCBA
ABCDEDCBA
```

**10. Watch out!** ⚠️
- Using `%d` instead of `%c` — you'd print the ASCII numbers (65, 66...) instead of letters.
- Starting the down-loop at `row - 1` — you'd repeat the peak letter (e.g. `ABBA` instead of `ABA`).
- Forgetting the `(char)` cast is okay for printing, but never let `n` exceed 26 — past `'Z'` you get strange symbols.
- Counting letters from `1` instead of offset `0` — remember `'A'` is `'A' + 0`.

**11. Speed (complexity)**
Like the others: about `n` rows, each up to `2*n` letters, so **O(n²)** time and **O(1)** space.

**12. Interview tip** 🎯
"Letters are just numbers — `'A' + i` walks the alphabet because of ASCII" — saying *ASCII* confidently is a green flag for interviewers.

---

## ✅ Recap

- Every centered pyramid = **spaces first** (`n - row`), then the **symbols**.
- Star pyramid uses the **odd-number** count `2*row - 1`; the **reverse** one just flips the loop to count down.
- Number and character pyramids **count up to a peak, then back down** (a mirror / palindrome), skipping the peak on the way down so it isn't doubled.
- Letters work through **ASCII**: `'A' + i` gives `A, B, C...`, printed with `%c`.
- All four are **O(n²)** time and **O(1)** space — and they all share the exact same skeleton.

Next: [Day 11](../docs/day11.md) 🚀
