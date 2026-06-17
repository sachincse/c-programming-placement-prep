# Day 20 — Matrices (part 2): multiply, symmetric, sums

Welcome back, friend! 🎉 Yesterday we met matrices — grids of numbers laid out in rows and columns. Today we do the *fun* things with them: multiply two grids together, check if a grid is a perfect mirror of itself, and add up each row and each column. These four problems show up constantly in TCS, Infosys, and Wipro tests, so getting cosy with them today is a big win.

## 🎯 What you'll learn today

- **Matrix multiplication** — the famous "row times column" rule, step by step.
- **Symmetric matrix** — checking if a grid mirrors itself across its diagonal.
- **Row-wise sum** — adding up each row and printing one total per row.
- **Column-wise sum** — adding up each column by sliding straight down.
- Along the way: 2D arrays, row index and column index, nested loops, the triple loop, the main diagonal, running totals (accumulators), and flag variables.

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q77 | Multiply matrices | TCS, Infosys, Wipro | [`src/day20/q77_multiply_matrices.c`](../src/day20/q77_multiply_matrices.c) |
| Q78 | Check symmetric matrix | TCS, Infosys, Wipro | [`src/day20/q78_symmetric_matrix.c`](../src/day20/q78_symmetric_matrix.c) |
| Q79 | Find row-wise sum | TCS, Infosys, Wipro | [`src/day20/q79_row_wise_sum.c`](../src/day20/q79_row_wise_sum.c) |
| Q80 | Find column-wise sum | TCS, Infosys, Wipro | [`src/day20/q80_column_wise_sum.c`](../src/day20/q80_column_wise_sum.c) |

---

### Q77 — Multiply matrices

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
We are given two grids of numbers (two matrices) and we must produce a new grid that is their *product*. To find one box of the answer, you slide across a row of the first grid and down a column of the second grid, multiply the pairs you meet, and add them up.
Example: A `= [[1, 2], [3, 4]]` and B `= [[5, 6], [7, 8]]` → answer `= [[19, 22], [43, 50]]`. (The top-left `19` is `1*5 + 2*7`.)

2. **Real-life analogy** 💡
Think of buying fruit. One row lists *how many* apples and bananas you want; one column lists the *price* of an apple and the *price* of a banana. To get your total bill you do "apples times apple-price plus bananas times banana-price". Matrix multiply is just doing that little bill for every row-and-column pairing.

3. **New ideas you'll meet here**
- **Matrix (2D array)** — a grid of boxes with two addresses: a row number and a column number, like `a[i][j]`.
- **Row index `i`** — which horizontal line you are on (top row is `0`).
- **Column index `j`** — which vertical line you are on (left column is `0`).
- **The multiply rule** — to multiply, the first grid's number of columns must equal the second grid's number of rows.
- **Triple nested loop** — three loops inside each other: pick a result row, pick a result column, then add up the products.
- **Accumulator (running total)** — a variable like `sum` that starts at zero and grows as we add each product.

4. **The plan (in human words)**
   1. Read the size of matrix A (rows `r1`, cols `c1`) and matrix B (rows `r2`, cols `c2`).
   2. If `c1` is not equal to `r2`, we cannot multiply — say so and stop.
   3. Read all the numbers of A, then all the numbers of B.
   4. For each result row `i` (from `0` to `r1-1`):
      - For each result column `j` (from `0` to `c2-1`):
        - Set `sum = 0`.
        - For each `k` from `0` to `c1-1`, add `a[i][k] * b[k][j]` to `sum`.
        - Store `sum` into `result[i][j]`.
   5. Print the result grid row by row.

5. **Diagram**

```mermaid
flowchart TD
    A["Read sizes of A and B"] --> B{"cols of A equal rows of B ?"}
    B -- no --> C["Print cannot multiply and stop"]
    B -- yes --> D["Read all values of A and B"]
    D --> E["i = 0"]
    E --> F{"i &lt; r1 ?"}
    F -- no --> G["Print result grid then stop"]
    F -- yes --> H["j = 0"]
    H --> I{"j &lt; c2 ?"}
    I -- no --> J["i = i + 1"]
    J --> F
    I -- yes --> K["sum = 0, then add a row i k times b k col j for each k"]
    K --> L["result i j = sum, then j = j + 1"]
    L --> I
```

