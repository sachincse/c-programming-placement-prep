# Day 8 — Nested loops & patterns (part 1)

Welcome to Day 8! 🎉 Today we learn how to draw shapes made of stars, numbers, and letters by putting one loop *inside* another loop. This is called **nested loops**, and pattern questions like these show up in almost every fresher interview at TCS, Infosys, Wipro, and many product companies — because they prove you really understand how loops work.

## 🎯 What you'll learn today

- What a **loop** is (a way to repeat an action many times).
- What a **nested loop** is (a loop living inside another loop — like minutes spinning inside hours on a clock).
- How the **outer loop** controls *rows* (lines going down) and the **inner loop** controls *columns* (things going across).
- How to print stars `*`, numbers, and letters in triangle shapes.
- A tiny bit of **ASCII** (the secret number behind every letter on your keyboard).
- How to add a **new line** to move to the next row with `\n` or `printf("\n")`.

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q29 | Print half pyramid pattern (stars) | TCS, Infosys, Wipro | (full code in this doc) |
| Q30 | Print number triangle (1 / 12 / 123 / 1234 / 12345) | TCS, Infosys, Wipro | (full code in this doc) |
| Q31 | Print character triangle (A / AB / ABC / ABCD / ABCDE) | Microsoft, Adobe, Paytm | (full code in this doc) |
| Q32 | Print repeated-number pattern (1 / 22 / 333 / 4444 / 55555) | TCS, Infosys, Wipro | (full code in this doc) |

> 🧠 **The one big idea for today:** A pattern is just *rows* stacked on top of each other. For each row we print some stuff *across*, then we press "Enter" (`\n`) to drop to the next row. Outer loop = rows. Inner loop = what's inside one row. Master this and every pattern becomes easy.

---

### Q29 — Print half pyramid pattern (stars)

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
   We must print a triangle made of star symbols (`*`). Row 1 has 1 star, row 2 has 2 stars, row 3 has 3 stars, and so on, until the last row.
   Example: if the height (number of rows) is `5`, the output is:
   ```text
   *
   * *
   * * *
   * * * *
   * * * * *
   ```

2. **Real-life analogy** 💡
   Think of stacking building blocks. The top floor has 1 block, the floor below has 2 blocks, the next has 3 — each new floor going down gets one more block. That growing staircase is exactly our star pyramid.

3. **New ideas you'll meet here**
   - **Variable** — a labelled box that holds a value, like a box named `n` holding the number 5.
   - **for-loop** — a way to repeat something a fixed number of times (e.g. "do this 5 times").
   - **nested loop** — a loop placed inside another loop; the inside loop runs fully every single time the outside loop takes one step.
   - **outer loop (rows)** — counts which line we are on, top to bottom.
   - **inner loop (columns)** — prints the stars across one single line.
   - **new line `\n`** — a special signal that means "stop here and move to the next line", like pressing Enter.

4. **The plan (in human words)**
   1. Ask the user how many rows they want; store it in a box called `n`.
   2. Start at row 1. Repeat until we have done all `n` rows. (This is the **outer loop**.)
   3. For the row we are on, print stars one by one. (This is the **inner loop**.)
   4. How many stars in this row? Exactly the same as the row number. So row 3 prints 3 stars.
   5. After finishing all the stars in a row, print a new line so the next row starts fresh below.
   6. When all rows are done, stop.

5. **Diagram**

   ```mermaid
   flowchart TD
     A["Start: read n"] --> B["row = 1"]
     B --> C{"row &lt;= n ?"}
     C -- no --> Z["Done"]
     C -- yes --> D["col = 1"]
     D --> E{"col &lt;= row ?"}
     E -- yes --> F["print a star"]
     F --> G["col = col + 1"]
     G --> E
     E -- no --> H["print new line"]
     H --> I["row = row + 1"]
     I --> C
   ```

   Here is how the rows and columns line up for `n = 5`. The number inside each cell is how many stars that row prints:

   ```text
   row 1 -> cols: [1]                 -> *
   row 2 -> cols: [1][2]              -> * *
   row 3 -> cols: [1][2][3]           -> * * *
   row 4 -> cols: [1][2][3][4]        -> * * * *
   row 5 -> cols: [1][2][3][4][5]     -> * * * * *
   ```

