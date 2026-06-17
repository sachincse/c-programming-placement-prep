# Day 9 — Patterns (part 2): reverse and hollow

Welcome back! 🎉 Yesterday you learned to draw growing shapes. Today we flip them around (shapes that *shrink*), fill rows with the same letter, and even draw shapes that are **empty in the middle** (we call those "hollow"). Patterns show up constantly in TCS, Infosys, and Wipro interviews because they prove you really understand loops — so let's make them feel easy.

## 🎯 What you'll learn today
- How to make a pattern **shrink** instead of grow (counting *down* with loops).
- How to print **numbers** in a shrinking triangle.
- How to repeat the **same character** across a whole row using letters and ASCII.
- How to draw a **hollow** (empty-inside) shape by printing spaces in the middle.
- How to use an `if` inside loops to decide **star vs space**.

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q33 | Print reverse star pattern | TCS, Infosys, Wipro | *(code is inside this lesson)* |
| Q34 | Print reverse number triangle (12345 / 1234 / 123 / 12 / 1) | TCS, Infosys, Wipro | *(code is inside this lesson)* |
| Q35 | Print repeated character pattern (A / BB / CCC / DDDD / EEEEE) | Microsoft, Adobe, Paytm | *(code is inside this lesson)* |
| Q36 | Print hollow square pattern | TCS, Infosys, Wipro | *(code is inside this lesson)* |

---

### Q33 — Print reverse star pattern

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
We must print stars (`*`) in rows, but the rows get **smaller** as we go down. The first row has the most stars, the last row has just one. With `n = 5`:

```text
*****
****
***
**
*
```

2. **Real-life analogy** 💡
Think of eating a stack of 5 cookies 🍪. After each bite you have one fewer cookie left. Row by row, the pile shrinks — that's exactly what this pattern does.

3. **New ideas you'll meet here**
- **Variable** — a labeled box that holds one value, like `n` holding the number 5.
- **for-loop** — a way to repeat something a fixed number of times, like "do this 5 times".
- **Nested loop** — a loop **inside** another loop; the inner one runs fully for every single turn of the outer one (rows × stars).
- **Counting down** — making the inner loop print **fewer** items each row, which is what creates the shrinking shape.
- **`printf`** — the command that prints text to the screen.
- **Newline `\n`** — a special signal that means "go to the next line".