Here is how one answer box is built (row 0 of A times column 0 of B):

```text
        B columns
          col0 col1
        +----+----+
 B row0 |  5 |  6 |
 B row1 |  7 |  8 |
        +----+----+

 A row0 -> [ 1 ][ 2 ]
              |    |
   result[0][0] = 1*5 + 2*7 = 5 + 14 = 19
```

6. **Build it step by step**

First, read the sizes and check the rule.

```c
#include <stdio.h>
#define MAX 10

int main(void)
{
    int r1, c1, r2, c2;
    printf("Enter rows and cols of matrix A: ");
    scanf("%d %d", &r1, &c1);
    printf("Enter rows and cols of matrix B: ");
    scanf("%d %d", &r2, &c2);

    if (c1 != r2) {              /* the all-important rule */
        printf("Cannot multiply: cols of A must equal rows of B.\n");
        return 0;
    }
    /* ... more soon ... */
    return 0;
}
```

For A being 2x2 and B being 2x2, `c1 == r2` (both 2), so we pass the check:

```text
Enter rows and cols of matrix A: 2 2
Enter rows and cols of matrix B: 2 2
(check passes, we continue)
```

Next, read both grids into 2D arrays.

```c
    int a[MAX][MAX], b[MAX][MAX], result[MAX][MAX];

    printf("Enter %d values for matrix A:\n", r1 * c1);
    for (int i = 0; i < r1; i++)
        for (int j = 0; j < c1; j++)
            scanf("%d", &a[i][j]);

    printf("Enter %d values for matrix B:\n", r2 * c2);
    for (int i = 0; i < r2; i++)
        for (int j = 0; j < c2; j++)
            scanf("%d", &b[i][j]);
```

After feeding `1 2 3 4` and `5 6 7 8`:

```text
A = 1 2      B = 5 6
    3 4          7 8
```

Now the heart — the triple loop that fills `result`.

```c
    for (int i = 0; i < r1; i++) {
        for (int j = 0; j < c2; j++) {
            int sum = 0;                 /* fresh total per box */
            for (int k = 0; k < c1; k++)
                sum += a[i][k] * b[k][j];
            result[i][j] = sum;
        }
    }
```

The four boxes fill in like this:

```text
result[0][0] = 1*5 + 2*7 = 19
result[0][1] = 1*6 + 2*8 = 22
result[1][0] = 3*5 + 4*7 = 43
result[1][1] = 3*6 + 4*8 = 50
```

7. **Full program**

> 📂 Also saved as [`src/day20/q77_multiply_matrices.c`](../src/day20/q77_multiply_matrices.c)

```c
/* Day 20 - Q77: Multiply two matrices
 * Companies: TCS, Infosys, Wipro
 */
#include <stdio.h>

#define MAX 10  /* biggest matrix side we allow, keeps arrays safe */

int main(void)
{
    int r1, c1, r2, c2;  /* rows and cols of matrix A and matrix B */

    printf("Enter rows and cols of matrix A: ");
    if (scanf("%d %d", &r1, &c1) != 2) return 0;

    printf("Enter rows and cols of matrix B: ");
    if (scanf("%d %d", &r2, &c2) != 2) return 0;

    /* Guard the sizes so we never go outside our boxes */
    if (r1 <= 0 || c1 <= 0 || r2 <= 0 || c2 <= 0 ||
        r1 > MAX || c1 > MAX || r2 > MAX || c2 > MAX) {
        printf("Sizes must be between 1 and %d.\n", MAX);
        return 0;
    }

    /* The key rule: A's columns must equal B's rows */
    if (c1 != r2) {
        printf("Cannot multiply: cols of A must equal rows of B.\n");
        return 0;
    }

    int a[MAX][MAX], b[MAX][MAX], result[MAX][MAX];

    printf("Enter %d values for matrix A:\n", r1 * c1);
    for (int i = 0; i < r1; i++)
        for (int j = 0; j < c1; j++)
            scanf("%d", &a[i][j]);

    printf("Enter %d values for matrix B:\n", r2 * c2);
    for (int i = 0; i < r2; i++)
        for (int j = 0; j < c2; j++)
            scanf("%d", &b[i][j]);

    /* Multiply: result has r1 rows and c2 columns */
    for (int i = 0; i < r1; i++) {
        for (int j = 0; j < c2; j++) {
            int sum = 0;  /* start the running total at zero */
            for (int k = 0; k < c1; k++)
                sum += a[i][k] * b[k][j];
            result[i][j] = sum;
        }
    }

    printf("Result matrix:\n");
    for (int i = 0; i < r1; i++) {
        for (int j = 0; j < c2; j++)
            printf("%d ", result[i][j]);
        printf("\n");
    }

    return 0;
}
```