6. **Build it step by step**

   **Snippet 1 — just the outer loop (rows).** We print the row number to see that the outer loop walks 1, 2, 3, 4, 5.
   ```c
   int n = 5;                 // number of rows we want
   for (int row = 1; row <= n; row++) {  // outer loop = one step per row
       printf("Row %d\n", row);          // \n drops to the next line
   }
   ```
   Output for this snippet:
   ```text
   Row 1
   Row 2
   Row 3
   Row 4
   Row 5
   ```

   **Snippet 2 — add the inner loop (stars across).** For each row we now print `row` stars.
   ```c
   int n = 5;
   for (int row = 1; row <= n; row++) {       // outer loop = rows
       for (int col = 1; col <= row; col++) { // inner loop = stars in THIS row
           printf("* ");                      // a star and a space so it looks neat
       }
       printf("\n");                          // end the row, go to next line
   }
   ```
   Output for this snippet:
   ```text
   *
   * *
   * * *
   * * * *
   * * * * *
   ```

   **Snippet 3 — let the user choose the height.** We read `n` from the keyboard instead of fixing it at 5.
   ```c
   int n;
   printf("Enter number of rows: ");
   scanf("%d", &n);                           // &n means "store the typed number into box n"
   ```

7. **Full program**

   ```c
   #include <stdio.h>   /* gives us printf and scanf */

   int main(void)
   {
       int n;  /* how many rows the pyramid will have */

       printf("Enter number of rows: ");
       /* %d reads a whole number; &n is the address of box n where we save it */
       if (scanf("%d", &n) != 1) {
           printf("Please enter a valid number.\n");
           return 0;
       }

       /* Outer loop: walk through each row from 1 up to n */
       for (int row = 1; row <= n; row++) {
           /* Inner loop: print as many stars as the current row number */
           for (int col = 1; col <= row; col++) {
               printf("* ");   /* star + space keeps the shape readable */
           }
           printf("\n");       /* finished this row, move down to the next line */
       }

       return 0;
   }
   ```

8. **Dry run** (tracing `n = 3`)

   | Step | row | col | What happens | Output so far |
   |------|-----|-----|--------------|---------------|
   | 1 | 1 | 1 | row<=3 yes; col<=1 yes -> print `* ` | `* ` |
   | 2 | 1 | 2 | col<=1 no -> new line; row becomes 2 | `* `⏎ |
   | 3 | 2 | 1 | print `* ` | `* `⏎`* ` |
   | 4 | 2 | 2 | print `* ` | `* `⏎`* * ` |
   | 5 | 2 | 3 | col<=2 no -> new line; row becomes 3 | `* `⏎`* * `⏎ |
   | 6 | 3 | 1..3 | print three `* ` | ...`* * * ` |
   | 7 | 3 | 4 | col<=3 no -> new line; row becomes 4 | row 3 done |
   | 8 | 4 | - | row<=3 no -> stop | finished |

9. **Sample input / output**

   ```text
   Enter number of rows: 5
   *
   * *
   * * *
   * * * *
   * * * * *
   ```

10. **Watch out!** ⚠️
    - Forgetting `printf("\n")` after the inner loop — then every star lands on one long line.
    - Using `<` instead of `<=` in the loop — you would print one row/star too few.
    - Starting the loop at `0` instead of `1` — then row 1 would have 0 stars (blank). Starting at 1 keeps the counting natural.
    - Forgetting the `&` in `scanf("%d", &n)` — the program cannot save your number without it.

11. **Speed (complexity)**
    We print 1 + 2 + 3 + ... + n stars in total, which is about `n*n/2` stars. So the time grows like the square of n — in plain words, **O(n²)** ("n squared"). We use just a couple of small boxes (`n`, `row`, `col`), so memory is **O(1)** (constant — it does not grow).

12. **Interview tip** 🎯
    Say it out loud: "Outer loop runs once per row, inner loop prints that row." That single sentence shows the interviewer you truly understand nested loops.

---

### Q30 — Print number triangle (1 / 12 / 123 / 1234 / 12345)

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
   Print a triangle where each row counts up starting from 1. Row 1 shows `1`, row 2 shows `1 2`, row 3 shows `1 2 3`, and so on.
   Example for height `5`:
   ```text
   1
   1 2
   1 2 3
   1 2 3 4
   1 2 3 4 5
   ```

