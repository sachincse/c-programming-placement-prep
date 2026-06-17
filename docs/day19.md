# Day 19 — Matrices (part 1): a grid of numbers

Welcome to Day 19! 🎉 Today we step up from a single row of boxes (an array) to a whole **grid** of boxes — that grid is called a **matrix**. Think of a chessboard or a tic-tac-toe board: numbers arranged in **rows** (lines going across) and **columns** (lines going down). Matrices show up in almost every placement test (TCS, Infosys, Wipro love them), so getting comfy here pays off a lot.

## 🎯 What you'll learn today

- What a **matrix** is: rows and columns of numbers, reached with **two indexes** `[i][j]`.
- The **nested loop** — a loop inside a loop — that visits every box in the grid.
- How to **read** a grid from the user and **print** it neatly.
- Adding and subtracting two matrices box-by-box.
- **Transposing** a matrix (flipping rows into columns).
- Walking the **diagonals** of a square grid and summing them.

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q73 | Add matrices | TCS, Infosys, Wipro | [`src/day19/q73_add_matrices.c`](../src/day19/q73_add_matrices.c) |
| Q74 | Subtract matrices | TCS, Infosys, Wipro | [`src/day19/q74_subtract_matrices.c`](../src/day19/q74_subtract_matrices.c) |
| Q75 | Transpose matrix | TCS, Infosys, Wipro | [`src/day19/q75_transpose_matrix.c`](../src/day19/q75_transpose_matrix.c) |
| Q76 | Find diagonal sum | TCS, Infosys, Wipro | [`src/day19/q76_diagonal_sum.c`](../src/day19/q76_diagonal_sum.c) |

---

### Q73 — Add matrices

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
We have two grids of numbers that are the **same size**. We add them by adding each pair of boxes that sit in the same spot. The answer is a new grid of the same size.
Example: `A = [[1,2],[3,4]]` and `B = [[5,6],[7,8]]` → `Sum = [[6,8],[10,12]]` (because 1+5=6, 2+6=8, and so on).

2. **Real-life analogy** 💡
Imagine two report cards with the same subjects in the same rows. To get total marks, you add the matching cells one by one — math score + math score, science + science. That's matrix addition.

3. **New ideas you'll meet here**
   - **Matrix** — a grid of numbers stored as a 2D array, like `int a[3][3];`.
   - **2D array** — an array of arrays; you reach a box with **two** numbers: a row and a column.
   - **Index `[i][j]`** — `i` is the row number, `j` is the column number; both start at 0.
   - **Nested loop** — a loop inside another loop; the outer one picks the row, the inner one walks across that row's columns.
   - **`#define MAX`** — a fixed top size so our grid never overflows its boxes.
   - **`scanf` with `&a[i][j]`** — reads one number into one box.

4. **The plan (in human words)**
   1. Ask how many rows and columns the grids have.
   2. Make sure the size is sensible (not zero, not bigger than `MAX`).
   3. Read all the numbers of matrix A, one box at a time.
   4. Read all the numbers of matrix B the same way.
   5. For each box `[i][j]`, set `sum[i][j] = a[i][j] + b[i][j]`.
   6. Print the sum grid row by row.

5. **Diagram**

```mermaid
flowchart TD
    A["Read rows and cols"] --> B["Read all of A and all of B"]
    B --> C["i = 0"]
    C --> D{"i &lt; rows ?"}
    D -- no --> H["Print the sum grid"]
    D -- yes --> E["j = 0"]
    E --> F{"j &lt; cols ?"}
    F -- no --> G["i = i + 1"]
    G --> D
    F -- yes --> I["sum at i j = A plus B"]
    I --> J["j = j + 1"]
    J --> F
```

A picture of where each box lives (row index on the left, column index on top):

```text
        col0 col1
row0  [  1 ][  2 ]      A[0][0]=1  A[0][1]=2
row1  [  3 ][  4 ]      A[1][0]=3  A[1][1]=4
```

6. **Build it step by step**

First, read the size and guard it so we never go out of bounds.

```c
#include <stdio.h>
#define MAX 100

int main(void)
{
    int rows, cols;
    printf("Enter rows and columns: ");
    scanf("%d %d", &rows, &cols);
    if (rows <= 0 || cols <= 0 || rows > MAX || cols > MAX) {
        printf("Size must be between 1 and %d.\n", MAX);
        return 0;
    }
    /* ... more soon ... */
    return 0;
}
```