8. **Dry run**

Multiplying A `= [[1,2],[3,4]]` by B `= [[5,6],[7,8]]`:

| Step | i | j | k | sum after this step | result so far |
|------|---|---|---|---------------------|---------------|
| 1 | 0 | 0 | 0 | 1*5 = 5 | — |
| 2 | 0 | 0 | 1 | 5 + 2*7 = 19 | result[0][0]=19 |
| 3 | 0 | 1 | 0 | 1*6 = 6 | — |
| 4 | 0 | 1 | 1 | 6 + 2*8 = 22 | result[0][1]=22 |
| 5 | 1 | 0 | 0 | 3*5 = 15 | — |
| 6 | 1 | 0 | 1 | 15 + 4*7 = 43 | result[1][0]=43 |
| 7 | 1 | 1 | 0 | 3*6 = 18 | — |
| 8 | 1 | 1 | 1 | 18 + 4*8 = 50 | result[1][1]=50 |

9. **Sample input / output**

```text
Enter rows and cols of matrix A: 2 2
Enter rows and cols of matrix B: 2 2
Enter 4 values for matrix A:
1 2 3 4
Enter 4 values for matrix B:
5 6 7 8
Result matrix:
19 22
43 50
```

10. **Watch out!** ⚠️
- Forgetting to reset `sum = 0` for every new box — leftover values give wrong answers.
- Mixing up the rule: it is *A's columns* equal *B's rows*, not rows equal rows.
- The answer's size is `r1` by `c2` (rows of A, columns of B) — not the same shape as either input.
- Using `k` to index the wrong grid: it is `a[i][k]` (across A's row) times `b[k][j]` (down B's column).

11. **Speed (complexity)**
We fill `r1 * c2` boxes, and each one costs a walk of `c1` multiplications. So the work is about `r1 * c2 * c1` steps — for a square `n` by `n` matrix that is O(n³), the slowest thing we do this week. Extra space is the result grid, O(n²).

12. **Interview tip** 🎯
State the compatibility rule out loud ("A is m×n, B must be n×p") before coding — interviewers check that you guard it.

---

### Q78 — Check symmetric matrix

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
A matrix is **symmetric** if it stays exactly the same when you flip it across its main diagonal (the line from top-left to bottom-right). We must answer "Symmetric" or "Not symmetric".
Example: `[[1,2,3],[2,5,6],[3,6,9]]` → `Symmetric` because each `m[i][j]` equals `m[j][i]`.

2. **Real-life analogy** 💡
Think of a butterfly. Its left wing is a mirror copy of its right wing. A symmetric matrix is like that butterfly: the diagonal is the body, and the two halves mirror each other.

3. **New ideas you'll meet here**
- **Square matrix** — a grid with the same number of rows and columns (only these can be symmetric).
- **Main diagonal** — the boxes where the row number equals the column number, like `m[0][0]`, `m[1][1]`.
- **Mirror pair** — the box `m[i][j]` and its reflection `m[j][i]`.
- **Flag variable** — a yes/no switch (`symmetric = 1`) that we flip to `0` the moment something breaks.
- **Upper-triangle scan** — to avoid checking every pair twice, we only look above the diagonal (`j` starts at `i+1`).