2. **Real-life analogy** 💡
   Imagine counting steps as you climb a staircase, and at every higher step you say all the numbers from 1 up to where you are. On step 3 you say "1, 2, 3". That is exactly this pattern.

3. **New ideas you'll meet here**
   - **counter that resets** — the inner loop's count starts back at 1 for every new row (each row counts fresh from 1).
   - **printing the loop variable** — instead of printing a fixed `*`, we print the *number* the inner loop is currently on (`col`).
   - **outer vs inner reminder** — outer loop = which row; inner loop = the numbers across that row.

4. **The plan (in human words)**
   1. Read the height `n`.
   2. Outer loop: for each row from 1 to `n`.
   3. Inner loop: count `col` from 1 up to the current `row`.
   4. Print the value of `col` (not a star!) followed by a space.
   5. After the inner loop, print a new line.
   6. Repeat until all rows are printed.

5. **Diagram**

   ```mermaid
   flowchart TD
     A["Start: read n"] --> B["row = 1"]
     B --> C{"row &lt;= n ?"}
     C -- no --> Z["Done"]
     C -- yes --> D["col = 1"]
     D --> E{"col &lt;= row ?"}
     E -- yes --> F["print the number col"]
     F --> G["col = col + 1"]
     G --> E
     E -- no --> H["print new line"]
     H --> I["row = row + 1"]
     I --> C
   ```

   What each cell prints for `n = 5` (the value equals the column number):

   ```text
   row 1 -> 1
   row 2 -> 1 2
   row 3 -> 1 2 3
   row 4 -> 1 2 3 4
   row 5 -> 1 2 3 4 5
   ```

6. **Build it step by step**

   **Snippet 1 — print the column number instead of a star.** This is the only real change from Q29.
   ```c
   int n = 5;
   for (int row = 1; row <= n; row++) {
       for (int col = 1; col <= row; col++) {
           printf("%d ", col);   /* %d prints the NUMBER held in col */
       }
       printf("\n");
   }
   ```
   Output:
   ```text
   1
   1 2
   1 2 3
   1 2 3 4
   1 2 3 4 5
   ```

   **Snippet 2 — read n from the user.**
   ```c
   int n;
   printf("Enter number of rows: ");
   scanf("%d", &n);
   ```

7. **Full program**

   ```c
   #include <stdio.h>

   int main(void)
   {
       int n;  /* number of rows */

       printf("Enter number of rows: ");
       if (scanf("%d", &n) != 1) {
           printf("Please enter a valid number.\n");
           return 0;
       }

       /* Outer loop picks the row; inner loop counts 1..row */
       for (int row = 1; row <= n; row++) {
           for (int col = 1; col <= row; col++) {
               printf("%d ", col);  /* print the current count, then a space */
           }
           printf("\n");            /* end of this row */
       }

       return 0;
   }
   ```

8. **Dry run** (tracing `n = 3`)

   | Step | row | col | Action | Output so far |
   |------|-----|-----|--------|---------------|
   | 1 | 1 | 1 | print `1 ` | `1 ` |
   | 2 | 1 | 2 | col<=1 no -> new line; row=2 | `1 `⏎ |
   | 3 | 2 | 1 | print `1 ` | ...`1 ` |
   | 4 | 2 | 2 | print `2 ` | ...`1 2 ` |
   | 5 | 2 | 3 | col<=2 no -> new line; row=3 | `1 2 `⏎ |
   | 6 | 3 | 1 | print `1 ` | ...`1 ` |
   | 7 | 3 | 2 | print `2 ` | ...`1 2 ` |
   | 8 | 3 | 3 | print `3 ` | ...`1 2 3 ` |
   | 9 | 3 | 4 | col<=3 no -> new line; row=4 -> stop | done |

9. **Sample input / output**

   ```text
   Enter number of rows: 5
   1
   1 2
   1 2 3
   1 2 3 4
   1 2 3 4 5
   ```

10. **Watch out!** ⚠️
    - Printing `row` instead of `col` by mistake — you would get `1 / 2 2 / 3 3 3` (that is actually Q32, a different pattern!).
    - Using `%c` instead of `%d` — `%c` would try to print a character, giving garbage symbols.
    - Forgetting the space in `"%d "` — the numbers would stick together like `123`.

