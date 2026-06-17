# Day 29 — Mini apps (part 4): menu-driven toolkits

Welcome to Day 29! 🎉 Today we glue everything together into **menu-driven toolkits** — small programs that show you a list of choices, ask "what do you want to do?", and keep running until you pick *Exit*. This is exactly how real apps feel, and interviewers love these because one program shows off loops, functions, arrays, strings, and `switch` all at once.

A **menu** is just a printed list of numbered options (like a restaurant menu 🍽️). A **menu-driven program** reads the number you type and runs the matching action, then loops back and asks again. By the end of today you'll have built a calculator, an array tool, a string tool, and a tiny inventory system. Let's go! 🚀

## 🎯 What you'll learn today

- **Menu loop** — show choices, read a number, do the action, repeat until the user chooses Exit.
- **`switch` statement** — a clean way to pick one branch out of many based on a value.
- **Functions** — small named helpers that do one job, so `main` stays tidy.
- **Arrays** — a row of labelled boxes for holding many numbers.
- **Strings** — a row of characters ending with a hidden `\0` marker.
- **`struct`** — a custom box that groups several pieces of data (like a product's name + price + quantity) under one name.
- **Input guarding** — checking the user's number is valid before using it, so the app never crashes.

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q113 | Menu-driven calculator | TCS, Accenture, Cognizant | [`src/day29/q113_menu_calculator.c`](../src/day29/q113_menu_calculator.c) |
| Q114 | Menu-driven array operations system | Amazon, Deloitte, Capgemini | [`src/day29/q114_menu_array_operations.c`](../src/day29/q114_menu_array_operations.c) |
| Q115 | Menu-driven string operations system | Microsoft, Adobe, Paytm | [`src/day29/q115_menu_string_operations.c`](../src/day29/q115_menu_string_operations.c) |
| Q116 | Inventory management system | TCS, Accenture, Cognizant | [`src/day29/q116_inventory_management.c`](../src/day29/q116_inventory_management.c) |

---

### Q113 — Menu-driven calculator

> Companies: TCS, Accenture, Cognizant

1. **What is it asking?** — Build a calculator that shows a menu (Add, Subtract, Multiply, Divide, Exit), reads your choice, asks for two numbers, and prints the answer. Then it asks again. Example: pick `1` (Add), type `6` and `4` → output `Result = 10.00`.

2. **Real-life analogy** 💡 — It's like a vending machine 🥤. You press a button (your choice), it asks you to insert coins (the two numbers), and it gives you a snack (the answer). Then it waits for the next person.

3. **New ideas you'll meet here**
   - **Menu** — a printed list of numbered options the user picks from.
   - **`while` loop** — repeat a block of steps as long as a condition stays true (here: until the user picks Exit).
   - **`switch` statement** — look at one value and jump to the matching `case` block.
   - **`break`** — the word that stops a `case` from falling into the next one.
   - **`double`** — a number type that can hold decimals like `10.50`.
   - **Division-by-zero guard** — checking the bottom number is not `0` before dividing, because dividing by zero is not allowed.

4. **The plan (in human words)**
   1. Start a loop that keeps running forever (until we break out).
   2. Print the menu and read the user's choice into `choice`.
   3. If `choice` is `5`, say goodbye and stop the loop.
   4. Otherwise read two numbers `a` and `b`.
   5. Use `switch` on `choice`: case 1 add, case 2 subtract, case 3 multiply, case 4 divide (but only if `b` is not `0`).
   6. Print the result, then loop back to the menu.

5. **Diagram**

```mermaid
flowchart TD
    A["Show menu and read choice"] --> B{"choice equals 5 ?"}
    B -- yes --> Z["Print goodbye and stop"]
    B -- no --> C["Read two numbers a and b"]
    C --> D{"choice value ?"}
    D -- one --> E["result = a plus b"]
    D -- two --> F["result = a minus b"]
    D -- three --> G["result = a times b"]
    D -- four --> H{"b equals 0 ?"}
    H -- yes --> I["Print cannot divide by zero"]
    H -- no --> J["result = a divide b"]
    E --> K["Print result and loop back"]
    F --> K
    G --> K
    J --> K
    I --> A
    K --> A
```

```text
The menu the user sees:
+-----------------------------+
| 1. Add                      |
| 2. Subtract                 |
| 3. Multiply                 |
| 4. Divide                   |
| 5. Exit                     |
+-----------------------------+
Enter choice:  _
```

6. **Build it step by step**

Snippet 1 — print the menu and read the choice inside a loop:

```c
#include <stdio.h>

int main(void) {
    int choice;            /* which menu option the user picked */
    while (1) {            /* 1 means "always true": loop forever for now */
        printf("\n1.Add 2.Subtract 3.Multiply 4.Divide 5.Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) break;  /* stop if input is not a number */
        if (choice == 5) break;                 /* Exit chosen */
        printf("You picked %d\n", choice);
    }
    return 0;
}
```

```text
1.Add 2.Subtract 3.Multiply 4.Divide 5.Exit
Enter choice: 1
You picked 1
1.Add 2.Subtract 3.Multiply 4.Divide 5.Exit
Enter choice: 5
(loop ends)
```

Snippet 2 — read two numbers and use `switch` to do the maths:

```c
double a, b, result;       /* double holds decimals like 3.50 */
printf("Enter two numbers: ");
scanf("%lf %lf", &a, &b);  /* %lf reads a double */
switch (choice) {
    case 1: result = a + b; printf("Result = %.2f\n", result); break;
    case 2: result = a - b; printf("Result = %.2f\n", result); break;
    case 3: result = a * b; printf("Result = %.2f\n", result); break;
    case 4:
        if (b == 0) { printf("Cannot divide by zero!\n"); }
        else { result = a / b; printf("Result = %.2f\n", result); }
        break;
    default: printf("Invalid choice!\n");  /* runs if choice is not 1..5 */
}
```

```text
Enter choice: 4
Enter two numbers: 7 0
Cannot divide by zero!
```

7. **Full program**

> 📂 Also saved as [`src/day29/q113_menu_calculator.c`](../src/day29/q113_menu_calculator.c)

```c
#include <stdio.h>

int main(void) {
    int choice;          /* the menu option the user types */
    double a, b, result; /* the two inputs and the answer (decimals allowed) */

    while (1) {  /* keep showing the menu until the user chooses Exit */
        /* Print the menu so the user knows the options */
        printf("\n===== Calculator =====\n");
        printf("1. Add\n2. Subtract\n3. Multiply\n4. Divide\n5. Exit\n");
        printf("Enter your choice: ");

        /* Read the choice; if it is not a valid number, stop safely */
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Bye!\n");
            break;
        }

        if (choice == 5) {            /* user wants to leave */
            printf("Goodbye!\n");
            break;
        }

        if (choice < 1 || choice > 4) { /* guard: only 1..4 need numbers */
            printf("Invalid choice! Pick 1 to 5.\n");
            continue;                  /* skip back to the menu */
        }

        /* For options 1..4 we need two numbers */
        printf("Enter two numbers: ");
        if (scanf("%lf %lf", &a, &b) != 2) {
            printf("Invalid numbers. Bye!\n");
            break;
        }

        switch (choice) {
            case 1:
                result = a + b;
                printf("Result = %.2f\n", result);
                break;
            case 2:
                result = a - b;
                printf("Result = %.2f\n", result);
                break;
            case 3:
                result = a * b;
                printf("Result = %.2f\n", result);
                break;
            case 4:
                /* Never divide by zero: check first */
                if (b == 0) {
                    printf("Cannot divide by zero!\n");
                } else {
                    result = a / b;
                    printf("Result = %.2f\n", result);
                }
                break;
            default:
                /* Should not happen because we guarded above */
                printf("Invalid choice!\n");
        }
    }

    return 0;
}
```

8. **Dry run** (choice `1` add `6` and `4`, then choice `5` exit)

| Step | choice | a | b | result | Output |
|------|--------|---|---|--------|--------|
| 1 | 1 | - | - | - | menu shown |
| 2 | 1 | 6 | 4 | - | reads numbers |
| 3 | 1 | 6 | 4 | 10 | `Result = 10.00` |
| 4 | 5 | 6 | 4 | 10 | `Goodbye!` (loop ends) |

9. **Sample input / output**

```text
===== Calculator =====
1. Add
2. Subtract
3. Multiply
4. Divide
5. Exit
Enter your choice: 1
Enter two numbers: 6 4
Result = 10.00

===== Calculator =====
...
Enter your choice: 4
Enter two numbers: 9 3
Result = 3.00

===== Calculator =====
...
Enter your choice: 5
Goodbye!
```

10. **Watch out!** ⚠️
- Forgetting `break;` in a `case` makes the program "fall through" into the next case and run the wrong maths.
- Always check `b == 0` before dividing, or the program may crash or print garbage.
- Use `%lf` to read a `double` with `scanf`, but `%.2f` (not `%lf`) to print it.
- Without a loop, the calculator would do one sum and quit — the `while (1)` keeps it alive.

11. **Speed (complexity)** — Each menu action does a single calculation, so each round is instant — **O(1)** time and **O(1)** space. The loop just repeats that constant work per user request.

12. **Interview tip** 🎯 — Say "I use a `while` loop plus `switch`, and I always guard divide-by-zero and invalid input" — that one sentence shows you think about edge cases.

---

### Q114 — Menu-driven array operations system

> Companies: Amazon, Deloitte, Capgemini

1. **What is it asking?** — Build a tool with a menu to work on a list of numbers: insert a number, display all numbers, find the largest, and compute the sum. Example: insert `10`, `20`, `5`; choose Display → `10 20 5`; choose Max → `Max = 20`.

2. **Real-life analogy** 💡 — Think of a shelf of numbered boxes 📦. You can put a new toy in the next empty box (insert), look at all the toys (display), find the biggest toy (max), or count all the toys' weights (sum).

3. **New ideas you'll meet here**
   - **Array** — a row of boxes holding many numbers under one name `arr`.
   - **`#define MAX`** — a fixed top size so we never write past the end of the array.
   - **Size counter `n`** — a number that remembers how many boxes are actually used.
   - **for-loop** — repeat once for each box, using an index that counts up.
   - **Functions** — separate helpers (`display`, `findMax`, `findSum`) so `main` stays short.
   - **Bounds check** — refusing to insert when the array is already full.

4. **The plan (in human words)**
   1. Make an array `arr` of capacity `MAX`, and `n = 0` (no numbers yet).
   2. Loop: show the menu and read the choice.
   3. Insert → if there's room, read a number and store it at `arr[n]`, then add 1 to `n`.
   4. Display → walk from index `0` to `n - 1` and print each value.
   5. Max → assume the first is biggest, then check every other; keep the larger.
   6. Sum → start a total at `0` and add every value.
   7. Exit → stop the loop.

5. **Diagram**

```mermaid
flowchart TD
    A["Show menu and read choice"] --> B{"choice ?"}
    B -- insert --> C{"n &lt; MAX ?"}
    C -- yes --> D["Read x, set arr at n to x, n = n plus 1"]
    C -- no --> E["Print array is full"]
    B -- display --> F["Loop i from 0 to n minus 1, print arr at i"]
    B -- max --> G["max = arr at 0, scan rest, keep larger"]
    B -- sum --> H["sum = 0, add every arr at i"]
    B -- exit --> Z["Stop"]
    D --> A
    E --> A
    F --> A
    G --> A
    H --> A
```

```text
Capacity MAX = 100, currently n = 3 used boxes:

Index:   0     1     2     3        ...   99
Value:  [10]  [20]  [ 5]  [ ? ]    (empty from here)
         ^used  ^used ^used  ^next insert goes here (arr[n], n = 3)
```

6. **Build it step by step**

Snippet 1 — the array, the counter, and the insert action:

```c
#include <stdio.h>
#define MAX 100             /* the biggest list we allow */

int arr[MAX];               /* the row of boxes */
int n = 0;                  /* how many boxes are used so far */

/* add one number to the end, if there is room */
void insertValue(int x) {
    if (n < MAX) {          /* bounds check: don't overflow */
        arr[n] = x;         /* place it in the next free box */
        n = n + 1;          /* now one more box is used */
    } else {
        printf("Array is full!\n");
    }
}
```

```text
After insertValue(10), insertValue(20), insertValue(5):
arr = 10 20 5 , n = 3
```

Snippet 2 — display, max, and sum helpers:

```c
void display(void) {
    if (n == 0) { printf("Array is empty.\n"); return; }
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
}

int findMax(void) {
    int max = arr[0];                 /* assume first is biggest */
    for (int i = 1; i < n; i++)
        if (arr[i] > max) max = arr[i]; /* found a bigger one */
    return max;
}

int findSum(void) {
    int sum = 0;
    for (int i = 0; i < n; i++) sum += arr[i]; /* add each value */
    return sum;
}
```

```text
display() -> 10 20 5
findMax() -> 20
findSum() -> 35
```

7. **Full program**

> 📂 Also saved as [`src/day29/q114_menu_array_operations.c`](../src/day29/q114_menu_array_operations.c)

```c
#include <stdio.h>
#define MAX 100   /* largest number of elements we allow */

/* Global so every helper can see the same list and its size */
static int arr[MAX];
static int n = 0;   /* count of elements actually stored */

/* Insert a value at the end, guarding against overflow */
static void insertValue(int x) {
    if (n < MAX) {
        arr[n] = x;
        n = n + 1;
        printf("Inserted %d\n", x);
    } else {
        printf("Array is full! Cannot insert.\n");
    }
}

/* Print every used element */
static void display(void) {
    if (n == 0) {
        printf("Array is empty.\n");
        return;
    }
    printf("Elements: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

/* Return the largest element (caller checks n > 0 first) */
static int findMax(void) {
    int max = arr[0];           /* start by assuming the first is biggest */
    for (int i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];       /* update when we see something bigger */
        }
    }
    return max;
}

/* Return the total of all elements */
static int findSum(void) {
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    return sum;
}

int main(void) {
    int choice, x;

    while (1) {
        printf("\n===== Array Operations =====\n");
        printf("1. Insert\n2. Display\n3. Find Max\n4. Find Sum\n5. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Bye!\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter a number: ");
                if (scanf("%d", &x) != 1) {
                    printf("Invalid number. Bye!\n");
                    return 0;
                }
                insertValue(x);
                break;
            case 2:
                display();
                break;
            case 3:
                if (n == 0) {
                    printf("Array is empty.\n");
                } else {
                    printf("Max = %d\n", findMax());
                }
                break;
            case 4:
                printf("Sum = %d\n", findSum());
                break;
            case 5:
                printf("Goodbye!\n");
                return 0;   /* leave the program */
            default:
                printf("Invalid choice! Pick 1 to 5.\n");
        }
    }

    return 0;
}
```

8. **Dry run** (insert `10`, insert `20`, display, max)

| Step | choice | x | n | arr | Output |
|------|--------|---|---|-----|--------|
| 1 | 1 | 10 | 1 | 10 | `Inserted 10` |
| 2 | 1 | 20 | 2 | 10 20 | `Inserted 20` |
| 3 | 2 | - | 2 | 10 20 | `Elements: 10 20` |
| 4 | 3 | - | 2 | 10 20 | `Max = 20` |

9. **Sample input / output**

```text
===== Array Operations =====
1. Insert
2. Display
3. Find Max
4. Find Sum
5. Exit
Enter your choice: 1
Enter a number: 10
Inserted 10
...
Enter your choice: 1
Enter a number: 20
Inserted 20
...
Enter your choice: 2
Elements: 10 20
...
Enter your choice: 4
Sum = 30
...
Enter your choice: 5
Goodbye!
```

10. **Watch out!** ⚠️
- Always check `n < MAX` before inserting, or you write past the array and corrupt memory.
- Before `findMax`, check `n > 0` — `arr[0]` on an empty array reads a junk value.
- The valid indexes are `0` to `n - 1`, **not** `0` to `MAX` — only `n` boxes are real data.
- Don't forget to increase `n` after inserting, or the next insert overwrites the same box.

11. **Speed (complexity)** — Insert is **O(1)** (one box). Display, Max and Sum each look at every used box once, so they are **O(n)**. Space is **O(MAX)** because the array is pre-sized.

12. **Interview tip** 🎯 — Mention that you keep a separate `n` for "used count" versus `MAX` for "capacity" — interviewers check you never confuse the two.

---

### Q115 — Menu-driven string operations system

> Companies: Microsoft, Adobe, Paytm

1. **What is it asking?** — Build a tool with a menu that works on a word the user types: find its length, reverse it, and convert it to UPPERCASE. Example: type `hello`; choose Length → `5`; choose Reverse → `olleh`; choose Uppercase → `HELLO`.

2. **Real-life analogy** 💡 — Think of letter beads on a string 📿. You can count the beads (length), flip the necklace around (reverse), or swap each lowercase bead for its capital version (uppercase).

3. **New ideas you'll meet here**
   - **String** — a row of characters stored in a `char` array, ending with a hidden `\0` (the "null terminator", a marker meaning *string ends here*).
   - **`fgets`** — a safe way to read a whole line of text without overflowing the buffer.
   - **`strlen`** — a ready-made function from `<string.h>` that counts characters up to `\0`.
   - **ASCII** — every letter has a number code; `'A'` is 65 and `'a'` is 97, so they differ by 32.
   - **`toupper`** — a helper from `<ctype.h>` that turns a lowercase letter into uppercase.
   - **Two-pointer swap** — flip the string by swapping the ends and walking inward.

4. **The plan (in human words)**
   1. Read a line of text into a `char` array `str` using `fgets`.
   2. Strip the trailing newline `\n` that `fgets` leaves behind.
   3. Show the menu and read the choice.
   4. Length → call `strlen(str)` and print it.
   5. Reverse → put one marker at the start and one at the end; swap and walk inward.
   6. Uppercase → loop over each character and replace it with `toupper(...)`.
   7. Exit → stop.

5. **Diagram**

```mermaid
flowchart TD
    A["Read word with fgets, remove newline"] --> B["Show menu and read choice"]
    B --> C{"choice ?"}
    C -- length --> D["Print strlen of str"]
    C -- reverse --> E["left = 0, right = len minus 1, swap and step inward"]
    C -- upper --> F["For each char, char = toupper of char"]
    C -- exit --> Z["Stop"]
    D --> B
    E --> B
    F --> B
```

```text
The word "hello" as a char array (note the hidden \0 at the end):

Index:   0    1    2    3    4    5
Char:   [h]  [e]  [l]  [l]  [o] [\0]
         ^left                ^right (reverse swaps these, then steps inward)
```

6. **Build it step by step**

Snippet 1 — read a line safely and trim the newline:

```c
#include <stdio.h>
#include <string.h>
#define MAX 100

char str[MAX];
printf("Enter a word: ");
fgets(str, MAX, stdin);        /* reads at most MAX-1 chars, very safe */
str[strcspn(str, "\n")] = '\0';/* chop off the trailing newline */
```

```text
You typed: hello
Stored:    h e l l o \0
```

Snippet 2 — reverse with two pointers, and uppercase with toupper:

```c
#include <ctype.h>

void reverseStr(char s[]) {
    int left = 0, right = (int)strlen(s) - 1;
    while (left < right) {
        char tmp = s[left];        /* temporary box so nothing is lost */
        s[left] = s[right];
        s[right] = tmp;
        left++; right--;           /* walk toward the middle */
    }
}

void toUpper(char s[]) {
    for (int i = 0; s[i] != '\0'; i++)
        s[i] = (char)toupper((unsigned char)s[i]); /* capitalise each */
}
```

```text
reverseStr("hello") -> "olleh"
toUpper("hello")    -> "HELLO"
```

7. **Full program**

> 📂 Also saved as [`src/day29/q115_menu_string_operations.c`](../src/day29/q115_menu_string_operations.c)

```c
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define MAX 100   /* longest word (plus room for the null terminator) */

/* Reverse the string in place using two pointers */
static void reverseStr(char s[]) {
    int left = 0;
    int right = (int)strlen(s) - 1;
    while (left < right) {
        char tmp = s[left];   /* hold one end so we don't lose it */
        s[left] = s[right];
        s[right] = tmp;
        left++;
        right--;
    }
}

/* Turn every letter into its uppercase form */
static void toUpperStr(char s[]) {
    for (int i = 0; s[i] != '\0'; i++) {
        /* cast to unsigned char first: that is the safe way to use ctype */
        s[i] = (char)toupper((unsigned char)s[i]);
    }
}

int main(void) {
    char str[MAX];
    char work[MAX];   /* a copy we can change without losing the original */
    int choice;

    printf("Enter a word: ");
    if (fgets(str, MAX, stdin) == NULL) {
        printf("No input. Bye!\n");
        return 0;
    }
    /* fgets keeps the newline; replace it with the null terminator */
    str[strcspn(str, "\n")] = '\0';

    while (1) {
        printf("\n===== String Operations =====\n");
        printf("Current word: %s\n", str);
        printf("1. Length\n2. Reverse\n3. Uppercase\n4. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Bye!\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Length = %zu\n", strlen(str));
                break;
            case 2:
                strcpy(work, str);   /* work on a copy */
                reverseStr(work);
                printf("Reversed = %s\n", work);
                break;
            case 3:
                strcpy(work, str);
                toUpperStr(work);
                printf("Uppercase = %s\n", work);
                break;
            case 4:
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice! Pick 1 to 4.\n");
        }
    }

    return 0;
}
```

8. **Dry run** (word `hello`, choices length then reverse)

| Step | choice | str | work | Output |
|------|--------|-----|------|--------|
| 1 | 1 | hello | - | `Length = 5` |
| 2 | 2 | hello | olleh | `Reversed = olleh` |
| 3 | 3 | hello | HELLO | `Uppercase = HELLO` |
| 4 | 4 | hello | - | `Goodbye!` |

9. **Sample input / output**

```text
Enter a word: hello

===== String Operations =====
Current word: hello
1. Length
2. Reverse
3. Uppercase
4. Exit
Enter your choice: 1
Length = 5
...
Enter your choice: 2
Reversed = olleh
...
Enter your choice: 3
Uppercase = HELLO
...
Enter your choice: 4
Goodbye!
```

10. **Watch out!** ⚠️
- `fgets` leaves a `\n` at the end — always trim it with `strcspn`, or your word "ends" with an invisible newline.
- Pass `unsigned char` to `toupper` (via a cast) — passing a plain `char` can be undefined behaviour for some values.
- Reverse the string **in a copy** if you want to keep showing the original word.
- Use `%zu` to print `strlen`'s result (it returns a `size_t`), not `%d`.

11. **Speed (complexity)** — Length, Reverse and Uppercase each walk through the word once, so each is **O(n)** where `n` is the word length. Extra space is **O(n)** for the working copy.

12. **Interview tip** 🎯 — Say "I read with `fgets` not `scanf("%s")` so spaces and buffer overflow are handled safely" — it signals security awareness.

---

### Q116 — Inventory management system

> Companies: TCS, Accenture, Cognizant

1. **What is it asking?** — Build a tiny shop system that stores products (each has a name, price, and quantity). The menu lets you add a product, display all products, and search for one by name. Example: add `Pen 10.00 50`; Display → shows `Pen | 10.00 | 50`; Search `Pen` → found.

2. **Real-life analogy** 💡 — It's like a shopkeeper's register book 📒. Each line holds one product's name, its price, and how many are in stock. You can add a new line, read the whole page, or flip through to find one product.

3. **New ideas you'll meet here**
   - **`struct`** — a custom box that groups several different fields (name, price, quantity) into one unit called `Product`.
   - **Array of structs** — a row of these product boxes, so we can hold many products.
   - **`.` (dot) access** — how you reach a field inside a struct, like `p.price`.
   - **`strcmp`** — compares two strings; returns `0` when they are exactly equal.
   - **`float`** — a number type for prices with decimals.
   - **Linear search** — checking products one by one until you find a name match.

4. **The plan (in human words)**
   1. Define a `struct Product` with `name`, `price`, and `quantity`.
   2. Make an array of `Product` (capacity `MAX`) and a counter `count = 0`.
   3. Loop: show the menu and read the choice.
   4. Add → if there's room, read name, price, quantity into `inventory[count]`, then `count++`.
   5. Display → loop through all products and print each field in a neat row.
   6. Search → read a name, scan every product, compare with `strcmp`; print if found.
   7. Exit → stop.

5. **Diagram**

```mermaid
flowchart TD
    A["Show menu and read choice"] --> B{"choice ?"}
    B -- add --> C{"count &lt; MAX ?"}
    C -- yes --> D["Read name, price, qty into inventory at count, count = count plus 1"]
    C -- no --> E["Print inventory is full"]
    B -- display --> F["Loop i from 0 to count minus 1, print each product"]
    B -- search --> G["Read target, scan with strcmp, print if found"]
    B -- exit --> Z["Stop"]
    D --> A
    E --> A
    F --> A
    G --> A
```

```text
Array of structs, count = 2 used slots:

 index 0:  name="Pen"     price=10.00  qty=50
 index 1:  name="Pencil"  price= 5.00  qty=80
 index 2:  (empty -> next add lands here, inventory[count])
```

6. **Build it step by step**

Snippet 1 — define the struct and the inventory array:

```c
#include <stdio.h>
#include <string.h>
#define MAX 100

/* a Product groups three different facts under one name */
typedef struct {
    char name[50];
    float price;
    int quantity;
} Product;

Product inventory[MAX];   /* a row of product boxes */
int count = 0;            /* how many products are stored */
```

```text
Empty to start: count = 0
```

Snippet 2 — add a product and display all:

```c
void addProduct(void) {
    if (count >= MAX) { printf("Inventory full!\n"); return; }
    printf("Name: ");     scanf("%49s", inventory[count].name);
    printf("Price: ");    scanf("%f", &inventory[count].price);
    printf("Quantity: "); scanf("%d", &inventory[count].quantity);
    count++;              /* one more product stored */
}

void displayAll(void) {
    for (int i = 0; i < count; i++)
        printf("%-10s | %8.2f | %5d\n",
               inventory[i].name, inventory[i].price, inventory[i].quantity);
}
```

```text
After adding Pen 10.00 50:
Pen        |    10.00 |    50
```

7. **Full program**

> 📂 Also saved as [`src/day29/q116_inventory_management.c`](../src/day29/q116_inventory_management.c)

```c
#include <stdio.h>
#include <string.h>
#define MAX 100   /* most products we can store */

/* Group a product's three facts together under one type name */
typedef struct {
    char name[50];   /* product name (one word, up to 49 chars) */
    float price;     /* price with decimals */
    int quantity;    /* how many are in stock */
} Product;

static Product inventory[MAX]; /* the shelf of products */
static int count = 0;          /* how many slots are used */

/* Add one product to the next free slot */
static void addProduct(void) {
    if (count >= MAX) {
        printf("Inventory is full! Cannot add.\n");
        return;
    }
    printf("Enter product name: ");
    /* %49s stops at 49 chars so the 50-char name buffer never overflows */
    if (scanf("%49s", inventory[count].name) != 1) return;
    printf("Enter price: ");
    if (scanf("%f", &inventory[count].price) != 1) return;
    printf("Enter quantity: ");
    if (scanf("%d", &inventory[count].quantity) != 1) return;
    count++;
    printf("Product added!\n");
}

/* Print every stored product in a neat table */
static void displayAll(void) {
    if (count == 0) {
        printf("Inventory is empty.\n");
        return;
    }
    printf("%-12s %10s %8s\n", "NAME", "PRICE", "QTY");
    for (int i = 0; i < count; i++) {
        printf("%-12s %10.2f %8d\n",
               inventory[i].name,
               inventory[i].price,
               inventory[i].quantity);
    }
}

/* Find a product by exact name using linear search */
static void searchProduct(void) {
    char target[50];
    printf("Enter name to search: ");
    if (scanf("%49s", target) != 1) return;

    for (int i = 0; i < count; i++) {
        /* strcmp returns 0 when the two names match exactly */
        if (strcmp(inventory[i].name, target) == 0) {
            printf("Found: %s | Price = %.2f | Qty = %d\n",
                   inventory[i].name,
                   inventory[i].price,
                   inventory[i].quantity);
            return;   /* stop once found */
        }
    }
    printf("Product '%s' not found.\n", target);
}

int main(void) {
    int choice;

    while (1) {
        printf("\n===== Inventory Management =====\n");
        printf("1. Add Product\n2. Display All\n3. Search\n4. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Bye!\n");
            break;
        }

        switch (choice) {
            case 1: addProduct();    break;
            case 2: displayAll();    break;
            case 3: searchProduct(); break;
            case 4:
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice! Pick 1 to 4.\n");
        }
    }

    return 0;
}
```

8. **Dry run** (add `Pen 10.00 50`, display, search `Pen`)

| Step | choice | count | inventory[0] | Output |
|------|--------|-------|--------------|--------|
| 1 | 1 | 1 | Pen, 10.00, 50 | `Product added!` |
| 2 | 2 | 1 | Pen, 10.00, 50 | table with `Pen` row |
| 3 | 3 | 1 | Pen, 10.00, 50 | `Found: Pen | Price = 10.00 | Qty = 50` |
| 4 | 4 | 1 | Pen, 10.00, 50 | `Goodbye!` |

9. **Sample input / output**

```text
===== Inventory Management =====
1. Add Product
2. Display All
3. Search
4. Exit
Enter your choice: 1
Enter product name: Pen
Enter price: 10.00
Enter quantity: 50
Product added!
...
Enter your choice: 2
NAME            PRICE      QTY
Pen              10.00       50
...
Enter your choice: 3
Enter name to search: Pen
Found: Pen | Price = 10.00 | Qty = 50
...
Enter your choice: 4
Goodbye!
```

10. **Watch out!** ⚠️
- Use `%49s` (not plain `%s`) when reading into the 50-char name, or a long name overflows the buffer.
- `strcmp` returns `0` for a match — beginners often write `if (strcmp(...))` which is true when they **differ**.
- Reach struct fields with the dot: `inventory[i].price` — forgetting the `.` field name is a common error.
- Check `count < MAX` before adding, just like with plain arrays.

11. **Speed (complexity)** — Add is **O(1)**. Display visits every product, so **O(n)**. Search uses linear search, so up to **O(n)** comparisons. Space is **O(MAX)** for the pre-sized array of structs.

12. **Interview tip** 🎯 — Mention "I'd grow this to update/delete and persist to a file" — showing you see the natural next features impresses interviewers.

---

## ✅ Recap

- A **menu-driven program** = a `while` loop + a `switch` that runs an action per choice and repeats until Exit. 🔁
- Today's four toolkits reused everything from the course: **functions** keep `main` tidy, **arrays** hold many numbers, **strings** are `char` arrays ending in `\0`, and **structs** group mixed data.
- Always **guard inputs**: check `scanf` succeeded, never divide by zero, never write past `MAX`, and use `%49s` to read names safely.
- Complexity is mostly **O(1)** per simple action and **O(n)** when you scan all elements.

Next: [Day 30](../docs/day30.md) — the grand finale! 🏁