State for input `2 2`:

```text
rows = 2, cols = 2   (size is fine, we continue)
```

Next, read both grids with a nested loop.

```c
int a[MAX][MAX], b[MAX][MAX];
for (int i = 0; i < rows; i++)
    for (int j = 0; j < cols; j++)
        scanf("%d", &a[i][j]);   /* fill A box by box */
for (int i = 0; i < rows; i++)
    for (int j = 0; j < cols; j++)
        scanf("%d", &b[i][j]);   /* fill B box by box */
```

After typing `1 2 3 4` then `5 6 7 8`:

```text
A = 1 2     B = 5 6
    3 4         7 8
```

Finally, add and print.

```c
int sum[MAX][MAX];
for (int i = 0; i < rows; i++)
    for (int j = 0; j < cols; j++)
        sum[i][j] = a[i][j] + b[i][j];
```

```text
sum = 6  8
      10 12
```

7. **Full program**

> 📂 Also saved as [`src/day19/q73_add_matrices.c`](../src/day19/q73_add_matrices.c)

```c
/* Q73 — Add two matrices. */
#include <stdio.h>

#define MAX 100  /* most rows/cols we will ever allow — keeps arrays safe */

int main(void)
{
    int rows, cols;

    /* Read the size of the grid first so we know how many boxes to fill. */
    printf("Enter rows and columns: ");
    if (scanf("%d %d", &rows, &cols) != 2) {
        return 0;  /* bad input — leave quietly */
    }

    /* Guard the bounds so we never write outside the array. */
    if (rows <= 0 || cols <= 0 || rows > MAX || cols > MAX) {
        printf("Size must be between 1 and %d.\n", MAX);
        return 0;
    }

    int a[MAX][MAX];
    int b[MAX][MAX];
    int sum[MAX][MAX];

    /* Fill the first matrix, row by row. */
    printf("Enter matrix A (%d numbers):\n", rows * cols);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            scanf("%d", &a[i][j]);

    /* Fill the second matrix the same way. */
    printf("Enter matrix B (%d numbers):\n", rows * cols);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            scanf("%d", &b[i][j]);

    /* Add matching boxes together. */
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            sum[i][j] = a[i][j] + b[i][j];

    /* Print the answer as a neat grid. */
    printf("Sum:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            printf("%d ", sum[i][j]);
        printf("\n");  /* end of this row */
    }

    return 0;
}
```

8. **Dry run** (matrices A=`[[1,2],[3,4]]`, B=`[[5,6],[7,8]]`)

| Step | i | j | a[i][j] | b[i][j] | sum[i][j] |
|------|---|---|---------|---------|-----------|
| 1 | 0 | 0 | 1 | 5 | 6 |
| 2 | 0 | 1 | 2 | 6 | 8 |
| 3 | 1 | 0 | 3 | 7 | 10 |
| 4 | 1 | 1 | 4 | 8 | 12 |

9. **Sample input / output**

```text
Enter rows and columns: 2 2
Enter matrix A (4 numbers):
1 2 3 4
Enter matrix B (4 numbers):
5 6 7 8
Sum:
6 8 
10 12 
```

10. **Watch out!** ⚠️
    - Both matrices must be the **same size** to add them — there is no "add" if shapes differ.
    - Indexes start at **0**, so a 2x2 grid uses rows 0–1 and cols 0–1, never index 2.
    - Don't forget the inner `printf("\n")` after each row, or the whole grid prints on one line.
    - Read sizes **before** the numbers; reading them after means you don't know how many to read.

11. **Speed (complexity)**
We touch every box exactly once, and there are `rows × cols` boxes, so time is **O(rows × cols)** — in plain words, the work grows with the number of boxes. Extra space is also one grid for the answer, **O(rows × cols)**.

12. **Interview tip** 🎯
Mention that the size check guards against buffer overflow — interviewers notice candidates who think about bad input.

---

### Q74 — Subtract matrices

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
Same as addition, but we **subtract**: `diff[i][j] = A[i][j] - B[i][j]` for every box. The result keeps the same shape.
Example: `A = [[9,8],[7,6]]`, `B = [[1,2],[3,4]]` → `Diff = [[8,6],[4,2]]`.

2. **Real-life analogy** 💡
Two months of expenses laid out in the same table. This month minus last month tells you, cell by cell, how much each spending went up or down. Negative means you spent less.