11. **Speed (complexity)**
    We print about `n*n/2` numbers, so time is **O(n²)**. Memory stays tiny and fixed, so **O(1)**.

12. **Interview tip** 🎯
    Highlight that the inner counter `col` restarts at 1 for every row — that "reset" is what makes each row count fresh from 1.

---

### Q31 — Print character triangle (A / AB / ABC / ABCD / ABCDE)

> Companies: Microsoft, Adobe, Paytm

1. **What is it asking?**
   Print a triangle of capital letters. Row 1 is `A`, row 2 is `A B`, row 3 is `A B C`, and so on, always starting from `A`.
   Example for height `5`:
   ```text
   A
   A B
   A B C
   A B C D
   A B C D E
   ```

2. **Real-life analogy** 💡
   Think of singing the alphabet song, but each line you start again from "A" and stop a little later: "A" ... "A B" ... "A B C". Each new line goes one letter further.

3. **New ideas you'll meet here**
   - **char (character)** — a box that holds a single letter or symbol, like `'A'`. We write letters in single quotes.
   - **ASCII** — every letter secretly has a number behind it. `'A'` is 65, `'B'` is 66, `'C'` is 67, and so on, in order.
   - **letter arithmetic** — because letters are really numbers, `'A' + 0` is `'A'`, `'A' + 1` is `'B'`, `'A' + 2` is `'C'`. We add an offset to `'A'` to reach the letter we want.
   - **%c format** — the printf code that prints a single character (a letter), not a number.

4. **The plan (in human words)**
   1. Read the height `n`.
   2. Outer loop: for each row from 1 to `n`.
   3. Inner loop: let `col` go from 0 up to `row - 1` (we start at 0 so the first letter is `'A' + 0` = `'A'`).
   4. Print the letter `'A' + col` followed by a space.
   5. After the inner loop, print a new line.
   6. Repeat for all rows.

5. **Diagram**

   ```mermaid
   flowchart TD
     A["Start: read n"] --> B["row = 1"]
     B --> C{"row &lt;= n ?"}
     C -- no --> Z["Done"]
     C -- yes --> D["col = 0"]
     D --> E{"col &lt; row ?"}
     E -- yes --> F["print letter A plus col"]
     F --> G["col = col + 1"]
     G --> E
     E -- no --> H["print new line"]
     H --> I["row = row + 1"]
     I --> C
   ```

   The ASCII number behind each letter we print (so you can see letters are just numbers in disguise):

   ```text
   letter : A   B   C   D   E
   ASCII  : 65  66  67  68  69
   col    : 0   1   2   3   4     ('A' + col gives the letter)
   ```

6. **Build it step by step**

   **Snippet 1 — prove that 'A' + 1 is 'B'.** A quick check of letter arithmetic.
   ```c
   char letter = 'A' + 2;     /* 'A' is 65, so 65 + 2 = 67 which is 'C' */
   printf("%c\n", letter);    /* %c prints it as a letter, not as 67 */
   ```
   Output:
   ```text
   C
   ```

   **Snippet 2 — build the triangle.** Inner loop starts at 0 so the first letter is `'A'`.
   ```c
   int n = 5;
   for (int row = 1; row <= n; row++) {
       for (int col = 0; col < row; col++) {   /* 0,1,2,... up to row-1 */
           printf("%c ", 'A' + col);           /* 'A'+0='A', 'A'+1='B', ... */
       }
       printf("\n");
   }
   ```
   Output:
   ```text
   A
   A B
   A B C
   A B C D
   A B C D E
   ```

   **Snippet 3 — read n from the user.**
   ```c
   int n;
   printf("Enter number of rows: ");
   scanf("%d", &n);
   ```