4. **The plan (in human words)**
   1. Read the size `n` (it must be square, so one number is enough).
   2. Read all `n*n` values into the grid.
   3. Set a flag `symmetric = 1` (assume yes).
   4. For each `i`, and each `j` greater than `i`:
      - If `m[i][j]` is not equal to `m[j][i]`, set `symmetric = 0` and stop checking.
   5. If the flag is still `1`, print "Symmetric"; otherwise print "Not symmetric".

5. **Diagram**

```mermaid
flowchart TD
    A["Read n and the grid"] --> B["symmetric = 1"]
    B --> C["i = 0"]
    C --> D{"i &lt; n and still symmetric ?"}
    D -- no --> H{"symmetric still 1 ?"}
    D -- yes --> E["j = i + 1"]
    E --> F{"j &lt; n ?"}
    F -- no --> G["i = i + 1"]
    G --> D
    F -- yes --> I{"m i j not equal m j i ?"}
    I -- yes --> K["symmetric = 0 and break"]
    I -- no --> L["j = j + 1"]
    L --> F
    K --> H
    H -- yes --> M["Print Symmetric"]
    H -- no --> N["Print Not symmetric"]
```

The mirror pairs (we only check the boxes marked with a star, above the diagonal):

```text
        col0 col1 col2
 row0  [  D ][ *  ][ *  ]
 row1  [    ][  D ][ *  ]
 row2  [    ][    ][  D ]

 D = diagonal box (always equals itself)
 *  = box we compare with its mirror below the diagonal
```

6. **Build it step by step**

Read the size and the grid.

```c
#include <stdio.h>
#define MAX 10

int main(void)
{
    int n;
    printf("Enter size n of the square matrix: ");
    scanf("%d", &n);

    int m[MAX][MAX];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &m[i][j]);
    /* ... checking comes next ... */
    return 0;
}
```

After reading a 3x3 grid `1 2 3 2 5 6 3 6 9`:

```text
m = 1 2 3
    2 5 6
    3 6 9
```

Now the mirror check with a flag.

```c
    int symmetric = 1;                 /* hope for the best */
    for (int i = 0; i < n && symmetric; i++)
        for (int j = i + 1; j < n; j++)
            if (m[i][j] != m[j][i]) {
                symmetric = 0;         /* mirror broke */
                break;
            }
```

For our grid every pair matches (`m[0][1]==m[1][0]==2`, `m[0][2]==m[2][0]==3`, `m[1][2]==m[2][1]==6`), so the flag stays `1`:

```text
symmetric stays 1  ->  output will be "Symmetric"
```

7. **Full program**

> 📂 Also saved as [`src/day20/q78_symmetric_matrix.c`](../src/day20/q78_symmetric_matrix.c)

```c
/* Day 20 - Q78: Check if a square matrix is symmetric
 * Companies: TCS, Infosys, Wipro
 */
#include <stdio.h>

#define MAX 10  /* biggest side we allow */

int main(void)
{
    int n;  /* a symmetric matrix is square, so one size is enough */

    printf("Enter size n of the square matrix: ");
    if (scanf("%d", &n) != 1) return 0;

    if (n <= 0 || n > MAX) {
        printf("Size must be between 1 and %d.\n", MAX);
        return 0;
    }

    int m[MAX][MAX];

    printf("Enter %d values:\n", n * n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &m[i][j]);

    /* Assume symmetric until we find a mismatch (a "flag" idea) */
    int symmetric = 1;

    /* Only check the upper half (j starts at i+1) to avoid double work */
    for (int i = 0; i < n && symmetric; i++)
        for (int j = i + 1; j < n; j++)
            if (m[i][j] != m[j][i]) {
                symmetric = 0;  /* found a mismatch, stop hoping */
                break;
            }

    if (symmetric)
        printf("Symmetric\n");
    else
        printf("Not symmetric\n");

    return 0;
}
```

8. **Dry run**

Checking `[[1,2,3],[2,5,6],[3,6,9]]`:

| Step | i | j | m[i][j] | m[j][i] | equal? | symmetric |
|------|---|---|---------|---------|--------|-----------|
| 1 | 0 | 1 | 2 | 2 | yes | 1 |
| 2 | 0 | 2 | 3 | 3 | yes | 1 |
| 3 | 1 | 2 | 6 | 6 | yes | 1 |
| end | — | — | — | — | — | 1 → Symmetric |

9. **Sample input / output**

```text
Enter size n of the square matrix: 3
Enter 9 values:
1 2 3
2 5 6
3 6 9
Symmetric
```

10. **Watch out!** ⚠️
- Symmetry only makes sense for *square* matrices — guard for equal rows and columns.
- Starting the inner loop at `j = 0` works but checks every pair twice (slower) and even compares the diagonal to itself (always true, wasted work). Start at `j = i + 1`.
- Comparing `m[i][j]` to `m[i][j]` by mistake (a typo) always says "Symmetric" — make sure the second one is `m[j][i]`.

11. **Speed (complexity)**
We look at roughly half the boxes once, so it is about `n*n/2` comparisons → O(n²) time. We use only one extra flag variable, so O(1) extra space.

12. **Interview tip** 🎯
Mention that checking just the upper triangle halves the comparisons and skips the always-true diagonal — small optimisations like this score points.

---

### Q79 — Find row-wise sum

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
For each row of the matrix, add up all its numbers and print one total per row.
Example: `[[1,2,3],[4,5,6]]` → `Sum of row 0 = 6`, `Sum of row 1 = 15`.

2. **Real-life analogy** 💡
Imagine a shopping receipt where each row is one shopper's basket. Row-wise sum is asking "how much did *each shopper* spend?" — you total each person's row separately.

3. **New ideas you'll meet here**
- **Outer loop over rows** — the loop that picks which row we are totalling.
- **Inner loop over columns** — the loop that walks across that one row, box by box.
- **Resetting the accumulator** — setting `sum = 0` again at the start of every new row, so totals do not leak between rows.

4. **The plan (in human words)**
   1. Read the number of rows and columns.
   2. Read all the values into the grid.
   3. For each row `i`:
      - Set `sum = 0`.
      - For each column `j`, add `m[i][j]` to `sum`.
      - Print `sum` as the total of row `i`.

5. **Diagram**

```mermaid
flowchart TD
    A["Read sizes and grid"] --> B["i = 0"]
    B --> C{"i &lt; rows ?"}
    C -- no --> H["Done"]
    C -- yes --> D["sum = 0"]
    D --> E{"j &lt; cols ?"}
    E -- yes --> F["sum = sum + m i j, then j = j + 1"]
    F --> E
    E -- no --> G["Print sum for row i, then i = i + 1"]
    G --> C
```

We add along each horizontal line:

```text
        col0 col1 col2     row total
 row0 [  1 ][ 2 ][ 3 ]  ->   6   (add across ->)
 row1 [  4 ][ 5 ][ 6 ]  ->  15   (add across ->)
```

6. **Build it step by step**

Read sizes and the grid.

```c
#include <stdio.h>
#define MAX 10

int main(void)
{
    int rows, cols;
    printf("Enter rows and cols: ");
    scanf("%d %d", &rows, &cols);

    int m[MAX][MAX];
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            scanf("%d", &m[i][j]);
    /* ... summing next ... */
    return 0;
}
```

After reading a 2x3 grid `1 2 3 4 5 6`:

```text
m = 1 2 3
    4 5 6
```

Now total each row.

```c
    for (int i = 0; i < rows; i++) {
        int sum = 0;                 /* fresh start for each row */
        for (int j = 0; j < cols; j++)
            sum += m[i][j];
        printf("Sum of row %d = %d\n", i, sum);
    }
```

The output builds up:

```text
Sum of row 0 = 6
Sum of row 1 = 15
```

7. **Full program**

> 📂 Also saved as [`src/day20/q79_row_wise_sum.c`](../src/day20/q79_row_wise_sum.c)

