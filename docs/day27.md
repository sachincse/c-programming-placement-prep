# Day 27 — Mini apps (part 2): records with structs & arrays

Welcome to Day 27! 🎉 Today we build four tiny "real" programs that companies love to ask: a student record system, an employee system, a salary system, and a marksheet maker. The big new idea is the **struct** — a way to keep all the facts about one person (their number, name, and marks) together in one tidy box, and then keep many boxes on a shelf (an array). This is exactly the kind of "build me a small system" question that shows up in TCS, Accenture, and Cognizant interviews.

## 🎯 What you'll learn today

- **struct** — a custom box that holds several different pieces of info together.
- **array of structs** — a shelf holding many such boxes (one per person).
- **dot operator `.`** — how you reach inside a box to read or change one field.
- **reading text safely** with `%49s` so a long name can't overflow the box.
- **search a list** to find one record by its id.
- **simple money math** (allowances, tax, totals) across a list.
- **grading logic** with `if / else if` bands and a final letter grade.

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q105 | Student record management system | TCS, Accenture, Cognizant | [`src/day27/q105_student_record_system.c`](../src/day27/q105_student_record_system.c) |
| Q106 | Employee management system | TCS, Accenture, Cognizant | [`src/day27/q106_employee_management.c`](../src/day27/q106_employee_management.c) |
| Q107 | Salary management system | TCS, Accenture, Cognizant | [`src/day27/q107_salary_management.c`](../src/day27/q107_salary_management.c) |
| Q108 | Marksheet generation system | TCS, Accenture, Cognizant | [`src/day27/q108_marksheet_generation.c`](../src/day27/q108_marksheet_generation.c) |

---

### Q105 — Student record management system

> Companies: TCS, Accenture, Cognizant

1. **What is it asking?** — Store several students (each with a roll number, name, and marks), print them all back, and tell who the topper is. Example: input 2 students `(1, Asha, 90)` and `(2, Ben, 85)` → output lists both and says **Topper: Asha**.

2. **Real-life analogy** 💡 — Think of a school drawer with one labelled folder per student. Each folder holds the student's roll slip, name tag, and report card all clipped together. The drawer is the array; each folder is a struct.

3. **New ideas you'll meet here**
   - **struct** — a custom box that holds a number, some text, and a decimal all together as one student.
   - **array of structs** — many student boxes lined up on a shelf, reached by an index like `list[0]`.
   - **dot operator `.`** — `list[i].marks` means "the marks field inside box number i".
   - **`%49s`** — read a word but stop at 49 letters so the name never spills out of its box.
   - **find-the-max loop** — keep a "best so far" pointer and update it when you see something bigger.

4. **The plan (in human words)**
   1. Ask how many students `n` (and check it is sensible).
   2. Loop `n` times; for each, read roll, name, marks into a box on the shelf.
   3. Loop again to print every box as a table.
   4. Walk the shelf once more, remembering the index with the highest marks.
   5. Print the topper.

5. **Diagram**

```mermaid
flowchart TD
    A["Start"] --> B["read n"]
    B --> C["i = 0"]
    C --> D{"i &lt; n ?"}
    D -- yes --> E["read roll, name, marks into list at i"]
    E --> F["i = i + 1"]
    F --> D
    D -- no --> G["print all records"]
    G --> H["top = 0, scan for max marks"]
    H --> I["print topper"]
    I --> J["End"]
```

The shelf of student boxes looks like this:

```text
index:    [0]            [1]
        +---------+    +---------+
roll    |   1     |    |   2     |
name    | "Asha"  |    | "Ben"   |
marks   |  90.0   |    |  85.0   |
        +---------+    +---------+
                ^ list[0].marks is 90.0
```

6. **Build it step by step**

First, define the box shape and read the count:

```c
#include <stdio.h>
#define MAX 100

struct Student {
    int  roll;
    char name[50];
    float marks;
};

int main(void) {
    struct Student list[MAX];
    int n;
    printf("How many students? ");
    scanf("%d", &n);
    return 0;
}
```

If the user types `2`, then `n` is now `2`. State:

```text
n = 2   (shelf 'list' is ready but empty)
```

Now fill each box:

```c
    for (int i = 0; i < n; i++) {
        scanf("%d", &list[i].roll);
        scanf("%49s", list[i].name);
        scanf("%f", &list[i].marks);
    }
```

After typing `1 Asha 90` and `2 Ben 85`:

```text
list[0] = {1, "Asha", 90.0}
list[1] = {2, "Ben",  85.0}
```

Finally, find the topper:

```c
    int top = 0;
    for (int i = 1; i < n; i++) {
        if (list[i].marks > list[top].marks) {
            top = i;
        }
    }
    printf("Topper: %s\n", list[top].name);
```

Output for our example:

```text
Topper: Asha
```

7. **Full program**

> 📂 Also saved as [`src/day27/q105_student_record_system.c`](../src/day27/q105_student_record_system.c)

```c
#include <stdio.h>   /* for printf and scanf */

#define MAX 100      /* most students we will ever store (array safety net) */

/* A "struct" is our custom box shape for one student. */
struct Student {
    int  roll;        /* roll number, e.g. 1 */
    char name[50];    /* name as text, up to 49 letters + a hidden end mark */
    float marks;      /* marks like 87.5 */
};

int main(void) {
    struct Student list[MAX]; /* an array = a shelf holding many student boxes */
    int n;                    /* how many students the user wants to enter */

    printf("How many students? ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid count.\n");
        return 0; /* stop politely if the number is silly */
    }

    /* Fill each box on the shelf, one student at a time. */
    for (int i = 0; i < n; i++) {
        printf("Student %d roll: ", i + 1);
        scanf("%d", &list[i].roll);
        printf("Student %d name: ", i + 1);
        scanf("%49s", list[i].name);   /* %49s stops before overflowing name[50] */
        printf("Student %d marks: ", i + 1);
        scanf("%f", &list[i].marks);
    }

    /* Print every stored student back as a neat table. */
    printf("\n--- Student Records ---\n");
    printf("Roll  Name                 Marks\n");
    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s %.2f\n", list[i].roll, list[i].name, list[i].marks);
    }

    /* Find the topper by walking the shelf and remembering the best so far. */
    int top = 0; /* index of the highest-marks student found so far */
    for (int i = 1; i < n; i++) {
        if (list[i].marks > list[top].marks) {
            top = i;
        }
    }
    printf("\nTopper: %s (Roll %d) with %.2f marks\n",
           list[top].name, list[top].roll, list[top].marks);

    return 0;
}
```

8. **Dry run** (two students: Asha 90, Ben 85)

| Step | i | list state | top | output |
|------|---|------------|-----|--------|
| read n | - | empty | - | n = 2 |
| fill 0 | 0 | {1,Asha,90} | - | - |
| fill 1 | 1 | both filled | - | - |
| print | - | - | - | table of 2 rows |
| max init | - | - | 0 | - |
| compare i=1 | 1 | 85 &gt; 90? no | 0 | - |
| done | - | - | 0 | Topper: Asha |

9. **Sample input / output**

```text
How many students? 2
Student 1 roll: 1
Student 1 name: Asha
Student 1 marks: 90
Student 2 roll: 2
Student 2 name: Ben
Student 2 marks: 85

--- Student Records ---
Roll  Name                 Marks
1     Asha                 90.00
2     Ben                  85.00

Topper: Asha (Roll 1) with 90.00 marks
```

10. **Watch out!** ⚠️
    - Use `&list[i].roll` (with the `&`) for `scanf` of numbers, but `list[i].name` (no `&`) for the string — an array name already points to itself.
    - Use `%f` for `float`, not `%d`. Wrong specifier prints garbage.
    - Always check `n` is between 1 and `MAX` before using `list[i]`, or you write outside the shelf.

11. **Speed (complexity)** — We read each student once and scan the shelf a couple of times. That is "look at each box a fixed number of times", so it is fast — **O(n)** time. We reserve space for `MAX` students up front — **O(MAX)** space.

12. **Interview tip** 🎯 — Say out loud: "I model one record as a `struct` and many as an array of structs; the topper is a single max-scan." That phrase signals you understand records.