7. **Full program**

   ```c
   #include <stdio.h>

   int main(void)
   {
       int n;  /* number of rows */

       printf("Enter number of rows: ");
       if (scanf("%d", &n) != 1) {
           printf("Please enter a valid number.\n");
           return 0;
       }

       /* Outer loop = rows. Inner loop walks col = 0,1,2,... up to row-1 */
       for (int row = 1; row <= n; row++) {
           for (int col = 0; col < row; col++) {
               /* 'A' + col turns 0->'A', 1->'B', 2->'C', ... using ASCII */
               printf("%c ", (char)('A' + col));
           }
           printf("\n");
       }

       return 0;
   }
   ```

   > Note: we wrote `(char)('A' + col)` to clearly say "treat this as a letter". `%c` would print it as a character anyway, but the cast makes our intent obvious and keeps the compiler quiet.

8. **Dry run** (tracing `n = 3`)

   | Step | row | col | 'A' + col | Letter | Output so far |
   |------|-----|-----|-----------|--------|---------------|
   | 1 | 1 | 0 | 65 | A | `A ` |
   | 2 | 1 | 1 | col<1 no -> new line; row=2 | - | `A `⏎ |
   | 3 | 2 | 0 | 65 | A | ...`A ` |
   | 4 | 2 | 1 | 66 | B | ...`A B ` |
   | 5 | 2 | 2 | col<2 no -> new line; row=3 | - | `A B `⏎ |
   | 6 | 3 | 0 | 65 | A | ...`A ` |
   | 7 | 3 | 1 | 66 | B | ...`A B ` |
   | 8 | 3 | 2 | 67 | C | ...`A B C ` |
   | 9 | 3 | 3 | col<3 no -> new line; row=4 -> stop | - | done |

9. **Sample input / output**

   ```text
   Enter number of rows: 5
   A
   A B
   A B C
   A B C D
   A B C D E
   ```

10. **Watch out!** ⚠️
    - Starting the inner loop at `col = 1` then printing `'A' + col` — your first letter would be `'B'`, not `'A'`. Start at 0, or use `'A' + col - 1`.
    - Using `%d` instead of `%c` — you would see `65 66 67` (the ASCII numbers) instead of `A B C`.
    - Writing `"A"` (double quotes, a string) instead of `'A'` (single quotes, one character) — these are different things in C.
    - Asking for more than 26 rows — after `Z` the letters run past the alphabet into other symbols. For interviews, `n` is usually 5 or fewer.

11. **Speed (complexity)**
    Same triangle shape, so about `n*n/2` letters printed: time is **O(n²)**, memory is **O(1)**.

12. **Interview tip** 🎯
    Drop the line "in C a `char` is just a small integer, so `'A' + 1` equals `'B'`" — interviewers love when you show you understand ASCII.

---

### Q32 — Print repeated-number pattern (1 / 22 / 333 / 4444 / 55555)

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
   Print a triangle where row `k` shows the number `k` repeated `k` times. Row 1 is `1`, row 2 is `2 2`, row 3 is `3 3 3`, and so on.
   Example for height `5`:
   ```text
   1
   2 2
   3 3 3
   4 4 4 4
   5 5 5 5 5
   ```

2. **Real-life analogy** 💡
   Imagine a class lining up by their roll number, and each group must repeat their own roll number as many times as the number itself. Group 3 stands and shouts "3, 3, 3" — three times because they are group 3.

3. **New ideas you'll meet here**
   - **printing the row number, not the column** — the key twist: inside the inner loop we print `row`, the same number every time, instead of the changing `col`.
   - **count vs value** — the inner loop *counts* how many times to print (it goes 1, 2, 3...), but the *value* we print stays fixed at `row`.
   - **outer vs inner reminder** — outer loop decides which number to repeat; inner loop decides how many times to repeat it.

4. **The plan (in human words)**
   1. Read the height `n`.
   2. Outer loop: for each row from 1 to `n`.
   3. Inner loop: count `col` from 1 up to the current `row` (this controls *how many* times we print).
   4. Each time, print `row` (the same number for the whole line), followed by a space.
   5. After the inner loop, print a new line.
   6. Repeat for all rows.

5. **Diagram**

   ```mermaid
   flowchart TD
     A["Start: read n"] --> B["row = 1"]
     B --> C{"row &lt;= n ?"}
     C -- no --> Z["Done"]
     C -- yes --> D["col = 1"]
     D --> E{"col &lt;= row ?"}
     E -- yes --> F["print the number row"]
     F --> G["col = col + 1"]
     G --> E
     E -- no --> H["print new line"]
     H --> I["row = row + 1"]
     I --> C
   ```

   Notice the inner loop counts the columns, but the value printed is always `row`:

   ```text
   row 1 -> print row(=1) one time     -> 1
   row 2 -> print row(=2) two times    -> 2 2
   row 3 -> print row(=3) three times  -> 3 3 3
   row 4 -> print row(=4) four times   -> 4 4 4 4
   row 5 -> print row(=5) five times   -> 5 5 5 5 5
   ```