```c
/* Day 20 - Q79: Find the sum of each row
 * Companies: TCS, Infosys, Wipro
 */
#include <stdio.h>

#define MAX 10

int main(void)
{
    int rows, cols;

    printf("Enter rows and cols: ");
    if (scanf("%d %d", &rows, &cols) != 2) return 0;

    if (rows <= 0 || cols <= 0 || rows > MAX || cols > MAX) {
        printf("Sizes must be between 1 and %d.\n", MAX);
        return 0;
    }

    int m[MAX][MAX];

    printf("Enter %d values:\n", rows * cols);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            scanf("%d", &m[i][j]);

    /* For each row, start a fresh total and add that row's values */
    for (int i = 0; i < rows; i++) {
        int sum = 0;  /* reset for every new row */
        for (int j = 0; j < cols; j++)
            sum += m[i][j];
        printf("Sum of row %d = %d\n", i, sum);
    }

    return 0;
}
```

8. **Dry run**

Summing `[[1,2,3],[4,5,6]]`:

| Step | i | j | m[i][j] | sum | output |
|------|---|---|---------|-----|--------|
| 1 | 0 | 0 | 1 | 1 | — |
| 2 | 0 | 1 | 2 | 3 | — |
| 3 | 0 | 2 | 3 | 6 | Sum of row 0 = 6 |
| 4 | 1 | 0 | 4 | 4 | — |
| 5 | 1 | 1 | 5 | 9 | — |
| 6 | 1 | 2 | 6 | 15 | Sum of row 1 = 15 |

9. **Sample input / output**

```text
Enter rows and cols: 2 3
Enter 6 values:
1 2 3
4 5 6
Sum of row 0 = 6
Sum of row 1 = 15
```

10. **Watch out!** ⚠️
- Putting `sum = 0` *outside* the row loop — then all rows pile into one giant total.
- Swapping the loop bounds (`rows` vs `cols`) so you walk off the grid.
- Printing the total *inside* the column loop, which prints a partial sum every step.

11. **Speed (complexity)**
We touch every box exactly once, so it is `rows * cols` steps → O(n²) for a square grid, but really just "one visit per element". Extra space is one `sum` variable, O(1).

12. **Interview tip** 🎯
Say "outer loop fixes the row, inner loop scans the columns" — naming the loop roles shows you understand 2D traversal.

---

### Q80 — Find column-wise sum

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
For each column of the matrix, add up all the numbers going straight down and print one total per column.
Example: `[[1,2,3],[4,5,6]]` → `Sum of column 0 = 5`, `Sum of column 1 = 7`, `Sum of column 2 = 9`.

2. **Real-life analogy** 💡
On that same shopping receipt, each column is a *product* (say "milk" in column 0). Column-wise sum asks "how much milk did *everyone together* buy?" — you total each product down the page.

3. **New ideas you'll meet here**
- **Outer loop over columns** — this time `j` (the column) is on the outside, the opposite of row-wise.
- **Inner loop over rows** — `i` slides down the rows to gather one column.
- **Fixed column, moving row** — the small mind-flip: hold the column still and travel downward.

4. **The plan (in human words)**
   1. Read the number of rows and columns.
   2. Read all the values into the grid.
   3. For each column `j`:
      - Set `sum = 0`.
      - For each row `i`, add `m[i][j]` to `sum`.
      - Print `sum` as the total of column `j`.

5. **Diagram**

```mermaid
flowchart TD
    A["Read sizes and grid"] --> B["j = 0"]
    B --> C{"j &lt; cols ?"}
    C -- no --> H["Done"]
    C -- yes --> D["sum = 0"]
    D --> E{"i &lt; rows ?"}
    E -- yes --> F["sum = sum + m i j, then i = i + 1"]
    F --> E
    E -- no --> G["Print sum for column j, then j = j + 1"]
    G --> C
```

We add down each vertical line:

```text
        col0 col1 col2
 row0 [  1 ][ 2 ][ 3 ]
 row1 [  4 ][ 5 ][ 6 ]
        |    |    |
       down down down
 sums:  5    7    9
```

6. **Build it step by step**

Read sizes and the grid (same reading as before).

