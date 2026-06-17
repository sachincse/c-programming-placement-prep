# 🌱 Concepts Primer — Start Here!

Hello friend! 👋 This is the very first page you read before anything else.

You have **never written code** before? Perfect. That is exactly who this page is for. We will go slowly, use simple words, and use real-life pictures (like toys, boxes, and recipes) so everything makes sense.

A quick promise: every "computer word" gets explained the **first time** we use it. If a word looks scary, keep reading — the explanation is right next to it.

Let's go! 🚀

---

## 🖥️ What is a program, a compiler, and gcc?

A **program** is just a list of instructions you give the computer — like a **recipe** you give a cook. The recipe says "do this, then this, then this." The computer does exactly what the recipe says, in order, very fast.

We write our recipe in a language called **C**. But here is the funny part: the computer does **not** understand C directly. The computer only understands **machine code** (a secret language made of 0s and 1s).

So we need a **translator**. That translator is called a **compiler** — a program that reads your C recipe and turns it into machine code the computer can run.

The compiler we use is called **gcc** (it stands for "GNU Compiler Collection" — just a name, don't worry about it). You give gcc your C file, and gcc gives you back a runnable program.

**Real-life analogy** 💡: You wrote a letter in English (your C code). Your friend in another country only reads French (machine code). The **compiler (gcc)** is the translator who rewrites your letter in French so your friend can read it.

Here is the smallest complete C program. Every C program has the same skeleton:

```c
#include <stdio.h>   // "include" = borrow a toolbox. stdio.h gives us printf (printing tool)

int main(void)       // main = the starting door. The computer always begins here.
{
    printf("Hello!\n");  // print the word Hello. \n means "go to a new line"
    return 0;            // return 0 = tell the computer "I finished, everything went fine"
}
```

What each part means:

- `#include <stdio.h>` — **include** means "borrow a toolbox of ready-made tools." `stdio.h` is the **st**andard **i**nput/**o**utput toolbox. It gives us `printf` (a tool to print words on screen).
- `int main(void)` — **main** is the front door of every program. The computer always starts running here. `void` inside the brackets means "main takes no information from outside."
- `{ ... }` — the **curly braces** hold the body, like the covers of a recipe book holding the steps.
- `return 0;` — this tells the computer "I'm done, and nothing went wrong." `0` is the secret code for "all good." 👍

```mermaid
flowchart TD
    A["You write recipe in C file"] --> B["gcc the compiler translates it"]
    B --> C["A runnable program is made"]
    C --> D["Computer runs it starting at main"]
    D --> E["You see output on screen"]
```

---

## 📦 Variables & data types

A **variable** is a labeled **box** where you keep one piece of information. You give the box a name, and you can look inside or change what is in it later.

But boxes come in different shapes for different things — you would not keep soup in a paper bag! In C we must tell the computer **what kind** of thing each box holds. That "kind" is called a **data type**.

The four data types you will use most:

| Type | What it holds | Example value |
|------|---------------|---------------|
| `int` | a **whole number** (no decimal point) | `7`, `-3`, `100` |
| `float` | a number **with a decimal point** | `3.14`, `0.5` |
| `double` | a decimal number with **more precision** (a bigger, more exact float) | `3.14159265` |
| `char` | **one single character** (one letter or symbol) | `'A'`, `'?'`, `'5'` |

**Real-life analogy** 💡: A **toy box** holds toys, a **lunchbox** holds food, a **pencil case** holds pencils. Each box is built for one kind of thing. `int`, `float`, `char` are boxes built for different kinds of values.

Now, to put words or numbers on the screen we use `printf`, and to read what the user types we use `scanf`. Both need a **format specifier** — a little code that says "what type goes here."

| Type | Format specifier | Means |
|------|------------------|-------|
| `int` | `%d` | a whole number |
| `float` | `%f` | a decimal number |
| `double` | `%lf` | a long (double) decimal number |
| `char` | `%c` | one character |

```c
#include <stdio.h>

int main(void)
{
    int age = 8;          // a box named age, holds the whole number 8
    float height = 1.25f; // a box named height, holds a decimal (the f means it's a float)
    char grade = 'A';     // a box named grade, holds one character

    // %d, %f, %c are the "shape codes" telling printf what each value is
    printf("Age: %d\n", age);
    printf("Height: %f\n", height);
    printf("Grade: %c\n", grade);

    // scanf READS a number the user types and stores it in age.
    // The & means "put it INTO this box" (the box's address).
    printf("Type a new age: ");
    scanf("%d", &age);
    printf("New age is %d\n", age);

    return 0;
}
```

⚠️ Important: with `scanf` you must put an `&` before the variable name (like `&age`). The `&` means "here is the box's address — put the answer inside it."

---

## ➗ Operators (the most important: % and /)

An **operator** is a small symbol that **does** something to numbers — like `+` adds them. You already know `+ - * /` from school. C has a few special ones that are super important for the problems in this repo.

The two stars of the show: ⭐

- `/` (slash) — **divide**. But careful! When you divide two **whole numbers** (`int`), C throws away the fraction. This is called **integer division**. `7 / 2` is **3**, not 3.5! It keeps only the whole part.
- `%` (the percent sign) — called **modulo**. It gives you the **remainder** (what is left over) after dividing. `7 % 2` is **1**, because 7 ÷ 2 = 3 with **1 left over**.

**Real-life analogy** 💡: You have **7 candies** and **2 friends**. 🍬

- `7 / 2 = 3` → each friend gets **3** candies (the whole share).
- `7 % 2 = 1` → there is **1** candy **left over** in your hand.

Why are these two so important? Because:
- `%` lets you check **even or odd**: if `n % 2 == 0` the number is even (no remainder), else it's odd.
- `%` and `/` together let you pull out **digits** of a number (`123 % 10` gives the last digit `3`; `123 / 10` removes it, leaving `12`).

```c
#include <stdio.h>

int main(void)
{
    int a = 7, b = 2;

    printf("a + b = %d\n", a + b);   // 9
    printf("a - b = %d\n", a - b);   // 5
    printf("a * b = %d\n", a * b);   // 14
    printf("a / b = %d\n", a / b);   // 3  (integer division throws away the .5)
    printf("a %% b = %d\n", a % b);  // 1  (remainder). Note: %% prints one % sign.

    return 0;
}
```

Output:

```text
a + b = 9
a - b = 5
a * b = 14
a / b = 3
a % b = 1
```

---

## 🤔 Conditions: if / else if / else

A **condition** is a yes/no question the program asks itself, then it picks what to do based on the answer. The keyword is `if`.

- `if (question) { ... }` → do this **only if** the question is true.
- `else if (other question) { ... }` → if the first was false, try this one.
- `else { ... }` → if **none** of the above were true, do this.

To ask questions we use **comparison operators**:

| Symbol | Means |
|--------|-------|
| `==` | is equal to (note: TWO equals signs!) |
| `!=` | is NOT equal to |
| `>` | greater than |
| `<` | less than |
| `>=` | greater than or equal to |
| `<=` | less than or equal to |

And to join questions we use **logical operators**:
- `&&` means **AND** (both must be true) 🤝
- `||` means **OR** (at least one is true)
- `!` means **NOT** (flips true to false)

**Real-life analogy** 💡: At the park gate the guard checks: **IF** you are tall enough → you may ride. **ELSE** → you wait. He checks a rule and picks an outcome — just like `if/else`.

```c
#include <stdio.h>

int main(void)
{
    int marks = 72;

    if (marks >= 90) {
        printf("Grade A\n");
    } else if (marks >= 60) {       // checked only if the first was false
        printf("Grade B\n");
    } else {
        printf("Grade C\n");
    }

    // && example: both conditions must be true
    int age = 20;
    if (age >= 18 && age <= 60) {
        printf("Working age\n");
    }

    return 0;
}
```

```mermaid
flowchart TD
    A["Start with marks"] --> B{"marks &gt;= 90 ?"}
    B -- yes --> C["Print Grade A"]
    B -- no --> D{"marks &gt;= 60 ?"}
    D -- yes --> E["Print Grade B"]
    D -- no --> F["Print Grade C"]
```

⚠️ Beginner trap: `=` puts a value into a box (assignment). `==` **asks** if two things are equal. In an `if`, you almost always want `==`.

---

## 🔁 Loops: for, while, do-while

A **loop** repeats a set of steps many times so you don't have to copy-paste them. Imagine telling a robot "clap your hands 5 times" instead of writing "clap" five times. 👏

A **loop variable** is a little counter box (often named `i`) that keeps track of which round you are on (round 0, round 1, round 2...).

There are three loop shapes:

**1. `for` loop** — best when you know **how many times** to repeat.

```c
// for (start ; keep-going-while-this-is-true ; do-after-each-round)
for (int i = 0; i < 5; i++) {   // i++ means "add 1 to i"
    printf("Round %d\n", i);    // prints rounds 0,1,2,3,4
}
```

**2. `while` loop** — best when you repeat **until something changes**, and you don't know the count up front.

```c
int n = 5;
while (n > 0) {        // keep looping WHILE n is bigger than 0
    printf("%d ", n);  // 5 4 3 2 1
    n--;               // n-- means "subtract 1 from n"
}
```

**3. `do-while` loop** — like `while`, but it always runs **at least once** (it checks the question at the **end**).

```c
int x = 10;
do {
    printf("ran once\n");  // this prints even though 10 > 0 is checked AFTER
} while (x < 0);
```

Two helpers you can use inside any loop:
- `break` → **jump out** of the loop right now (like an emergency exit). 🚪
- `continue` → **skip the rest** of this round and start the next round.

**Real-life analogy** 💡: A `for` loop is like climbing exactly 5 stairs. A `while` loop is like climbing "until you reach the top" (you don't know how many stairs). `break` is taking the fire exit early; `continue` is skipping a broken step and moving on.

```mermaid
flowchart TD
    A["i = 0"] --> B{"i &lt; 5 ?"}
    B -- yes --> C["Print Round i"]
    C --> D["i = i + 1"]
    D --> B
    B -- no --> E["Loop is finished"]
```

---

## 🔢 Nested loops (rows and columns)

A **nested loop** is a loop **inside** another loop. The outer loop counts the **rows**, and the inner loop counts the **columns** in that row. We need this to draw patterns (stars, triangles) and to walk through tables (matrices).

**Real-life analogy** 💡: Think of a **chocolate bar** 🍫 or a **calendar**. The outer loop says "for each **row**...", and the inner loop says "...for each **column** in that row, do something." You finish one whole row, drop to the next, and repeat.

```c
#include <stdio.h>

int main(void)
{
    // Outer loop: pick a row (0,1,2)
    for (int row = 0; row < 3; row++) {
        // Inner loop: for THIS row, pick each column (0,1,2)
        for (int col = 0; col < 3; col++) {
            printf("* ");   // print one star per column
        }
        printf("\n");       // after the row's columns, go to a new line
    }
    return 0;
}
```

Output (3 rows, 3 stars each):

```text
* * *
* * *
* * *
```

```mermaid
flowchart TD
    A["row = 0"] --> B{"row &lt; 3 ?"}
    B -- yes --> C["col = 0"]
    C --> D{"col &lt; 3 ?"}
    D -- yes --> E["Print one star"]
    E --> F["col = col + 1"]
    F --> D
    D -- no --> G["Print new line"]
    G --> H["row = row + 1"]
    H --> B
    B -- no --> I["Done"]
```

---

## 🧰 Functions

A **function** is a named mini-machine that does one job. You build it once, then **call** (use) it as many times as you like. This saves you from rewriting the same steps over and over.

A function has three parts:
- **Parameters** — the inputs you hand it (the ingredients).
- **Body** — the steps it performs.
- **Return value** — the answer it hands back.

**Real-life analogy** 💡: A **blender** is a function. 🥤 You put in fruit (the **parameter**), it blends (the **body**), and out comes juice (the **return value**). You can use the same blender for many fruits — that is **reuse**, and reuse keeps your program short and tidy.

```c
#include <stdio.h>

// This function takes two ints and RETURNS their sum (an int).
int add(int a, int b)   // a and b are parameters (the inputs)
{
    return a + b;       // hand back the answer
}

int main(void)
{
    int result = add(3, 4);     // CALL the function with 3 and 4
    printf("%d\n", result);     // 7
    printf("%d\n", add(10, 5)); // reuse it again -> 15
    return 0;
}
```

```mermaid
flowchart TD
    A["main calls add with 3 and 4"] --> B["add computes 3 + 4"]
    B --> C["add returns 7"]
    C --> D["main prints 7"]
```

---

## 🪆 Recursion

**Recursion** is when a function **calls itself** to solve a smaller piece of the same problem. It keeps shrinking the problem until it becomes tiny and easy.

Every recursion needs two things:
- **Base case** — the simplest situation where we **stop** (so it doesn't go forever). 🛑
- **Recursive case** — the function calls itself on a **smaller** problem.

**Real-life analogy** 💡: Russian nesting dolls. 🪆 To open all of them, you open one doll, and inside is a smaller doll, and you do the **same thing** again — until you reach the tiniest doll that does not open (the **base case**).

```c
#include <stdio.h>

// factorial(4) = 4 * 3 * 2 * 1 = 24
int factorial(int n)
{
    if (n <= 1) {            // BASE CASE: stop here, 1! = 1
        return 1;
    }
    return n * factorial(n - 1);  // RECURSIVE CASE: smaller problem
}

int main(void)
{
    printf("%d\n", factorial(4));  // 24
    return 0;
}
```

```mermaid
flowchart TD
    A["factorial 4"] --> B["4 times factorial 3"]
    B --> C["3 times factorial 2"]
    C --> D["2 times factorial 1"]
    D --> E["base case returns 1"]
    E --> F["answer bubbles back up to 24"]
```

⚠️ If you forget the base case, the function calls itself forever and the program crashes. Always add the stop! 🛑

---

## 🗄️ Arrays

An **array** is a **row of boxes**, all the same type, sitting in a line under one name. Instead of 5 separate variables, you have one array of 5 boxes.

Each box has a number called an **index**. Here is the surprise: counting starts at **0**, not 1! So the first box is index `0`, the second is index `1`, and so on. This is called **0-based indexing**.

The **length** is how many boxes there are. If the length is 5, the valid indexes are `0, 1, 2, 3, 4` (the last index is always length minus 1).

**Real-life analogy** 💡: An **egg carton**. 🥚 One carton (the array) holds several eggs in numbered slots. But these slots are labeled starting from 0.

```text
Array named marks (length 5):

 index:   0     1     2     3     4
        +-----+-----+-----+-----+-----+
 value: | 90  | 85  | 70  | 60  | 95  |
        +-----+-----+-----+-----+-----+
          ^                       ^
        first box              last box (index = 5 - 1 = 4)
```

```c
#include <stdio.h>

int main(void)
{
    int marks[5] = {90, 85, 70, 60, 95};  // 5 boxes with starting values

    // Walk through every box. i goes 0,1,2,3,4
    for (int i = 0; i < 5; i++) {
        printf("marks at index %d is %d\n", i, marks[i]);
    }

    marks[0] = 100;   // change the FIRST box
    printf("First box is now %d\n", marks[0]);

    return 0;
}
```

⚠️ Never read or write outside the array (like `marks[5]` when the length is 5). That box does not belong to you and can cause nasty bugs!

---

## 🧮 2D arrays (matrices)

A **2D array** (also called a **matrix**) is a grid of boxes with **rows** and **columns** — like a tic-tac-toe board or a spreadsheet. You pick a box using **two** indexes: `grid[row][col]`.

**Real-life analogy** 💡: A **chess board** or a **cinema seating chart**. 🎬 To find a seat you need the **row** number AND the **column** number.

```text
Matrix named grid (2 rows x 3 columns):

            col 0   col 1   col 2
          +-------+-------+-------+
 row 0    |   1   |   2   |   3   |
          +-------+-------+-------+
 row 1    |   4   |   5   |   6   |
          +-------+-------+-------+

 grid[1][2] is the box at row 1, col 2  ->  value 6
```

We use a **nested loop** to visit every box (outer loop = rows, inner loop = columns):

```c
#include <stdio.h>

int main(void)
{
    int grid[2][3] = {
        {1, 2, 3},   // row 0
        {4, 5, 6}    // row 1
    };

    for (int r = 0; r < 2; r++) {        // each row
        for (int c = 0; c < 3; c++) {    // each column in that row
            printf("%d ", grid[r][c]);
        }
        printf("\n");                    // new line after each row
    }
    return 0;
}
```

Output:

```text
1 2 3
4 5 6
```

---

## 🔤 Strings

A **string** is just a **word or sentence** stored in the computer. In C there is no special "word box" — a string is simply an **array of `char`** (a row of single-character boxes).

There is one secret rule: every C string ends with a hidden marker `'\0'` (called the **null terminator**). It means "the word stops here." 🛑 The computer needs this so it knows where the word ends.

**Real-life analogy** 💡: A string is like **beads on a string** spelling a word, with a special **knot** (`'\0'`) at the end so the beads don't fall off — the knot tells you the word is finished.

```text
The word "HI" stored in a char array:

 index:   0     1     2
        +-----+-----+------+
 value: | 'H' | 'I' | '\0' |   <- the \0 marks the end
        +-----+-----+------+
```

Reading text from the user — two ways:
- `%s` with `scanf` reads **one word** (it stops at the first space). Good for single words.
- `fgets` reads a **whole line** (including spaces) until you press Enter. Safer and better for sentences.

```c
#include <stdio.h>

int main(void)
{
    char word[100];   // a string box that can hold up to 99 letters + the '\0'

    printf("Type one word: ");
    scanf("%s", word);            // %s reads ONE word (no & needed for strings)
    printf("You typed: %s\n", word);

    char line[100];
    printf("Type a whole sentence: ");
    scanf(" ");                   // skip the leftover newline from before
    fgets(line, sizeof(line), stdin);  // reads the WHOLE line, spaces included
    printf("Your line: %s", line);

    return 0;
}
```

⚠️ A string box must be **big enough** to hold the word **plus** the `'\0'`. If you say `char word[3]` you can only store 2 letters (the 3rd slot is for `'\0'`).

---

## 🧱 structs

A **struct** lets you **group related boxes together** under one name. Instead of three loose variables for a student (name, age, marks), you bundle them into one neat package called a `struct`.

**Real-life analogy** 💡: A **school ID card**. 🪪 One card holds your name, your photo, and your roll number all together. A struct is that card — many fields, one bundle. (You will use structs in the Day 26–30 mini projects.)

```c
#include <stdio.h>

// Define a new bundle type called Student with 3 fields inside
struct Student {
    char name[50];   // field 1: name
    int age;         // field 2: age
    float marks;     // field 3: marks
};

int main(void)
{
    // Make one Student and fill its fields
    struct Student s = {"Asha", 20, 88.5f};

    // Use a dot (.) to reach inside the bundle and read a field
    printf("Name: %s\n", s.name);
    printf("Age: %d\n", s.age);
    printf("Marks: %.1f\n", s.marks);  // %.1f = show 1 digit after the dot

    return 0;
}
```

Output:

```text
Name: Asha
Age: 20
Marks: 88.5
```

---

## 🔠 ASCII

Here is a fun secret: the computer stores every **character** as a **number**. The table that maps each character to its number is called **ASCII**.

A few you should remember:
- `'A'` is **65**, `'B'` is 66, ... so capital letters go 65, 66, 67...
- `'a'` is **97**, `'b'` is 98, ... so small letters go 97, 98, 99...
- `'0'` (the digit zero) is **48**.

Because characters are secretly numbers, you can do **math** on them! 🧮 For example, the gap between a small letter and its capital is always `97 - 65 = 32`. So to turn `'a'` into `'A'`, you subtract 32.

**Real-life analogy** 💡: Every letter has a **jersey number**, like players on a team. 👕 `'A'` always wears number 65. Knowing the number lets you do clever tricks (like jumping from a capital to a small letter).

```c
#include <stdio.h>

int main(void)
{
    char c = 'A';

    // Printing a char as %d shows its ASCII NUMBER instead of the letter
    printf("The letter %c has ASCII number %d\n", c, c);  // A -> 65

    // Turn a small letter into a CAPITAL by subtracting 32
    char small = 'a';
    char big = small - 32;   // 97 - 32 = 65 = 'A'
    printf("%c becomes %c\n", small, big);  // a becomes A

    return 0;
}
```

Output:

```text
The letter A has ASCII number 65
a becomes A
```

---

## ⏱️ Time complexity (in kid words)

**Time complexity** is a simple way to answer: *"If I give the program MORE work, how much SLOWER does it get?"* We write it with a big letter **O** (called **Big-O**). It is not about exact seconds — it is about how the work **grows** as the input grows.

Think of it as: *"how the effort grows when the input grows."* 📈

**Real-life analogy** 💡: Imagine handing out party invitations. 🎉
- If you hand **one** invite no matter how many friends you have → that's **O(1)** (constant — always the same tiny effort).
- If you walk past **each** friend once → that's **O(n)** (n = number of friends; double the friends, double the walking).
- If **every** friend shakes hands with **every** other friend → that's **O(n²)** (grows much faster — this is what **nested loops** usually cost).

| Big-O | Nickname | Example |
|-------|----------|---------|
| O(1) | constant (instant) | reading `marks[0]` |
| O(n) | linear (one pass) | one loop over an array |
| O(n²) | quadratic (slow) | a nested loop over a grid |

A simple rule: **one loop over n things ≈ O(n)**, and **a loop inside a loop ≈ O(n²)**.

```mermaid
flowchart TD
    A["How much work as input grows?"] --> B{"Same work always ?"}
    B -- yes --> C["O of 1 constant"]
    B -- no --> D{"One loop over n ?"}
    D -- yes --> E["O of n linear"]
    D -- no --> F["Nested loop -&gt; O of n squared"]
```

---

## 🛠️ How to compile & run

Time to actually run your code! 🎉 Say your program is in a file called `file.c`. You do two steps in the **terminal** (the black window where you type commands):

**Step 1 — Compile** (let gcc translate your C into a runnable program):

```text
gcc -std=c11 -Wall -Wextra -o prog file.c
```

What each part means:
- `gcc` — the compiler (our translator).
- `-std=c11` — "use the **C11** version of the C language" (the rules we follow in this repo).
- `-Wall -Wextra` — "**W**arn me about **all** the small mistakes." Warnings are friendly hints; aim for **zero** warnings. ✅
- `-o prog` — "name the finished program `prog`" (you can pick any name).
- `file.c` — your source file (the recipe you wrote).

If your program uses `<math.h>` (math tools like square root), add `-lm` at the end to link the math library:

```text
gcc -std=c11 -Wall -Wextra -o prog file.c -lm
```

**Step 2 — Run** (start your finished program):

```text
./prog
```

The `./` means "the program right here in this folder." (On Windows you may type `prog` or `.\prog.exe`.)

```mermaid
flowchart TD
    A["Write file.c"] --> B["gcc -std=c11 -Wall -Wextra -o prog file.c"]
    B --> C{"Any warnings or errors ?"}
    C -- yes --> D["Read the message and fix the code"]
    D --> B
    C -- no --> E["Run with ./prog"]
    E --> F["See your output"]
```

---

## 🗺️ How to use this repo

Great job reaching the end! 🌟 You now know the building blocks. Here is your path forward:

- **Practice day by day** — open the daily lessons starting at `docs/day01.md`. Each day builds on the last, so go in order. 📅
- **Read the worked solutions** — every solved C program lives in the `src/` folder. After you try a problem yourself, peek at `src/` to compare. 💻
- **Always compile with warnings on** — use `gcc -std=c11 -Wall -Wextra -o prog file.c` (add `-lm` if you use math), then run `./prog`.

Come back to **this primer** any time a word feels fuzzy — that is exactly what it is for. Happy coding! 🚀