3. **New ideas you'll meet here**
   - **Subtraction in a grid** — the minus operator `-` applied box by box, exactly like `+` was.
   - **Negative results** — a difference can be below zero; `int` happily stores negatives.
   - (Re-using from Q73: **2D array**, **nested loop**, **index `[i][j]`** — same tools, new operation.)

4. **The plan (in human words)**
   1. Read rows and columns; guard the size.
   2. Read matrix A box by box.
   3. Read matrix B box by box.
   4. For each box, compute `diff[i][j] = a[i][j] - b[i][j]`.
   5. Print the difference grid.

5. **Diagram**

```mermaid
flowchart TD
    A["Read size, then A and B"] --> B["i = 0"]
    B --> C{"i &lt; rows ?"}
    C -- no --> G["Print the difference grid"]
    C -- yes --> D["j = 0"]
    D --> E{"j &lt; cols ?"}
    E -- no --> F["i = i + 1"]
    F --> C
    E -- yes --> H["diff at i j = A minus B"]
    H --> I["j = j + 1"]
    I --> E
```

```text
   A           B          diff = A - B
 9  8        1  2          8  6
 7  6        3  4          4  2
```

6. **Build it step by step**

The reading part is identical to Q73, so here's the new heart of it.

```c
int diff[MAX][MAX];
for (int i = 0; i < rows; i++)
    for (int j = 0; j < cols; j++)
        diff[i][j] = a[i][j] - b[i][j];  /* minus instead of plus */
```

With A=`[[9,8],[7,6]]`, B=`[[1,2],[3,4]]`:

```text
diff = 8 6
       4 2
```

And the print loop, same neat grid:

```c
printf("Difference (A - B):\n");
for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++)
        printf("%d ", diff[i][j]);
    printf("\n");
}
```

```text
Difference (A - B):
8 6 
4 2 
```

7. **Full program**

> 📂 Also saved as [`src/day19/q74_subtract_matrices.c`](../src/day19/q74_subtract_matrices.c)

```c
/* Q74 — Subtract two matrices. */
#include <stdio.h>

#define MAX 100  /* biggest grid we allow */

int main(void)
{
    int rows, cols;

    printf("Enter rows and columns: ");
    if (scanf("%d %d", &rows, &cols) != 2) {
        return 0;
    }

    if (rows <= 0 || cols <= 0 || rows > MAX || cols > MAX) {
        printf("Size must be between 1 and %d.\n", MAX);
        return 0;
    }

    int a[MAX][MAX];
    int b[MAX][MAX];
    int diff[MAX][MAX];

    printf("Enter matrix A (%d numbers):\n", rows * cols);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            scanf("%d", &a[i][j]);

    printf("Enter matrix B (%d numbers):\n", rows * cols);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            scanf("%d", &b[i][j]);

    /* Subtract matching boxes: A minus B. */
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            diff[i][j] = a[i][j] - b[i][j];

    printf("Difference (A - B):\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            printf("%d ", diff[i][j]);
        printf("\n");
    }

    return 0;
}
```

8. **Dry run** (A=`[[9,8],[7,6]]`, B=`[[1,2],[3,4]]`)

| Step | i | j | a[i][j] | b[i][j] | diff[i][j] |
|------|---|---|---------|---------|------------|
| 1 | 0 | 0 | 9 | 1 | 8 |
| 2 | 0 | 1 | 8 | 2 | 6 |
| 3 | 1 | 0 | 7 | 3 | 4 |
| 4 | 1 | 1 | 6 | 4 | 2 |

9. **Sample input / output**

```text
Enter rows and columns: 2 2
Enter matrix A (4 numbers):
9 8 7 6
Enter matrix B (4 numbers):
1 2 3 4
Difference (A - B):
8 6 
4 2 
```

10. **Watch out!** ⚠️
    - Order matters: `A - B` is not the same as `B - A`. Subtract in the direction the question asks.
    - Results can be **negative** — that's correct, not a bug.
    - As with addition, both grids must share the same size.
    - Keep the row newline; otherwise negative numbers run together and look confusing.

11. **Speed (complexity)**
One visit per box, `rows × cols` boxes → **O(rows × cols)** time, **O(rows × cols)** space for the result grid. Plain words: as fast as reading the grid once.

12. **Interview tip** 🎯
If they ask "addition or subtraction, which is harder?" — answer honestly: they are the same shape of code, only the operator changes.

---