```c
#include <stdio.h>
#define MAX 10

int main(void)
{
    int rows, cols;
    printf("Enter rows and cols: ");
    scanf("%d %d", &rows, &cols);

    int m[MAX][MAX];
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            scanf("%d", &m[i][j]);
    /* ... column summing next ... */
    return 0;
}
```

After reading a 2x3 grid `1 2 3 4 5 6`:

```text
m = 1 2 3
    4 5 6
```

Now total each column — notice `j` is the outer loop now.

```c
    for (int j = 0; j < cols; j++) {
        int sum = 0;                 /* fresh start for each column */
        for (int i = 0; i < rows; i++)
            sum += m[i][j];          /* slide DOWN the same column */
        printf("Sum of column %d = %d\n", j, sum);
    }
```

The output builds up:

```text
Sum of column 0 = 5
Sum of column 1 = 7
Sum of column 2 = 9
```

7. **Full program**

> 📂 Also saved as [`src/day20/q80_column_wise_sum.c`](../src/day20/q80_column_wise_sum.c)

```c
/* Day 20 - Q80: Find the sum of each column
 * Companies: TCS, Infosys, Wipro
 */
#include <stdio.h>

#define MAX 10

int main(void)
{
    int rows, cols;

    printf("Enter rows and cols: ");
    if (scanf("%d %d", &rows, &cols) != 2) return 0;

    if (rows <= 0 || cols <= 0 || rows > MAX || cols > MAX) {
        printf("Sizes must be between 1 and %d.\n", MAX);
        return 0;
    }

    int m[MAX][MAX];

    printf("Enter %d values:\n", rows * cols);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            scanf("%d", &m[i][j]);

    /* Fix a column j, then slide down every row i to add that column */
    for (int j = 0; j < cols; j++) {
        int sum = 0;  /* reset for every new column */
        for (int i = 0; i < rows; i++)
            sum += m[i][j];
        printf("Sum of column %d = %d\n", j, sum);
    }

    return 0;
}
```

8. **Dry run**

Summing columns of `[[1,2,3],[4,5,6]]`:

| Step | j | i | m[i][j] | sum | output |
|------|---|---|---------|-----|--------|
| 1 | 0 | 0 | 1 | 1 | — |
| 2 | 0 | 1 | 4 | 5 | Sum of column 0 = 5 |
| 3 | 1 | 0 | 2 | 2 | — |
| 4 | 1 | 1 | 5 | 7 | Sum of column 1 = 7 |
| 5 | 2 | 0 | 3 | 3 | — |
| 6 | 2 | 1 | 6 | 9 | Sum of column 2 = 9 |

9. **Sample input / output**

```text
Enter rows and cols: 2 3
Enter 6 values:
1 2 3
4 5 6
Sum of column 0 = 5
Sum of column 1 = 7
Sum of column 2 = 9
```

10. **Watch out!** ⚠️
- This is the mirror of row-wise: the *column* `j` must be the outer loop and the *row* `i` the inner loop.
- Inside the inner loop the index that changes is the row, so it is `m[i][j]` — keep `j` fixed while `i` moves.
- Reset `sum = 0` for each new column, just like with rows.

11. **Speed (complexity)**
Again every box is visited once → `rows * cols` steps, O(n²) for a square grid (really one visit per element). Extra space is one `sum`, O(1).

12. **Interview tip** 🎯
Point out that column-wise sum is row-wise sum with the loops swapped — showing you see the symmetry is exactly what interviewers want.

---

## ✅ Recap

- **Matrix multiply** uses the row-times-column rule with a triple loop; remember A's columns must equal B's rows, and the answer is `r1` by `c2`. It is the heavy one — O(n³).
- **Symmetric check** uses a flag and only scans the upper triangle, comparing each `m[i][j]` with its mirror `m[j][i]` — O(n²).
- **Row-wise sum** keeps the row on the outer loop, resets `sum` per row, and totals across the columns.
- **Column-wise sum** is the same idea with the loops swapped: column on the outside, row sliding down.
- Big idea for the day: in a 2D grid, **whichever index is on the outer loop is the thing you are grouping by** — rows for row sums, columns for column sums. Master that and matrix problems click into place. 💪

Next: [Day 21](../docs/day21.md)