6. **Build it step by step**

   **Snippet 1 — compare with Q30.** In Q30 we printed `col`. Here we print `row`. That one change creates a totally different pattern.
   ```c
   int n = 5;
   for (int row = 1; row <= n; row++) {
       for (int col = 1; col <= row; col++) {
           printf("%d ", row);   /* print the ROW number, repeated row times */
       }
       printf("\n");
   }
   ```
   Output:
   ```text
   1
   2 2
   3 3 3
   4 4 4 4
   5 5 5 5 5
   ```

   **Snippet 2 — read n from the user.**
   ```c
   int n;
   printf("Enter number of rows: ");
   scanf("%d", &n);
   ```

7. **Full program**

   ```c
   #include <stdio.h>

   int main(void)
   {
       int n;  /* number of rows */

       printf("Enter number of rows: ");
       if (scanf("%d", &n) != 1) {
           printf("Please enter a valid number.\n");
           return 0;
       }

       /* Outer loop = the number to repeat (row).
          Inner loop = how many times to repeat it (also row times). */
       for (int row = 1; row <= n; row++) {
           for (int col = 1; col <= row; col++) {
               printf("%d ", row);  /* always print row; col only counts repeats */
           }
           printf("\n");
       }

       return 0;
   }
   ```

8. **Dry run** (tracing `n = 3`)

   | Step | row | col | Print value (row) | Output so far |
   |------|-----|-----|-------------------|---------------|
   | 1 | 1 | 1 | 1 | `1 ` |
   | 2 | 1 | 2 | col<=1 no -> new line; row=2 | `1 `⏎ |
   | 3 | 2 | 1 | 2 | ...`2 ` |
   | 4 | 2 | 2 | 2 | ...`2 2 ` |
   | 5 | 2 | 3 | col<=2 no -> new line; row=3 | `2 2 `⏎ |
   | 6 | 3 | 1 | 3 | ...`3 ` |
   | 7 | 3 | 2 | 3 | ...`3 3 ` |
   | 8 | 3 | 3 | 3 | ...`3 3 3 ` |
   | 9 | 3 | 4 | col<=3 no -> new line; row=4 -> stop | done |

9. **Sample input / output**

   ```text
   Enter number of rows: 5
   1
   2 2
   3 3 3
   4 4 4 4
   5 5 5 5 5
   ```

10. **Watch out!** ⚠️
    - Printing `col` instead of `row` — that turns it back into Q30's `1 / 1 2 / 1 2 3` pattern. The whole trick is printing `row`.
    - Forgetting the new line — all numbers smear onto one line.
    - Mixing up the loop limits — the inner loop must go up to `row` (not a fixed number) so each line gets the right count.

11. **Speed (complexity)**
    Again about `n*n/2` numbers printed: time **O(n²)**, memory **O(1)**.

12. **Interview tip** 🎯
    Point out the single-word difference from the previous pattern: "Q30 prints `col`, Q32 prints `row` — same loops, different value." Spotting that shows real understanding.

---

## ✅ Recap

- **Nested loops** = a loop inside a loop. The **outer loop** controls rows (lines down); the **inner loop** controls columns (stuff across one line).
- Always print a **new line `\n`** after the inner loop so the next row starts below.
- The shape stays the same; only **what you print** changes:
  - Q29 prints a fixed `*`.
  - Q30 prints the **column** count (`col`) → `1 2 3...`.
  - Q31 prints a **letter** using `'A' + col` and **ASCII**.
  - Q32 prints the **row** number repeated → `2 2`, `3 3 3`.
- All four are **O(n²)** time and **O(1)** space.
- Remember: a `char` is secretly a small integer, which is why `'A' + 1` gives `'B'`.

Next: [Day 9](../docs/day09.md) — we will keep building on nested loops with more patterns. See you there! 🚀