### Q75 — Transpose matrix

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
**Transpose** means flip the grid so rows become columns. The box at row `i`, column `j` moves to row `j`, column `i`. A `2×3` grid turns into a `3×2` grid.
Example: `A = [[1,2,3],[4,5,6]]` → `Transpose = [[1,4],[2,5],[3,6]]`.

2. **Real-life analogy** 💡
Picture a spreadsheet where names are across the top and months down the side. Transposing tips it on its side — now months are across the top and names down the side. Same data, rotated view.

3. **New ideas you'll meet here**
   - **Transpose** — swapping the roles of rows and columns; row `i` of A becomes column `i` of the answer.
   - **Swapping indexes** — we write `t[j][i] = a[i][j]`; notice `i` and `j` trade places.
   - **Different output shape** — the answer has `cols` rows and `rows` columns, so its print loops use them in reverse.

4. **The plan (in human words)**
   1. Read rows and columns; guard the size.
   2. Read the matrix box by box.
   3. For each box `a[i][j]`, copy it to `t[j][i]` (indexes flipped).
   4. Print `t` using `cols` as its row count and `rows` as its column count.

5. **Diagram**

```mermaid
flowchart TD
    A["Read size and matrix A"] --> B["i = 0"]
    B --> C{"i &lt; rows ?"}
    C -- no --> G["Print T with cols rows and rows cols"]
    C -- yes --> D["j = 0"]
    D --> E{"j &lt; cols ?"}
    E -- no --> F["i = i + 1"]
    F --> C
    E -- yes --> H["T at j i = A at i j"]
    H --> I["j = j + 1"]
    I --> E
```

```text
A is 2 rows x 3 cols          T is 3 rows x 2 cols
       col0 col1 col2                 col0 col1
row0 [ 1 ][ 2 ][ 3 ]          row0  [ 1 ][ 4 ]
row1 [ 4 ][ 5 ][ 6 ]          row1  [ 2 ][ 5 ]
                              row2  [ 3 ][ 6 ]
```

6. **Build it step by step**

Read the grid (same pattern as before):

```c
int a[MAX][MAX];
for (int i = 0; i < rows; i++)
    for (int j = 0; j < cols; j++)
        scanf("%d", &a[i][j]);
```

```text
A = 1 2 3
    4 5 6
```

Now the flip — the key line is the swapped indexes:

```c
int t[MAX][MAX];
for (int i = 0; i < rows; i++)
    for (int j = 0; j < cols; j++)
        t[j][i] = a[i][j];   /* i and j trade places */
```

```text
t = 1 4
    2 5
    3 6
```

Print using the new shape (cols rows, rows columns):

```c
for (int i = 0; i < cols; i++) {
    for (int j = 0; j < rows; j++)
        printf("%d ", t[i][j]);
    printf("\n");
}
```

```text
Transpose:
1 4 
2 5 
3 6 
```

7. **Full program**

> 📂 Also saved as [`src/day19/q75_transpose_matrix.c`](../src/day19/q75_transpose_matrix.c)

```c
/* Q75 — Transpose a matrix. */
#include <stdio.h>

#define MAX 100  /* biggest grid we allow */

int main(void)
{
    int rows, cols;

    printf("Enter rows and columns: ");
    if (scanf("%d %d", &rows, &cols) != 2) {
        return 0;
    }

    if (rows <= 0 || cols <= 0 || rows > MAX || cols > MAX) {
        printf("Size must be between 1 and %d.\n", MAX);
        return 0;
    }

    int a[MAX][MAX];
    int t[MAX][MAX];

    printf("Enter matrix (%d numbers):\n", rows * cols);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            scanf("%d", &a[i][j]);

    /* Flip: send a[i][j] to t[j][i]. */
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            t[j][i] = a[i][j];

    /* The transpose has cols rows and rows columns. */
    printf("Transpose:\n");
    for (int i = 0; i < cols; i++) {
        for (int j = 0; j < rows; j++)
            printf("%d ", t[i][j]);
        printf("\n");
    }

    return 0;
}
```

8. **Dry run** (A=`[[1,2,3],[4,5,6]]`)

| Step | i | j | reads a[i][j] | writes t[j][i] |
|------|---|---|---------------|----------------|
| 1 | 0 | 0 | 1 | t[0][0] = 1 |
| 2 | 0 | 1 | 2 | t[1][0] = 2 |
| 3 | 0 | 2 | 3 | t[2][0] = 3 |
| 4 | 1 | 0 | 4 | t[0][1] = 4 |
| 5 | 1 | 1 | 5 | t[1][1] = 5 |
| 6 | 1 | 2 | 6 | t[2][1] = 6 |