---

### Q106 — Employee management system

> Companies: TCS, Accenture, Cognizant

1. **What is it asking?** — Store employees (id, name, salary), print them, then **search** for one by id and show their salary. Example: data `(101, Sam, 50000)`, `(102, Liz, 60000)`; search id `102` → output **Liz earns 60000**.

2. **Real-life analogy** 💡 — Like a phone contacts list: you scroll the list to see everyone, but when you want one person you type their name and the phone jumps straight to them.

3. **New ideas you'll meet here**
   - **struct (reused)** — one box per employee holding id, name, salary together.
   - **linear search** — walk the list from the front asking "is this the one?" until you find it.
   - **a "found" flag** — start at `-1` meaning "not found", and store the index when we hit a match.
   - **`break`** — jump out of the loop the moment we find the match, so we stop early.

4. **The plan (in human words)**
   1. Read how many employees, then read each one's id, name, salary.
   2. Print the whole list.
   3. Ask which id to find.
   4. Walk the list; if an id matches, remember where and `break`.
   5. Print the result, or a "not found" message.

5. **Diagram**

```mermaid
flowchart TD
    A["Start"] --> B["read n and all employees"]
    B --> C["print list"]
    C --> D["read wanted id"]
    D --> E["found = minus 1, i = 0"]
    E --> F{"i &lt; n ?"}
    F -- yes --> G{"staff at i id equals wanted ?"}
    G -- yes --> H["found = i, break"]
    G -- no --> I["i = i + 1"]
    I --> F
    F -- no --> J{"found equals minus 1 ?"}
    H --> J
    J -- yes --> K["print not found"]
    J -- no --> L["print employee"]
    K --> M["End"]
    L --> M
```

The list and the search target:

```text
index:   [0]              [1]
       +-----------+    +-----------+
id     |  101      |    |  102      |  <- searching for id 102
name   | "Sam"     |    | "Liz"     |
salary |  50000    |    |  60000    |
       +-----------+    +-----------+
                              ^ match at index 1
```

6. **Build it step by step**

Define the box and read the list:

```c
#include <stdio.h>
#define MAX 100

struct Employee {
    int   id;
    char  name[50];
    float salary;
};

int main(void) {
    struct Employee staff[MAX];
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &staff[i].id);
        scanf("%49s", staff[i].name);
        scanf("%f", &staff[i].salary);
    }
    return 0;
}
```

After entering two employees:

```text
staff[0] = {101, "Sam", 50000}
staff[1] = {102, "Liz", 60000}
```

Now the search:

```c
    int wanted, found = -1;
    scanf("%d", &wanted);
    for (int i = 0; i < n; i++) {
        if (staff[i].id == wanted) {
            found = i;
            break;
        }
    }
```

Searching for `102`:

```text
i=0: 101 == 102? no
i=1: 102 == 102? YES -> found = 1, break
```

7. **Full program**

> 📂 Also saved as [`src/day27/q106_employee_management.c`](../src/day27/q106_employee_management.c)

```c
#include <stdio.h>   /* printf, scanf */

#define MAX 100      /* biggest list we allow */

/* One employee = one labelled box. */
struct Employee {
    int   id;        /* employee id, e.g. 101 */
    char  name[50];  /* name text */
    float salary;    /* monthly salary, e.g. 45000.00 */
};

int main(void) {
    struct Employee staff[MAX]; /* shelf of employee boxes */
    int n;                      /* how many employees */

    printf("How many employees? ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid count.\n");
        return 0;
    }

    /* Read each employee's details into the shelf. */
    for (int i = 0; i < n; i++) {
        printf("Employee %d id: ", i + 1);
        scanf("%d", &staff[i].id);
        printf("Employee %d name: ", i + 1);
        scanf("%49s", staff[i].name);   /* guard against overflow */
        printf("Employee %d salary: ", i + 1);
        scanf("%f", &staff[i].salary);
    }

    /* Print all employees in a tidy table. */
    printf("\n--- Employee List ---\n");
    printf("ID    Name                 Salary\n");
    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s %.2f\n", staff[i].id, staff[i].name, staff[i].salary);
    }

    /* Search for one employee by id. */
    int wanted;
    printf("\nEnter id to search: ");
    scanf("%d", &wanted);

    int found = -1; /* -1 means "not found yet" */
    for (int i = 0; i < n; i++) {
        if (staff[i].id == wanted) {
            found = i;      /* remember WHERE we found it */
            break;          /* stop early - no need to keep looking */
        }
    }

    if (found == -1) {
        printf("No employee with id %d.\n", wanted);
    } else {
        printf("Found: %s earns %.2f\n", staff[found].name, staff[found].salary);
    }

    return 0;
}
```