4. **The plan (in human words)**
1. Start with the number of rows, `n` (let's say 5).
2. Look at row 1, then row 2, and so on down to row `n`. Call the current row number `i`.
3. On row `i`, the number of stars to print is `n - i + 1` (row 1 → 5 stars, row 2 → 4 stars...).
4. Print that many stars one after another.
5. After finishing the stars on a row, print a newline so the next row starts fresh.
6. Repeat until all rows are done.

5. **Diagram**

```mermaid
flowchart TD
    A["Start, read n"] --> B["i = 1"]
    B --> C{"i &lt;= n ?"}
    C -- no --> H["Done"]
    C -- yes --> D["stars = n minus i plus 1"]
    D --> E["print stars many times"]
    E --> F["print newline"]
    F --> G["i = i + 1"]
    G --> C
```

Here is how the rows shrink for `n = 5` (each block is one printed star):

```text
row i=1 : [*][*][*][*][*]   -> 5 stars
row i=2 : [*][*][*][*]       -> 4 stars
row i=3 : [*][*][*]          -> 3 stars
row i=4 : [*][*]             -> 2 stars
row i=5 : [*]                -> 1 star
```

6. **Build it step by step**

Step A — first, just walk through the rows and announce each one:

```c
#include <stdio.h>

int main(void) {
    int n = 5;                 // total number of rows
    for (int i = 1; i <= n; i++) {   // i is the current row number
        printf("row %d\n", i); // for now just say which row we are on
    }
    return 0;
}
```

```text
row 1
row 2
row 3
row 4
row 5
```

Step B — now replace the message with the right number of stars. The stars on row `i` is `n - i + 1`:

```c
#include <stdio.h>

int main(void) {
    int n = 5;
    for (int i = 1; i <= n; i++) {
        int stars = n - i + 1;          // row 1 -> 5, row 2 -> 4, ...
        for (int j = 1; j <= stars; j++) {  // inner loop prints the stars
            printf("*");
        }
        printf("\n");                   // move to next line after the row
    }
    return 0;
}
```

```text
*****
****
***
**
*
```

7. **Full program**

```c
#include <stdio.h>

int main(void) {
    int n = 5;  // number of rows (the tallest row has n stars)

    // Outer loop: one turn per row, from row 1 down to row n.
    for (int i = 1; i <= n; i++) {
        // On row i we want (n - i + 1) stars, so the count shrinks each row.
        int stars = n - i + 1;

        // Inner loop: print one '*' at a time until we hit the count.
        for (int j = 1; j <= stars; j++) {
            printf("*");
        }

        // End the row so the next row prints on a fresh line.
        printf("\n");
    }

    return 0;
}
```

8. **Dry run** (tracing `n = 5`)

| Step | i | stars (n-i+1) | What gets printed |
|------|---|---------------|-------------------|
| 1 | 1 | 5 | `*****` then newline |
| 2 | 2 | 4 | `****` then newline |
| 3 | 3 | 3 | `***` then newline |
| 4 | 4 | 2 | `**` then newline |
| 5 | 5 | 1 | `*` then newline |
| 6 | 6 | — | `6 <= 5` is false, loop stops |

9. **Sample input / output**

```text
*****
****
***
**
*
```

10. **Watch out!** ⚠️
- Forgetting `printf("\n")` after each row makes everything print on one long line.
- Writing `n - i` instead of `n - i + 1` gives you 4,3,2,1,0 — the last row would have **zero** stars.
- Starting `i` at 0 instead of 1 throws the counting off; keep it simple with `i = 1`.

11. **Speed (complexity)**
We print one star for each spot in the triangle. The number of spots is about half of `n × n`, so we say the time is **O(n²)** ("n squared" — grows with the square of the rows). We only use a few number boxes, so the extra memory is **O(1)** (constant — tiny no matter how big `n` is).

12. **Interview tip** 🎯
When a pattern *shrinks*, the trick is almost always to make the inner count `n - i + 1` instead of just `i`.

---

### Q34 — Print reverse number triangle

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
Print rows of numbers that start at 1 and count up, but each row is **shorter** than the one above it. With `n = 5`:

```text
12345
1234
123
12
1
```

2. **Real-life analogy** 💡
Imagine a countdown of stairs 🪜: the top stair lets you walk 5 steps (1,2,3,4,5), the next only 4 steps, and the bottom only 1. Each step you announce its number out loud.

3. **New ideas you'll meet here**
- **Nested loop** — a loop inside a loop; outer picks the row, inner prints the numbers in that row.
- **Loop counter as data** — using the loop variable `j` itself as the number we print, not just as a counter.
- **`%d` format specifier** — the little code inside `printf` that means "put an integer (whole number) here".
- **Shrinking length** — making each row one number shorter, which builds the upside-down look.

4. **The plan (in human words)**
1. Decide `n`, the number of rows (5).
2. For each row `i` from 1 to `n`:
3. Figure out how many numbers this row shows: it is `n - i + 1` (row 1 → 5 numbers, row 2 → 4...).
4. Print the numbers `1, 2, 3, ...` up to that count, side by side with no spaces.
5. Print a newline to end the row.
6. Repeat for every row.

5. **Diagram**

```mermaid
flowchart TD
    A["Start, read n"] --> B["i = 1"]
    B --> C{"i &lt;= n ?"}
    C -- no --> J["Done"]
    C -- yes --> D["count = n minus i plus 1"]
    D --> E["j = 1"]
    E --> F{"j &lt;= count ?"}
    F -- no --> H["print newline"]
    F -- yes --> G["print j, then j = j + 1"]
    G --> F
    H --> I["i = i + 1"]
    I --> C
```

How the row lengths shrink for `n = 5`:

```text
row i=1 : [1][2][3][4][5]   -> count 5
row i=2 : [1][2][3][4]       -> count 4
row i=3 : [1][2][3]          -> count 3
row i=4 : [1][2]             -> count 2
row i=5 : [1]                -> count 1
```

6. **Build it step by step**

Step A — print one full row of 1..5 to make sure the inner idea works:

```c
#include <stdio.h>

int main(void) {
    int count = 5;
    for (int j = 1; j <= count; j++) {  // j is BOTH the counter and the number we print
        printf("%d", j);                // %d means "print this integer here"
    }
    printf("\n");
    return 0;
}
```

```text
12345
```

Step B — wrap it in an outer loop and shrink the count each row:

```c
#include <stdio.h>

int main(void) {
    int n = 5;
    for (int i = 1; i <= n; i++) {
        int count = n - i + 1;          // numbers in this row: 5, then 4, then 3...
        for (int j = 1; j <= count; j++) {
            printf("%d", j);            // prints 1,2,3,... up to count
        }
        printf("\n");
    }
    return 0;
}
```

```text
12345
1234
123
12
1
```

7. **Full program**

```c
#include <stdio.h>

int main(void) {
    int n = 5;  // number of rows

    // Outer loop chooses the row (i goes 1..n).
    for (int i = 1; i <= n; i++) {
        // Each row shows fewer numbers than the one above it.
        int count = n - i + 1;

        // Inner loop prints 1,2,3,...,count. We REUSE j as the number itself.
        for (int j = 1; j <= count; j++) {
            printf("%d", j);
        }

        // Finish this row before starting the next.
        printf("\n");
    }

    return 0;
}
```

8. **Dry run** (tracing `n = 5`)

| Step | i | count (n-i+1) | Inner prints | Row output |
|------|---|---------------|--------------|------------|
| 1 | 1 | 5 | 1,2,3,4,5 | `12345` |
| 2 | 2 | 4 | 1,2,3,4 | `1234` |
| 3 | 3 | 3 | 1,2,3 | `123` |
| 4 | 4 | 2 | 1,2 | `12` |
| 5 | 5 | 1 | 1 | `1` |

9. **Sample input / output**

```text
12345
1234
123
12
1
```

10. **Watch out!** ⚠️
- Printing `%d ` (with a space) would space the numbers apart — fine only if the question wants spaces; here we keep them tight.
- Always restart `j` at 1 for each row, or the second row would continue 6,7,8...
- Using `i` instead of `j` inside the inner `printf` prints the row number repeated, not 1,2,3.

11. **Speed (complexity)**
We print one number per spot in the triangle, so the time is **O(n²)**. We use only a couple of number boxes, so the space is **O(1)**.

12. **Interview tip** 🎯
The same `n - i + 1` shrinking trick from stars works for numbers — patterns reuse the same skeleton with a different thing printed inside.

---

### Q35 — Print repeated character pattern

> Companies: Microsoft, Adobe, Paytm

1. **What is it asking?**
Print a growing triangle where **each row repeats one letter** — and the letter advances each row: row 1 is `A`, row 2 is `BB`, row 3 is `CCC`, and so on. With `n = 5`:

```text
A
BB
CCC
DDDD
EEEEE
```

2. **Real-life analogy** 💡
Think of a karaoke screen 🎤 where line 1 says "A", line 2 says "BB", and so on — each new line uses the **next letter of the alphabet** and repeats it a little more.

3. **New ideas you'll meet here**
- **`char` type** — a box that holds a single character, like the letter `'A'`.
- **ASCII** — a secret numbering where every character has a number; `'A'` is 65, `'B'` is 66, and so on, so letters are stored as numbers under the hood.
- **Character math** — because letters are really numbers, `'A' + 1` gives `'B'`, and `'A' + (i - 1)` gives the i-th letter.
- **`%c` format specifier** — the code inside `printf` that means "print this as a character".
- **Nested loop** — outer loop picks the row (and the letter), inner loop repeats that letter.

4. **The plan (in human words)**
1. Pick `n`, the number of rows (5).
2. For each row `i` from 1 to `n`:
3. Work out which letter this row uses: the 1st row uses `'A'`, the i-th row uses the letter `'A' + (i - 1)`.
4. Print that letter `i` times (row 1 → once, row 2 → twice...).
5. End the row with a newline.
6. Repeat for all rows.

5. **Diagram**

```mermaid
flowchart TD
    A["Start, read n"] --> B["i = 1"]
    B --> C{"i &lt;= n ?"}
    C -- no --> J["Done"]
    C -- yes --> D["letter = char of A plus i minus 1"]
    D --> E["j = 1"]
    E --> F{"j &lt;= i ?"}
    F -- no --> H["print newline"]
    F -- yes --> G["print letter, then j = j + 1"]
    G --> F
    H --> I["i = i + 1"]
    I --> C
```

Here is the letter and ASCII number used by each row (`n = 5`):

```text
row i=1 : letter 'A' (ASCII 65)  -> [A]
row i=2 : letter 'B' (ASCII 66)  -> [B][B]
row i=3 : letter 'C' (ASCII 67)  -> [C][C][C]
row i=4 : letter 'D' (ASCII 68)  -> [D][D][D][D]
row i=5 : letter 'E' (ASCII 69)  -> [E][E][E][E][E]
```

6. **Build it step by step**

Step A — prove that letters are really numbers we can add to:

```c
#include <stdio.h>

int main(void) {
    char letter = 'A';            // 'A' is stored as the number 65
    printf("%c\n", letter);       // %c prints it as the character A
    printf("%c\n", letter + 1);   // 'A' + 1 -> 'B'
    printf("%c\n", letter + 2);   // 'A' + 2 -> 'C'
    return 0;
}
```

```text
A
B
C
```

Step B — pick the right letter per row and repeat it `i` times:

```c
#include <stdio.h>

int main(void) {
    int n = 5;
    for (int i = 1; i <= n; i++) {
        char letter = 'A' + (i - 1);    // row 1 -> 'A', row 2 -> 'B', ...
        for (int j = 1; j <= i; j++) {  // repeat the letter i times
            printf("%c", letter);
        }
        printf("\n");
    }
    return 0;
}
```

```text
A
BB
CCC
DDDD
EEEEE
```

7. **Full program**

```c
#include <stdio.h>

int main(void) {
    int n = 5;  // number of rows (and how far we walk the alphabet)

    // Outer loop picks the row number i (1..n).
    for (int i = 1; i <= n; i++) {
        // Letters are numbers in ASCII, so 'A' + offset jumps along the alphabet.
        // Row 1 -> 'A' + 0, row 2 -> 'A' + 1, etc. We store it in a char box.
        char letter = (char)('A' + (i - 1));

        // Inner loop prints that one letter i times (row i has i letters).
        for (int j = 1; j <= i; j++) {
            printf("%c", letter);   // %c prints the value as a character
        }

        printf("\n");  // end the row
    }

    return 0;
}
```

8. **Dry run** (tracing `n = 5`)

| Step | i | letter ('A' + i-1) | times (i) | Row output |
|------|---|--------------------|-----------|------------|
| 1 | 1 | A | 1 | `A` |
| 2 | 2 | B | 2 | `BB` |
| 3 | 3 | C | 3 | `CCC` |
| 4 | 4 | D | 4 | `DDDD` |
| 5 | 5 | E | 5 | `EEEEE` |

9. **Sample input / output**

```text
A
BB
CCC
DDDD
EEEEE
```

10. **Watch out!** ⚠️
- Using `%d` instead of `%c` would print the ASCII **number** (65, 66...) instead of the letter.
- Forgetting `(i - 1)` and writing `'A' + i` makes row 1 start at `'B'` — off by one.
- If `n` is bigger than 26, you walk past `'Z'` into punctuation symbols; for the alphabet keep `n <= 26`.

11. **Speed (complexity)**
We print one character per spot in the triangle, so the time is **O(n²)**. Memory is just a few boxes, so the space is **O(1)**.

12. **Interview tip** 🎯
Knowing that `'A' + k` gives the (k+1)-th letter is a tiny ASCII trick that impresses interviewers and unlocks many "letter" patterns.

---

### Q36 — Print hollow square pattern

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
Print a square made of stars, but **empty in the middle** — only the border (edges) has stars, the inside is blank spaces. With `n = 5` (a 5×5 square):

```text
*****
*   *
*   *
*   *
*****
```

2. **Real-life analogy** 💡
Think of a **picture frame** 🖼️. The wooden edge all around is solid, but the middle is empty so you can see the photo (or the wall) through it. Only the border is "filled in".

3. **New ideas you'll meet here**
- **2D grid** — thinking of the square as rows and columns, like a chessboard, where `i` is the row and `j` is the column.
- **Nested loop** — outer loop walks the rows, inner loop walks the columns of each row.
- **Border condition** — an `if` test that asks "am I on the very edge?"; the edge is the first/last row or the first/last column.
- **`if` / `else`** — a decision: do one thing when a test is true, another thing when it is false.
- **Logical OR `||`** — means "this OR that"; true if **at least one** side is true.
- **Space character `' '`** — a blank we print to leave the middle empty.

4. **The plan (in human words)**
1. Pick `n`, the side length of the square (5 means a 5×5 grid).
2. For each row `i` from 1 to `n`:
3. For each column `j` from 1 to `n`:
4. Ask: is this cell on the border? It is on the border if it's the first row (`i == 1`), the last row (`i == n`), the first column (`j == 1`), or the last column (`j == n`).
5. If it's on the border, print `*`. Otherwise print a space `' '`.
6. After finishing all columns in a row, print a newline.
7. Repeat for all rows.

5. **Diagram**

```mermaid
flowchart TD
    A["Start, read n"] --> B["i = 1"]
    B --> C{"i &lt;= n ?"}
    C -- no --> L["Done"]
    C -- yes --> D["j = 1"]
    D --> E{"j &lt;= n ?"}
    E -- no --> J["print newline"]
    E -- yes --> F{"on border ?"}
    F -- yes --> G["print star"]
    F -- no --> H["print space"]
    G --> I["j = j + 1"]
    H --> I
    I --> E
    J --> K["i = i + 1"]
    K --> C
```

The grid for `n = 5`, showing which cells are border (`*`) and which are inside (space). Row index `i` is on the left, column index `j` along the top:

```text
       j=1  j=2  j=3  j=4  j=5
i=1 :   *    *    *    *    *
i=2 :   *    .    .    .    *
i=3 :   *    .    .    .    *
i=4 :   *    .    .    .    *
i=5 :   *    *    *    *    *

( '.' marks an inside cell that we actually print as a blank space )
```

6. **Build it step by step**

Step A — first draw a **solid** square so the rows-and-columns idea is clear:

```c
#include <stdio.h>

int main(void) {
    int n = 5;
    for (int i = 1; i <= n; i++) {        // i = row
        for (int j = 1; j <= n; j++) {    // j = column
            printf("*");                  // for now, fill EVERY cell
        }
        printf("\n");
    }
    return 0;
}
```

```text
*****
*****
*****
*****
*****
```

Step B — now add the border test so the middle becomes blank:

```c
#include <stdio.h>

int main(void) {
    int n = 5;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            // A cell is on the border if it is the top/bottom row OR the left/right column.
            if (i == 1 || i == n || j == 1 || j == n) {
                printf("*");
            } else {
                printf(" ");   // inside the frame -> leave it empty
            }
        }
        printf("\n");
    }
    return 0;
}
```

```text
*****
*   *
*   *
*   *
*****
```

7. **Full program**

```c
#include <stdio.h>

int main(void) {
    int n = 5;  // side length: the square is n rows by n columns

    // Outer loop walks the rows (top to bottom).
    for (int i = 1; i <= n; i++) {
        // Inner loop walks the columns of the current row (left to right).
        for (int j = 1; j <= n; j++) {
            // Border = first row, last row, first column, or last column.
            // "||" means OR: if ANY one of these is true, we are on the edge.
            if (i == 1 || i == n || j == 1 || j == n) {
                printf("*");   // edge cell -> draw a star
            } else {
                printf(" ");   // inside cell -> print a blank to keep it hollow
            }
        }
        printf("\n");  // finish this row before the next one
    }

    return 0;
}
```

8. **Dry run** (tracing row by row for `n = 5`)

| Step | i | Border test for the row | Row output |
|------|---|-------------------------|------------|
| 1 | 1 | top row, so every column is border | `*****` |
| 2 | 2 | only j=1 and j=5 are border | `*   *` |
| 3 | 3 | only j=1 and j=5 are border | `*   *` |
| 4 | 4 | only j=1 and j=5 are border | `*   *` |
| 5 | 5 | bottom row, so every column is border | `*****` |

9. **Sample input / output**

```text
*****
*   *
*   *
*   *
*****
```

10. **Watch out!** ⚠️
- Using `&&` (AND) instead of `||` (OR) prints almost nothing — `&&` would need all four to be true at once, which only happens at corners.
- Forgetting the inner `printf(" ")` for the inside makes the spacing collapse, so the stars no longer line up as a square.
- Comparing with `=` instead of `==` is a classic bug; `==` is the **question** "are these equal?", while `=` would **assign** a value.

11. **Speed (complexity)**
We visit every cell of an `n × n` grid exactly once, so the time is **O(n²)**. We only keep a few counters, so the space is **O(1)**.

12. **Interview tip** 🎯
Every hollow pattern is just a solid one plus a single `if` that says "draw the edge, blank the inside" — say that out loud and the interviewer knows you get it.

---

## ✅ Recap
- **Shrinking shapes** come from making the inner count `n - i + 1` instead of `i`.
- The **loop counter can also be the data** you print (numbers 1,2,3...).
- **Letters are numbers** under ASCII, so `'A' + (i - 1)` walks the alphabet, and `%c` prints them.
- **Hollow shapes** are a solid grid plus one `if` using **OR `||`**: draw `*` on the border, blank space inside.
- Almost every pattern is two nested loops (rows × columns) and one small decision — and they all run in **O(n²)** time.

Next: [Day 10](../docs/day10.md) 🚀