9. **Sample input / output**

```text
Enter rows and columns: 2 3
Enter matrix (6 numbers):
1 2 3 4 5 6
Transpose:
1 4 
2 5 
3 6 
```

10. **Watch out!** ⚠️
    - The output shape is **flipped**: a `2×3` matrix becomes `3×2`. Loop using `cols` then `rows` when printing.
    - Don't try to transpose "in place" by swapping inside the same array unless it's a square grid — using a separate `t` array is the safe beginner way.
    - Remember the swap is `t[j][i] = a[i][j]`, not `t[i][j] = a[i][j]` (that would just copy).

11. **Speed (complexity)**
Each box is copied once → **O(rows × cols)** time. We use a second grid for the answer → **O(rows × cols)** space. Plain words: one pass over the grid, nice and quick.

12. **Interview tip** 🎯
Note that for a **square** matrix you can transpose in place by swapping `a[i][j]` and `a[j][i]` only when `j > i` — a classic follow-up that saves memory.

---

### Q76 — Find diagonal sum

> Companies: TCS, Infosys, Wipro

1. **What is it asking?**
For a **square** matrix (same rows and columns), add up the two diagonals. The **main diagonal** runs top-left to bottom-right (boxes where row == col). The **anti-diagonal** runs top-right to bottom-left (boxes where row + col == n − 1). If `n` is odd, the center box sits on both, so we count it only once.
Example: `[[1,2,3],[4,5,6],[7,8,9]]` → main = 1+5+9 = 15, anti = 3+5+7 = 15, total = 15+15−5 = 25.

2. **Real-life analogy** 💡
On a tic-tac-toe board, the two diagonal winning lines are exactly these diagonals. We're just adding the numbers sitting on those two lines.

3. **New ideas you'll meet here**
   - **Square matrix** — a grid where rows and columns are equal, so we only read one size `n`.
   - **Main diagonal** — boxes where the row number equals the column number: `a[i][i]`.
   - **Anti-diagonal** — boxes where row + col equals `n - 1`: `a[i][n-1-i]`.
   - **Single loop over a grid** — one `i` is enough to walk a diagonal (no nested loop needed for the sum).
   - **`long` type** — a bigger whole-number box, used so a large total doesn't overflow.
   - **modulo `% 2`** — the remainder after dividing by 2; `n % 2 == 1` tells us `n` is odd.

4. **The plan (in human words)**
   1. Read the size `n`; guard it.
   2. Read the `n × n` matrix box by box.
   3. Walk `i` from 0 to n−1, adding `a[i][i]` to the main sum and `a[i][n-1-i]` to the anti sum.
   4. Add the two diagonal sums to get the total.
   5. If `n` is odd, subtract the center box `a[n/2][n/2]` once (it was counted twice).
   6. Print the three results.

5. **Diagram**

```mermaid
flowchart TD
    A["Read n and the n by n matrix"] --> B["main = 0, anti = 0, i = 0"]
    B --> C{"i &lt; n ?"}
    C -- yes --> D["main = main plus a at i i"]
    D --> E["anti = anti plus a at i, n minus 1 minus i"]
    E --> F["i = i + 1"]
    F --> C
    C -- no --> G["total = main plus anti"]
    G --> H{"n is odd ?"}
    H -- yes --> I["total = total minus center box"]
    H -- no --> J["keep total"]
    I --> K["Print main, anti, total"]
    J --> K
```

```text
n = 3 grid          \\ = main diagonal     / = anti-diagonal
  \\ . /            a[0][0] a[1][1] a[2][2]  -> main (1,5,9)
  . X .             a[0][2] a[1][1] a[2][0]  -> anti (3,5,7)
  / . \\            X is a[1][1], the shared center
```

6. **Build it step by step**

Read the size and the square grid:

```c
int n;
scanf("%d", &n);
int a[MAX][MAX];
for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++)
        scanf("%d", &a[i][j]);
```

```text
a = 1 2 3
    4 5 6
    7 8 9      (n = 3)
```

Walk both diagonals in one loop:

```c
long main_diag = 0, anti_diag = 0;
for (int i = 0; i < n; i++) {
    main_diag += a[i][i];          /* 1, then 5, then 9 */
    anti_diag += a[i][n - 1 - i];  /* 3, then 5, then 7 */
}
```

```text
main_diag = 1 + 5 + 9 = 15
anti_diag = 3 + 5 + 7 = 15
```

Combine, fixing the double-counted center for odd `n`:

```c
long total = main_diag + anti_diag;   /* 30 so far */
if (n % 2 == 1) {
    int mid = n / 2;                  /* mid = 1 */
    total -= a[mid][mid];             /* remove the 5 counted twice */
}
```

```text
total = 30 - 5 = 25
```

7. **Full program**

> 📂 Also saved as [`src/day19/q76_diagonal_sum.c`](../src/day19/q76_diagonal_sum.c)

```c
/* Q76 — Diagonal sum of a square matrix. */
#include <stdio.h>

#define MAX 100  /* biggest grid we allow */

int main(void)
{
    int n;

    /* A square matrix has the same number of rows and columns. */
    printf("Enter size n (square matrix): ");
    if (scanf("%d", &n) != 1) {
        return 0;
    }

    if (n <= 0 || n > MAX) {
        printf("Size must be between 1 and %d.\n", MAX);
        return 0;
    }

    int a[MAX][MAX];

    printf("Enter matrix (%d numbers):\n", n * n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &a[i][j]);

    long main_diag = 0;  /* long keeps room for big totals */
    long anti_diag = 0;

    for (int i = 0; i < n; i++) {
        main_diag += a[i][i];          /* row == col */
        anti_diag += a[i][n - 1 - i];  /* row + col == n - 1 */
    }

    long total = main_diag + anti_diag;

    /* If n is odd the center box sits on BOTH diagonals, so remove it once. */
    if (n % 2 == 1) {
        int mid = n / 2;
        total -= a[mid][mid];
    }

    printf("Main diagonal sum: %ld\n", main_diag);
    printf("Anti-diagonal sum: %ld\n", anti_diag);
    printf("Total diagonal sum: %ld\n", total);

    return 0;
}
```

8. **Dry run** (`[[1,2,3],[4,5,6],[7,8,9]]`, n = 3)

| Step | i | a[i][i] | main_diag | a[i][n-1-i] | anti_diag |
|------|---|---------|-----------|-------------|-----------|
| 1 | 0 | 1 | 1 | 3 | 3 |
| 2 | 1 | 5 | 6 | 5 | 8 |
| 3 | 2 | 9 | 15 | 7 | 15 |
| fix | — | — | — | center 5 removed | total = 25 |

9. **Sample input / output**

```text
Enter size n (square matrix): 3
Enter matrix (9 numbers):
1 2 3 4 5 6 7 8 9
Main diagonal sum: 15
Anti-diagonal sum: 15
Total diagonal sum: 25
```

10. **Watch out!** ⚠️
    - The matrix must be **square**; a non-square grid has no clean two diagonals.
    - For **odd** `n`, the center is shared — subtract it once or your total is too big by that center value.
    - For **even** `n` the diagonals never overlap, so do **not** subtract anything.
    - The anti-diagonal index is `n - 1 - i`, not `n - i`; off-by-one here is a very common bug.

11. **Speed (complexity)**
Reading the grid is `n × n` work, but the diagonal sum itself is a single loop of `n` steps → **O(n)** for the summing (plus O(n²) to read the grid). Extra space is just a few totals → **O(1)**. Plain words: once the grid is in, finding the diagonals is super fast.

12. **Interview tip** 🎯
Always state the odd-vs-even rule out loud — "subtract the center only when n is odd" — it's the exact detail interviewers are checking for.

---

## ✅ Recap

- A **matrix** is a grid of numbers reached with two indexes, `a[i][j]` — `i` for the row, `j` for the column.
- A **nested loop** (loop inside a loop) is the standard way to visit every box: outer picks the row, inner walks the columns.
- **Add** and **subtract** work box-by-box on same-sized grids — same code shape, just `+` or `-`.
- **Transpose** flips rows into columns with the swapped assignment `t[j][i] = a[i][j]`, and the answer's shape flips too.
- **Diagonal sum** walks `a[i][i]` and `a[i][n-1-i]` in one loop, and removes the shared center once when `n` is odd.
- Big idea for the day: master the **two-index, nested-loop** pattern and matrices stop being scary. 💪

Next: [Day 20](../docs/day20.md)