8. **Dry run** (Sam 101/50000, Liz 102/60000; search 102)

| Step | i | check | found | output |
|------|---|-------|-------|--------|
| init | - | - | -1 | - |
| loop | 0 | 101 == 102? no | -1 | - |
| loop | 1 | 102 == 102? yes | 1 | break |
| done | - | found is not -1 | 1 | Found: Liz earns 60000.00 |

9. **Sample input / output**

```text
How many employees? 2
Employee 1 id: 101
Employee 1 name: Sam
Employee 1 salary: 50000
Employee 2 id: 102
Employee 2 name: Liz
Employee 2 salary: 60000

--- Employee List ---
ID    Name                 Salary
101   Sam                  50000.00
102   Liz                  60000.00

Enter id to search: 102
Found: Liz earns 60000.00
```

10. **Watch out!** ⚠️
    - Start `found` at `-1`, not `0` — index `0` is a real employee, so `0` is a bad "not found" sign.
    - Don't print `staff[found]` before checking `found != -1`, or you read a box that may not exist.
    - Forgetting `break` still works but wastes time scanning the rest of the list.

11. **Speed (complexity)** — Linear search looks at the list one box at a time, worst case all of them, so it is **O(n)** time. We use **O(MAX)** space for the shelf.

12. **Interview tip** 🎯 — Mention that if the list were sorted by id you could use **binary search** for O(log n); on an unsorted list, linear search is the honest answer.

---

### Q107 — Salary management system

> Companies: TCS, Accenture, Cognizant

1. **What is it asking?** — For each employee read a basic salary, add allowances (HRA and DA), subtract tax, and print the take-home **net** pay, plus the company's total payout. Example: basic `10000` → HRA 2000 + DA 5000 → gross 17000 → tax 1700 → **net 15300**.

2. **Real-life analogy** 💡 — Like a payslip: your "basic" is the cake, allowances are extra slices added, tax is the slice the government takes, and net is what you actually carry home. 🍰

3. **New ideas you'll meet here**
   - **percentage math** — `0.20f * basic` means "20 percent of basic" (multiply by a fraction).
   - **derived fields** — we don't store HRA/DA; we COMPUTE them from basic, then store only the final net.
   - **running total** — one variable that grows as we add each net salary across the loop.
   - **`float` literals like `0.20f`** — the `f` tells C it is a single-precision decimal.

4. **The plan (in human words)**
   1. Read how many employees.
   2. For each: read id, name, basic.
   3. Compute HRA = 20% of basic, DA = 50% of basic, gross = basic + HRA + DA.
   4. Compute tax = 10% of gross, net = gross − tax; store net.
   5. Add net to the company running total.
   6. Print each payslip, then the company total.

5. **Diagram**

```mermaid
flowchart TD
    A["Start"] --> B["read n, total = 0"]
    B --> C["i = 0"]
    C --> D{"i &lt; n ?"}
    D -- yes --> E["read id, name, basic"]
    E --> F["hra = 20 pct, da = 50 pct"]
    F --> G["gross = basic + hra + da"]
    G --> H["tax = 10 pct of gross"]
    H --> I["net = gross - tax, store it"]
    I --> J["total = total + net"]
    J --> K["i = i + 1"]
    K --> D
    D -- no --> L["print slips and total"]
    L --> M["End"]
```

How one basic salary turns into net:

```text
basic = 10000
        +--------+--------+---------+--------+--------+
        | basic  | + HRA  | + DA    | - tax  | = net  |
        | 10000  | 2000   | 5000    | 1700   | 15300  |
        +--------+--------+---------+--------+--------+
                          gross = 17000
```

6. **Build it step by step**

Read one basic and do the math:

```c
#include <stdio.h>

int main(void) {
    float basic;
    scanf("%f", &basic);

    float hra   = 0.20f * basic;
    float da    = 0.50f * basic;
    float gross = basic + hra + da;
    float tax   = 0.10f * gross;
    float net   = gross - tax;

    printf("Net = %.2f\n", net);
    return 0;
}
```

For `basic = 10000`:

```text
hra = 2000, da = 5000, gross = 17000, tax = 1700, net = 15300.00
```

Now add a running total across many employees:

```c
    float companyTotal = 0.0f;
    /* inside the per-employee loop, after computing net: */
    companyTotal += net;
```

After two employees with nets 15300 and 7650:

```text
companyTotal = 0 -> 15300 -> 22950
```

7. **Full program**

> 📂 Also saved as [`src/day27/q107_salary_management.c`](../src/day27/q107_salary_management.c)

```c
#include <stdio.h>   /* printf, scanf */

#define MAX 100      /* list size limit */

/* One pay record. We store basic; the rest we COMPUTE. */
struct Pay {
    int   id;        /* employee id */
    char  name[50];  /* name text */
    float basic;     /* basic salary the user types in */
    float net;       /* final take-home pay we calculate */
};

int main(void) {
    struct Pay book[MAX]; /* shelf of pay records */
    int n;

    printf("How many employees? ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid count.\n");
        return 0;
    }

    float companyTotal = 0.0f; /* running sum of all net salaries */

    for (int i = 0; i < n; i++) {
        printf("Employee %d id: ", i + 1);
        scanf("%d", &book[i].id);
        printf("Employee %d name: ", i + 1);
        scanf("%49s", book[i].name);
        printf("Employee %d basic salary: ", i + 1);
        scanf("%f", &book[i].basic);

        /* Do the money math right after reading the basic. */
        float hra   = 0.20f * book[i].basic; /* house rent allowance */
        float da    = 0.50f * book[i].basic; /* dearness allowance */
        float gross = book[i].basic + hra + da;
        float tax   = 0.10f * gross;
        book[i].net = gross - tax;           /* store the take-home pay */

        companyTotal += book[i].net;         /* add to the company total */
    }

    /* Print the payslip table. */
    printf("\n--- Salary Slips ---\n");
    printf("ID    Name                 Basic       Net\n");
    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s %-11.2f %.2f\n",
               book[i].id, book[i].name, book[i].basic, book[i].net);
    }

    printf("\nTotal net payout for company: %.2f\n", companyTotal);

    return 0;
}
```

8. **Dry run** (one employee, basic 10000)

| Step | variable | value |
|------|----------|-------|
| read | basic | 10000 |
| compute | hra | 2000 |
| compute | da | 5000 |
| compute | gross | 17000 |
| compute | tax | 1700 |
| store | net | 15300 |
| add | companyTotal | 15300 |

9. **Sample input / output**

```text
How many employees? 1
Employee 1 id: 101
Employee 1 name: Sam
Employee 1 basic salary: 10000

--- Salary Slips ---
ID    Name                 Basic       Net
101   Sam                  10000.00    15300.00

Total net payout for company: 15300.00
```

10. **Watch out!** ⚠️
    - Initialise `companyTotal = 0.0f` before the loop, or it starts as garbage and the total is wrong.
    - Use `0.20f` (a decimal), not `20` — multiplying by `20` gives twenty TIMES the salary, not 20 percent.
    - Keep all money variables `float` (or `double`); using `int` would chop off the paise/cents.

11. **Speed (complexity)** — One pass to read and compute, one pass to print: **O(n)** time. The shelf takes **O(MAX)** space.

12. **Interview tip** 🎯 — Note that the allowance and tax percentages should be `#define` constants or inputs, not "magic numbers" buried in the code — interviewers like configurable rules.

---

### Q108 — Marksheet generation system

> Companies: TCS, Accenture, Cognizant

1. **What is it asking?** — For one student read marks in 5 subjects, compute the **total**, the **percentage**, and assign a letter **grade**, then print a formatted marksheet. Example: marks `90 80 70 60 50` → total 350 → 70% → **Grade C, PASS**.

2. **Real-life analogy** 💡 — Like the report card your school prints: it lists each subject, adds them up, works out your percentage, and stamps a grade and pass/fail at the bottom.

3. **New ideas you'll meet here**
   - **array inside a struct** — `int marks[SUBJECTS]` puts a small list of marks inside the student box.
   - **summing a loop** — start `total = 0` and add each subject's marks one by one.
   - **integer-to-float cast** — `(float) total` so dividing gives decimals, not a chopped whole number.
   - **grade bands with `else if`** — check from the highest band downward so only one branch wins.
   - **ternary `? :`** — a one-line "if" that picks `"PASS"` or `"FAIL"`.

4. **The plan (in human words)**
   1. Read the student's roll and name.
   2. Set total to 0; loop 5 times reading each subject mark and adding to total.
   3. Percentage = total ÷ (5 × 100) × 100.
   4. Pick a grade by checking bands 90, 75, 60, 40 from high to low.
   5. Print the marksheet with total, percentage, grade, and PASS/FAIL.

5. **Diagram**

```mermaid
flowchart TD
    A["Start"] --> B["read roll, name, total = 0"]
    B --> C["i = 0"]
    C --> D{"i &lt; 5 ?"}
    D -- yes --> E["read marks at i, total = total + marks at i"]
    E --> F["i = i + 1"]
    F --> D
    D -- no --> G["percent = total over max times 100"]
    G --> H{"percent at least 90 ?"}
    H -- yes --> I["grade = A"]
    H -- no --> J["check 75, 60, 40 bands"]
    I --> K["print marksheet"]
    J --> K
    K --> L["End"]
```

The marks array inside the student box:

```text
struct field 'marks':
index:  [0] [1] [2] [3] [4]
       +---+---+---+---+---+
value  |90 |80 |70 |60 |50 |   total = 350
       +---+---+---+---+---+
```

6. **Build it step by step**

Read marks and sum them:

```c
#include <stdio.h>
#define SUBJECTS 5

int main(void) {
    int marks[SUBJECTS];
    int total = 0;
    for (int i = 0; i < SUBJECTS; i++) {
        scanf("%d", &marks[i]);
        total += marks[i];
    }
    printf("Total = %d\n", total);
    return 0;
}
```

For `90 80 70 60 50`:

```text
total grows: 0 -> 90 -> 170 -> 240 -> 300 -> 350
```

Now percentage and grade:

```c
    float percent = (float) total / (SUBJECTS * 100) * 100.0f;
    char grade;
    if      (percent >= 90.0f) grade = 'A';
    else if (percent >= 75.0f) grade = 'B';
    else if (percent >= 60.0f) grade = 'C';
    else if (percent >= 40.0f) grade = 'D';
    else                       grade = 'F';
```

For total 350:

```text
percent = 350 / 500 * 100 = 70.00  ->  grade = 'C'
```

7. **Full program**

> 📂 Also saved as [`src/day27/q108_marksheet_generation.c`](../src/day27/q108_marksheet_generation.c)

```c
#include <stdio.h>   /* printf, scanf */

#define SUBJECTS 5   /* fixed number of subjects on the marksheet */

/* One student's full marksheet record. */
struct Marksheet {
    char  name[50];          /* student name */
    int   roll;              /* roll number */
    int   marks[SUBJECTS];   /* an array: one slot per subject */
    int   total;             /* sum of all subject marks */
    float percent;           /* average out of 100 */
    char  grade;             /* one letter: A/B/C/D/F */
};

int main(void) {
    struct Marksheet s; /* just one student this time */

    printf("Enter roll number: ");
    scanf("%d", &s.roll);
    printf("Enter name: ");
    scanf("%49s", s.name);

    /* Read 5 subject marks into the array inside the struct. */
    s.total = 0; /* start the running total at zero */
    for (int i = 0; i < SUBJECTS; i++) {
        printf("Enter marks in subject %d (0-100): ", i + 1);
        scanf("%d", &s.marks[i]);
        s.total += s.marks[i]; /* keep adding to the total */
    }

    /* Percentage = total divided by the maximum possible, times 100.
     * Max possible = SUBJECTS * 100. We cast to float for decimals. */
    s.percent = (float) s.total / (SUBJECTS * 100) * 100.0f;

    /* Decide the grade by checking bands from high to low. */
    if      (s.percent >= 90.0f) s.grade = 'A';
    else if (s.percent >= 75.0f) s.grade = 'B';
    else if (s.percent >= 60.0f) s.grade = 'C';
    else if (s.percent >= 40.0f) s.grade = 'D';
    else                         s.grade = 'F';

    /* Print the final marksheet. */
    printf("\n========= MARKSHEET =========\n");
    printf("Name : %s\n", s.name);
    printf("Roll : %d\n", s.roll);
    printf("-----------------------------\n");
    for (int i = 0; i < SUBJECTS; i++) {
        printf("Subject %d : %3d\n", i + 1, s.marks[i]);
    }
    printf("-----------------------------\n");
    printf("Total      : %d / %d\n", s.total, SUBJECTS * 100);
    printf("Percentage : %.2f%%\n", s.percent);
    printf("Grade      : %c\n", s.grade);
    printf("Result     : %s\n", (s.grade == 'F') ? "FAIL" : "PASS");
    printf("=============================\n");

    return 0;
}
```

8. **Dry run** (marks 90 80 70 60 50)

| Step | i | marks read | total | percent | grade |
|------|---|-----------|-------|---------|-------|
| init | - | - | 0 | - | - |
| add | 0 | 90 | 90 | - | - |
| add | 1 | 80 | 170 | - | - |
| add | 2 | 70 | 240 | - | - |
| add | 3 | 60 | 300 | - | - |
| add | 4 | 50 | 350 | - | - |
| compute | - | - | 350 | 70.00 | C |

9. **Sample input / output**

```text
Enter roll number: 7
Enter name: Asha
Enter marks in subject 1 (0-100): 90
Enter marks in subject 2 (0-100): 80
Enter marks in subject 3 (0-100): 70
Enter marks in subject 4 (0-100): 60
Enter marks in subject 5 (0-100): 50

========= MARKSHEET =========
Name : Asha
Roll : 7
-----------------------------
Subject 1 :  90
Subject 2 :  80
Subject 3 :  70
Subject 4 :  60
Subject 5 :  50
-----------------------------
Total      : 350 / 500
Percentage : 70.00%
Grade      : C
Result     : PASS
=============================
```

10. **Watch out!** ⚠️
    - Without `(float)`, `total / 500` does integer division and gives `0` for any total under 500 — always cast.
    - To print a literal percent sign use `%%` in `printf`; a lone `%` confuses the format string.
    - Order the grade bands from highest to lowest; if you check `>= 40` first, everyone passing gets a D.
    - Initialise `s.total = 0` before the summing loop.

11. **Speed (complexity)** — We touch each of the 5 subjects once, so it is **O(SUBJECTS)** which is constant work for a fixed 5 — basically **O(1)**. Space is one student struct — **O(1)**.

12. **Interview tip** 🎯 — Be ready to extend this to many students (array of `Marksheet`) and to rank them — that is just Q105's max-scan reused on `percent`.

---

## ✅ Recap

- A **struct** bundles different facts about one thing (number, text, decimal) into one labelled box.
- An **array of structs** is a shelf of those boxes — the backbone of every "management system".
- Reach inside a box with the **dot operator** (`record.field`) and read text safely with **`%49s`**.
- Common operations are just loops: **fill**, **print as a table**, **search by key**, **sum/total**, and **assign a grade**.
- Always validate the count `n`, initialise totals, cast to `float` before dividing, and use the right `printf`/`scanf` specifiers.

Next: [Day 28](../docs/day28.md) →
