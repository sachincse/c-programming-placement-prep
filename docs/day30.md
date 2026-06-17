# Day 30 — Capstone mini projects (arrays + strings + functions + structs)

Welcome to the final day! 🎉 Today we put together everything you have learned — arrays (boxes that hold many values), strings (words made of letters), functions (named helpers), and structs (a way to bundle related info into one neat package). We will build four small but complete "menu-driven" programs, exactly the kind interviewers love to ask in placement rounds.

## 🎯 What you'll learn today

- **struct** — a custom box that holds several related pieces of info together (like a name + marks + roll number for one student).
- **array of structs** — many such boxes lined up in a row.
- **menu-driven program** — a program that shows choices and keeps running until you pick "Exit".
- **functions** — small named helpers so the big program stays tidy.
- **strings inside structs** — storing words (like names and titles) safely.
- **searching and looping** — walking through all records to find or show things.
- **fixed capacity with `#define MAX`** — deciding how many records we can hold before we start.

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q117 | Create student record system using arrays and strings | Amazon, Deloitte, Capgemini | [`src/day30/q117_student_record_arrays_strings.c`](../src/day30/q117_student_record_arrays_strings.c) |
| Q118 | Create mini library system | TCS, Accenture, Cognizant | [`src/day30/q118_mini_library_system.c`](../src/day30/q118_mini_library_system.c) |
| Q119 | Create mini employee management system | TCS, Accenture, Cognizant | [`src/day30/q119_mini_employee_management.c`](../src/day30/q119_mini_employee_management.c) |
| Q120 | Develop complete mini project using arrays, strings and functions | Amazon, Deloitte, Capgemini | [`src/day30/q120_complete_mini_project.c`](../src/day30/q120_complete_mini_project.c) |

---

### Q117 — Create student record system using arrays and strings

> Companies: Amazon, Deloitte, Capgemini

1. **What is it asking?** — Build a tiny program that stores students (each student has a name, a roll number, and marks), then lets you add a student, show all students, and find the topper. Example: you add "Asha" with marks 88 and "Ravi" with marks 91 → "Show all" prints both → "Topper" prints Ravi.

2. **Real-life analogy** 💡 — Think of a classroom register. Each row is one student with their name and marks written next to it. We are just keeping that register inside the computer.

3. **New ideas you'll meet here**
   - **struct** — a custom box; here one box (`Student`) holds a name, a roll number, and marks all together.
   - **array of structs** — a shelf of those boxes, one per student.
   - **string field** — a word (the name) stored inside the box as a row of letters ending with a hidden stop marker.
   - **for-loop** — repeat an action once for each student.
   - **scanf with %s and %d** — read a word and read a number from the keyboard.
   - **passing arrays to functions** — handing the whole shelf to a helper so it can work on it.

4. **The plan (in human words)**
   1. Decide a maximum number of students with `#define MAX 100`.
   2. Make a `Student` struct with name, roll, and marks.
   3. Keep an array of `Student` and a counter `count` that says how many we have so far.
   4. Show a menu: 1 Add, 2 Show all, 3 Topper, 4 Exit.
   5. Add → if there is room, read one student into the next slot and increase `count`.
   6. Show all → loop and print every student.
   7. Topper → loop, remember the index with the highest marks, then print that one.
   8. Repeat until the user chooses Exit.

5. **Diagram**

```mermaid
flowchart TD
    A["Start, count = 0"] --> B["Show menu"]
    B --> C{"choice ?"}
    C -- "1 Add" --> D{"count &lt; MAX ?"}
    D -- yes --> E["Read student into slot count, count = count + 1"]
    D -- no --> F["Print full"]
    C -- "2 Show" --> G["Loop print each student"]
    C -- "3 Topper" --> H["Loop find max marks, print it"]
    C -- "4 Exit" --> I["Stop"]
    E --> B
    F --> B
    G --> B
    H --> B
```

```text
Array of Student structs (count = 2):

 index:     0                 1                 2 ... (empty)
        +-----------+    +-----------+    +-----------+
 name:  | "Asha"    |    | "Ravi"    |    |    ???    |
 roll:  |    1      |    |    2      |    |    ???    |
 marks: |   88      |    |   91      |    |    ???    |
        +-----------+    +-----------+    +-----------+
```

6. **Build it step by step**

First, define the box (struct) and a place to store many of them.

```c
#include <stdio.h>

#define MAX 100              // most students we can hold

// A struct is a custom box that groups related info together.
typedef struct {
    char name[50];           // the student's name (a word)
    int roll;                // roll number
    int marks;               // marks out of 100
} Student;
```

State so far: we have a blueprint `Student` and we can make an array `Student list[MAX];` plus an `int count = 0;`.

Next, a helper to add one student into the next free slot.

```c
// Adds one student. Returns the new count.
int addStudent(Student list[], int count) {
    if (count >= MAX) {                 // guard: don't overflow the array
        printf("Sorry, the list is full!\n");
        return count;
    }
    printf("Enter name: ");
    scanf("%49s", list[count].name);    // %49s stops at 49 chars (room for stop marker)
    printf("Enter roll: ");
    scanf("%d", &list[count].roll);
    printf("Enter marks: ");
    scanf("%d", &list[count].marks);
    return count + 1;                   // one more student now
}
```

If we add "Asha", 1, 88 when count was 0, the function returns 1 and slot 0 now holds Asha.

```text
After one add:
list[0] = { name="Asha", roll=1, marks=88 }
count   = 1
```

Now a helper to print everyone and a helper to find the topper.

```c
void showAll(const Student list[], int count) {
    if (count == 0) { printf("No students yet.\n"); return; }
    for (int i = 0; i < count; i++) {   // visit each student once
        printf("%d) %s  roll=%d  marks=%d\n",
               i + 1, list[i].name, list[i].roll, list[i].marks);
    }
}

void showTopper(const Student list[], int count) {
    if (count == 0) { printf("No students yet.\n"); return; }
    int best = 0;                       // assume first is best, then check rest
    for (int i = 1; i < count; i++) {
        if (list[i].marks > list[best].marks) best = i;
    }
    printf("Topper: %s with %d marks\n", list[best].name, list[best].marks);
}
```

With Asha(88) and Ravi(91), `showTopper` walks the list, `best` ends at index 1, and it prints Ravi.

7. **Full program**

> 📂 Also saved as [`src/day30/q117_student_record_arrays_strings.c`](../src/day30/q117_student_record_arrays_strings.c)

```c
#include <stdio.h>

#define MAX 100              // most students we can hold

// A struct is a custom box that groups related info together.
typedef struct {
    char name[50];           // the student's name (a word)
    int roll;                // roll number
    int marks;               // marks out of 100
} Student;

// Adds one student into the next free slot. Returns the new count.
int addStudent(Student list[], int count) {
    if (count >= MAX) {                 // guard so we never write past the array
        printf("Sorry, the list is full!\n");
        return count;
    }
    printf("Enter name: ");
    scanf("%49s", list[count].name);    // %49s keeps room for the hidden stop marker
    printf("Enter roll: ");
    scanf("%d", &list[count].roll);
    printf("Enter marks: ");
    scanf("%d", &list[count].marks);
    return count + 1;                   // one more student now
}

// Prints every student. const = we only read, never change.
void showAll(const Student list[], int count) {
    if (count == 0) { printf("No students yet.\n"); return; }
    for (int i = 0; i < count; i++) {
        printf("%d) %s  roll=%d  marks=%d\n",
               i + 1, list[i].name, list[i].roll, list[i].marks);
    }
}

// Finds and prints the student with the highest marks.
void showTopper(const Student list[], int count) {
    if (count == 0) { printf("No students yet.\n"); return; }
    int best = 0;                       // start by assuming the first is best
    for (int i = 1; i < count; i++) {
        if (list[i].marks > list[best].marks) best = i;
    }
    printf("Topper: %s with %d marks\n", list[best].name, list[best].marks);
}

int main(void) {
    Student list[MAX];                  // our shelf of student boxes
    int count = 0;                      // how many students we have so far
    int choice;

    do {
        printf("\n--- Student Record System ---\n");
        printf("1. Add student\n2. Show all\n3. Show topper\n4. Exit\n");
        printf("Choose: ");
        if (scanf("%d", &choice) != 1) break;   // stop if input is not a number

        if (choice == 1)      count = addStudent(list, count);
        else if (choice == 2) showAll(list, count);
        else if (choice == 3) showTopper(list, count);
        else if (choice == 4) printf("Bye!\n");
        else                  printf("Invalid choice, try again.\n");
    } while (choice != 4);

    return 0;
}
```

8. **Dry run** (we add Asha 88, add Ravi 91, then ask for topper)

| Step | choice | count | what happens | output |
|------|--------|-------|--------------|--------|
| 1 | 1 | 0 → 1 | read Asha, roll 1, marks 88 into slot 0 | (prompts) |
| 2 | 1 | 1 → 2 | read Ravi, roll 2, marks 91 into slot 1 | (prompts) |
| 3 | 2 | 2 | showAll loops slots 0,1 | prints Asha and Ravi |
| 4 | 3 | 2 | best starts 0, 91>88 so best=1 | Topper: Ravi with 91 marks |
| 5 | 4 | 2 | exit | Bye! |

9. **Sample input / output**

```text
--- Student Record System ---
1. Add student
2. Show all
3. Show topper
4. Exit
Choose: 1
Enter name: Asha
Enter roll: 1
Enter marks: 88

--- Student Record System ---
Choose: 1
Enter name: Ravi
Enter roll: 2
Enter marks: 91

--- Student Record System ---
Choose: 3
Topper: Ravi with 91 marks

--- Student Record System ---
Choose: 4
Bye!
```

10. **Watch out!** ⚠️
    - Use `%49s` (not plain `%s`) for the name so a long name cannot overflow the 50-char box.
    - For numbers use `&list[count].roll` (the `&` gives scanf the address to write into). Forgetting `&` is a classic crash.
    - `%s` does NOT need `&` because an array name is already an address.
    - Always check `count >= MAX` before adding, or you write past the shelf.

11. **Speed (complexity)** — Adding is instant (we drop into one slot) — O(1). Showing all and finding the topper each look at every student once — O(n). Memory is one array of MAX boxes — O(MAX), here O(1) extra beyond storage.

12. **Interview tip** 🎯 — Say "I use an array of structs plus a `count`, and pass `const` arrays to read-only helpers" — it shows clean design.

---

### Q118 — Create mini library system

> Companies: TCS, Accenture, Cognizant

1. **What is it asking?** — Build a small library manager. Each book has a title, an id, and a flag saying whether it is issued (borrowed) or available. You can add a book, list all books, issue a book, and return it. Example: add "C Basics" (id 10) → issue id 10 → its status becomes "Issued".

2. **Real-life analogy** 💡 — Like the librarian's desk: every book has a card. When you borrow it, she flips the card to "out". When you bring it back, she flips it to "in".

3. **New ideas you'll meet here**
   - **struct with a flag** — the box holds a small yes/no value (`issued`: 0 means available, 1 means borrowed).
   - **search by id** — loop the shelf to find the book whose id matches.
   - **returning an index** — a helper hands back the position of the found book, or -1 if not found.
   - **updating a field** — change `issued` from 0 to 1 (issue) or 1 to 0 (return).
   - **ternary `? :`** — a short way to pick one of two words to print.

4. **The plan (in human words)**
   1. `#define MAX 100` and a `Book` struct: title, id, issued.
   2. Keep an array of books and a `count`.
   3. Helper `findById` returns the index of a matching id or -1.
   4. Menu: Add, List, Issue, Return, Exit.
   5. Issue → find the book; if found and available, set issued = 1; else complain.
   6. Return → find the book; if found and issued, set issued = 0; else complain.

5. **Diagram**

```mermaid
flowchart TD
    A["Start"] --> B["Show menu"]
    B --> C{"choice ?"}
    C -- "Issue" --> D["findById"]
    D --> E{"found and available ?"}
    E -- yes --> F["set issued = 1"]
    E -- no --> G["Print cannot issue"]
    C -- "Return" --> H["findById"]
    H --> I{"found and issued ?"}
    I -- yes --> J["set issued = 0"]
    I -- no --> K["Print cannot return"]
    C -- "Exit" --> L["Stop"]
    F --> B
    G --> B
    J --> B
    K --> B
```

```text
Array of Book structs (count = 2):

 index:      0                       1
        +------------------+    +------------------+
 title: | "C Basics"       |    | "Data Structs"   |
 id:    |     10           |    |     11           |
 issued:|      1 (out)     |    |      0 (in)      |
        +------------------+    +------------------+
```

6. **Build it step by step**

The book box and the finder helper.

```c
#include <stdio.h>

#define MAX 100

typedef struct {
    char title[60];   // the book's title
    int id;           // a unique number for the book
    int issued;       // 0 = available, 1 = issued (borrowed)
} Book;

// Returns the index of the book with this id, or -1 if not found.
int findById(const Book lib[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (lib[i].id == id) return i;   // found it, hand back the position
    }
    return -1;                           // -1 means "not here"
}
```

If the shelf has ids 10 and 11, `findById(lib, 2, 11)` returns 1; `findById(lib, 2, 99)` returns -1.

Adding a book starts every book as available.

```c
int addBook(Book lib[], int count) {
    if (count >= MAX) { printf("Library full!\n"); return count; }
    printf("Enter title: ");
    scanf("%59s", lib[count].title);     // one word title (no spaces) for simplicity
    printf("Enter id: ");
    scanf("%d", &lib[count].id);
    lib[count].issued = 0;               // brand-new entry is available
    return count + 1;
}
```

```text
After adding "C_Basics" id 10:
lib[0] = { title="C_Basics", id=10, issued=0 }   (available)
count  = 1
```

Issue and return just flip the flag after finding the book.

```c
void issueBook(Book lib[], int count, int id) {
    int i = findById(lib, count, id);
    if (i == -1)            printf("No book with id %d\n", id);
    else if (lib[i].issued) printf("Already issued!\n");
    else { lib[i].issued = 1; printf("Issued '%s'\n", lib[i].title); }
}

void returnBook(Book lib[], int count, int id) {
    int i = findById(lib, count, id);
    if (i == -1)             printf("No book with id %d\n", id);
    else if (!lib[i].issued) printf("That book was not issued.\n");
    else { lib[i].issued = 0; printf("Returned '%s'\n", lib[i].title); }
}
```

Issuing id 10 sets `lib[0].issued = 1` and prints `Issued 'C_Basics'`.

7. **Full program**

> 📂 Also saved as [`src/day30/q118_mini_library_system.c`](../src/day30/q118_mini_library_system.c)

```c
#include <stdio.h>

#define MAX 100

typedef struct {
    char title[60];   // the book's title (one word, no spaces, for simple input)
    int id;           // a unique number for the book
    int issued;       // 0 = available, 1 = issued (borrowed)
} Book;

// Returns the index of the book with this id, or -1 if not found.
int findById(const Book lib[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (lib[i].id == id) return i;   // found, hand back the position
    }
    return -1;                           // -1 means "not here"
}

int addBook(Book lib[], int count) {
    if (count >= MAX) { printf("Library full!\n"); return count; }
    printf("Enter title (no spaces): ");
    scanf("%59s", lib[count].title);
    printf("Enter id: ");
    scanf("%d", &lib[count].id);
    lib[count].issued = 0;               // a new book starts available
    return count + 1;
}

void listBooks(const Book lib[], int count) {
    if (count == 0) { printf("No books yet.\n"); return; }
    for (int i = 0; i < count; i++) {
        // The ? : picks "Issued" or "Available" based on the flag.
        printf("id=%d  '%s'  [%s]\n",
               lib[i].id, lib[i].title,
               lib[i].issued ? "Issued" : "Available");
    }
}

void issueBook(Book lib[], int count, int id) {
    int i = findById(lib, count, id);
    if (i == -1)            printf("No book with id %d\n", id);
    else if (lib[i].issued) printf("Already issued!\n");
    else { lib[i].issued = 1; printf("Issued '%s'\n", lib[i].title); }
}

void returnBook(Book lib[], int count, int id) {
    int i = findById(lib, count, id);
    if (i == -1)             printf("No book with id %d\n", id);
    else if (!lib[i].issued) printf("That book was not issued.\n");
    else { lib[i].issued = 0; printf("Returned '%s'\n", lib[i].title); }
}

int main(void) {
    Book lib[MAX];
    int count = 0;
    int choice, id;

    do {
        printf("\n--- Mini Library ---\n");
        printf("1. Add book\n2. List books\n3. Issue\n4. Return\n5. Exit\n");
        printf("Choose: ");
        if (scanf("%d", &choice) != 1) break;

        if (choice == 1) count = addBook(lib, count);
        else if (choice == 2) listBooks(lib, count);
        else if (choice == 3) {
            printf("Enter id to issue: ");
            if (scanf("%d", &id) == 1) issueBook(lib, count, id);
        } else if (choice == 4) {
            printf("Enter id to return: ");
            if (scanf("%d", &id) == 1) returnBook(lib, count, id);
        } else if (choice == 5) printf("Bye!\n");
        else printf("Invalid choice.\n");
    } while (choice != 5);

    return 0;
}
```

8. **Dry run** (add C_Basics id 10, issue 10, list)

| Step | choice | id | action | issued of slot 0 | output |
|------|--------|----|--------|------------------|--------|
| 1 | 1 | — | add C_Basics id 10 | 0 | (prompts) |
| 2 | 3 | 10 | findById → 0, available → set issued=1 | 1 | Issued 'C_Basics' |
| 3 | 3 | 10 | findById → 0, already issued | 1 | Already issued! |
| 4 | 2 | — | list | 1 | id=10 'C_Basics' [Issued] |
| 5 | 5 | — | exit | 1 | Bye! |

9. **Sample input / output**

```text
--- Mini Library ---
Choose: 1
Enter title (no spaces): C_Basics
Enter id: 10

--- Mini Library ---
Choose: 3
Enter id to issue: 10
Issued 'C_Basics'

--- Mini Library ---
Choose: 2
id=10  'C_Basics'  [Issued]

--- Mini Library ---
Choose: 5
Bye!
```

10. **Watch out!** ⚠️
    - `%s` reads only up to the first space, so use one-word titles (or learn `fgets` later for full lines).
    - Don't forget to set `issued = 0` when adding — uninitialised values can show garbage status.
    - When issuing, check it isn't already issued; when returning, check it actually was issued.
    - `findById` returning -1 must be handled before you use the index, or you read a wrong slot.

11. **Speed (complexity)** — Each search walks the shelf once, so issue/return/find are O(n). Adding is O(1). Memory is O(MAX) for the array.

12. **Interview tip** 🎯 — Mention that one reusable `findById` helper keeps issue, return, and search consistent — "don't repeat yourself."

---

### Q119 — Create mini employee management system

> Companies: TCS, Accenture, Cognizant

1. **What is it asking?** — Build a small HR tool. Each employee has a name, an id, and a salary. You can add an employee, list everyone, search by id, and give a raise (increase salary by a percent). Example: add "Meena" id 5 salary 40000 → raise id 5 by 10% → salary becomes 44000.

2. **Real-life analogy** 💡 — Like a payroll notebook: each line is one worker with their pay. To give a raise, you find their line and write a bigger number.

3. **New ideas you'll meet here**
   - **float field** — salary stored as a number with decimals.
   - **struct + array** — many employee boxes again (the same pattern as before — that is the point of capstone day!).
   - **search returning index** — reuse the "-1 means not found" idea.
   - **percent math** — new salary = old + old times percent divided by 100.
   - **passing by pointer to change a struct** — handing a helper the address of one employee so it can edit their salary.

4. **The plan (in human words)**
   1. `#define MAX 100` and an `Employee` struct: name, id, salary.
   2. Array of employees plus `count`.
   3. `findById` returns the index or -1.
   4. Menu: Add, List, Search, Raise, Exit.
   5. Raise → find the employee; if found, multiply salary up by the percent.

5. **Diagram**

```mermaid
flowchart TD
    A["Start"] --> B["Show menu"]
    B --> C{"choice ?"}
    C -- "Raise" --> D["findById"]
    D --> E{"found ?"}
    E -- yes --> F["salary = salary + salary times pct div 100"]
    E -- no --> G["Print not found"]
    C -- "Search" --> H["findById then print or not found"]
    C -- "Exit" --> I["Stop"]
    F --> B
    G --> B
    H --> B
```

```text
Array of Employee structs (count = 2):

 index:       0                      1
        +-------------------+   +-------------------+
 name:  | "Meena"           |   | "Karan"           |
 id:    |     5             |   |     6             |
 salary:|   40000.00        |   |   52000.00        |
        +-------------------+   +-------------------+
```

6. **Build it step by step**

Employee box and finder.

```c
#include <stdio.h>

#define MAX 100

typedef struct {
    char name[50];
    int id;
    float salary;       // pay, can have decimals
} Employee;

int findById(const Employee emp[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (emp[i].id == id) return i;
    }
    return -1;
}
```

Adding an employee.

```c
int addEmployee(Employee emp[], int count) {
    if (count >= MAX) { printf("Staff list full!\n"); return count; }
    printf("Enter name: ");
    scanf("%49s", emp[count].name);
    printf("Enter id: ");
    scanf("%d", &emp[count].id);
    printf("Enter salary: ");
    scanf("%f", &emp[count].salary);     // %f reads a float
    return count + 1;
}
```

```text
After adding Meena id 5 salary 40000:
emp[0] = { name="Meena", id=5, salary=40000.00 }
count  = 1
```

Raise uses a pointer so the helper edits the real employee in the array.

```c
// e points to one employee; *e is that employee, so we can change it.
void giveRaise(Employee *e, float pct) {
    e->salary = e->salary + e->salary * pct / 100.0f;  // -> reaches inside via pointer
}
```

Calling `giveRaise(&emp[0], 10)` changes Meena's 40000 into 44000 right inside the array.

7. **Full program**

> 📂 Also saved as [`src/day30/q119_mini_employee_management.c`](../src/day30/q119_mini_employee_management.c)

```c
#include <stdio.h>

#define MAX 100

typedef struct {
    char name[50];
    int id;
    float salary;       // pay, can have decimals
} Employee;

// Returns the index of the employee with this id, or -1 if not found.
int findById(const Employee emp[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (emp[i].id == id) return i;
    }
    return -1;
}

int addEmployee(Employee emp[], int count) {
    if (count >= MAX) { printf("Staff list full!\n"); return count; }
    printf("Enter name: ");
    scanf("%49s", emp[count].name);
    printf("Enter id: ");
    scanf("%d", &emp[count].id);
    printf("Enter salary: ");
    scanf("%f", &emp[count].salary);     // %f reads a float
    return count + 1;
}

void listEmployees(const Employee emp[], int count) {
    if (count == 0) { printf("No employees yet.\n"); return; }
    for (int i = 0; i < count; i++) {
        printf("id=%d  %s  salary=%.2f\n",
               emp[i].id, emp[i].name, emp[i].salary);
    }
}

// e points to one employee, so changes here affect the real array slot.
void giveRaise(Employee *e, float pct) {
    e->salary = e->salary + e->salary * pct / 100.0f;
}

int main(void) {
    Employee emp[MAX];
    int count = 0;
    int choice, id;

    do {
        printf("\n--- Employee Management ---\n");
        printf("1. Add\n2. List\n3. Search by id\n4. Give raise\n5. Exit\n");
        printf("Choose: ");
        if (scanf("%d", &choice) != 1) break;

        if (choice == 1) count = addEmployee(emp, count);
        else if (choice == 2) listEmployees(emp, count);
        else if (choice == 3) {
            printf("Enter id: ");
            if (scanf("%d", &id) == 1) {
                int i = findById(emp, count, id);
                if (i == -1) printf("Not found.\n");
                else printf("Found: %s salary=%.2f\n", emp[i].name, emp[i].salary);
            }
        } else if (choice == 4) {
            float pct;
            printf("Enter id: ");
            if (scanf("%d", &id) != 1) continue;
            printf("Enter raise percent: ");
            if (scanf("%f", &pct) != 1) continue;
            int i = findById(emp, count, id);
            if (i == -1) printf("Not found.\n");
            else { giveRaise(&emp[i], pct); printf("New salary=%.2f\n", emp[i].salary); }
        } else if (choice == 5) printf("Bye!\n");
        else printf("Invalid choice.\n");
    } while (choice != 5);

    return 0;
}
```

8. **Dry run** (add Meena id 5 salary 40000, raise id 5 by 10)

| Step | choice | id | pct | action | salary slot 0 | output |
|------|--------|----|-----|--------|----------------|--------|
| 1 | 1 | — | — | add Meena | 40000.00 | (prompts) |
| 2 | 4 | 5 | 10 | findById→0, raise: 40000 + 4000 | 44000.00 | New salary=44000.00 |
| 3 | 3 | 5 | — | findById→0, print | 44000.00 | Found: Meena salary=44000.00 |
| 4 | 5 | — | — | exit | 44000.00 | Bye! |

9. **Sample input / output**

```text
--- Employee Management ---
Choose: 1
Enter name: Meena
Enter id: 5
Enter salary: 40000

--- Employee Management ---
Choose: 4
Enter id: 5
Enter raise percent: 10
New salary=44000.00

--- Employee Management ---
Choose: 3
Enter id: 5
Found: Meena salary=44000.00

--- Employee Management ---
Choose: 5
Bye!
```

10. **Watch out!** ⚠️
    - Use `%f` for reading a `float` and `%.2f` for printing two decimals; mixing `%d` with a float prints garbage.
    - Use `100.0f` (a float) in the math, not `100`, so the division keeps decimals.
    - `giveRaise(&emp[i], pct)` needs the `&` — that is what lets the helper change the real slot.
    - Inside the function use `e->salary` (arrow) because `e` is a pointer, not a plain struct.

11. **Speed (complexity)** — Search and raise both find first via a single loop, so O(n); add is O(1); listing is O(n). Memory is O(MAX).

12. **Interview tip** 🎯 — Say "I pass a pointer to the struct so the function mutates the real record" — interviewers want to hear you understand pass-by-value vs pass-by-pointer.

---

### Q120 — Develop complete mini project using arrays, strings and functions

> Companies: Amazon, Deloitte, Capgemini

1. **What is it asking?** — Tie everything together in one "Contact Book" project: store contacts (name + phone), and offer add, list, search by name, delete by name, and count — all built from small functions over an array of structs and strings. Example: add "Asha"/"99999" and "Ravi"/"88888" → search "Ravi" → shows his phone → delete "Asha" → list shows only Ravi.

2. **Real-life analogy** 💡 — Exactly like the contacts app in your phone: add a friend, look them up, or delete them.

3. **New ideas you'll meet here**
   - **strcmp** — a tool from `<string.h>` that compares two words; it returns 0 when the words are equal.
   - **delete by shifting** — to remove slot i, slide everyone after it one step left, then shrink `count`.
   - **search returning index** — reuse the "-1 means not found" pattern once more.
   - **many small functions** — each menu action is its own tidy helper.
   - **strings in structs** — the name and phone are both words stored inside the box.

4. **The plan (in human words)**
   1. `#define MAX 100` and a `Contact` struct: name, phone (both strings).
   2. Array of contacts plus `count`.
   3. `findByName` uses `strcmp` to find a match, returns index or -1.
   4. Menu: Add, List, Search, Delete, Count, Exit.
   5. Delete → find index; if found, shift later contacts left by one and do `count--`.

5. **Diagram**

```mermaid
flowchart TD
    A["Start, count = 0"] --> B["Show menu"]
    B --> C{"choice ?"}
    C -- "Delete" --> D["findByName"]
    D --> E{"found at i ?"}
    E -- yes --> F["Shift slots after i left by one"]
    F --> G["count = count - 1"]
    E -- no --> H["Print not found"]
    C -- "Search" --> I["findByName then print or not found"]
    C -- "Count" --> J["Print count"]
    C -- "Exit" --> K["Stop"]
    G --> B
    H --> B
    I --> B
    J --> B
```

```text
Deleting index 0 (Asha) from a list of 2 contacts:

 before:   [0]=Asha   [1]=Ravi          count = 2
 shift:    slot 0 <- slot 1  (Ravi moves left)
 after:    [0]=Ravi   [1]=(old)         count = 1
```

6. **Build it step by step**

Contact box and the name finder using `strcmp`.

```c
#include <stdio.h>
#include <string.h>          // needed for strcmp

#define MAX 100

typedef struct {
    char name[50];
    char phone[20];          // phone kept as text (it may have +, spaces, leading 0)
} Contact;

// strcmp returns 0 when both words are exactly equal.
int findByName(const Contact c[], int count, const char *name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(c[i].name, name) == 0) return i;
    }
    return -1;
}
```

For a list with "Asha" and "Ravi", `findByName(c, 2, "Ravi")` returns 1.

Add a contact.

```c
int addContact(Contact c[], int count) {
    if (count >= MAX) { printf("Contacts full!\n"); return count; }
    printf("Enter name: ");
    scanf("%49s", c[count].name);
    printf("Enter phone: ");
    scanf("%19s", c[count].phone);
    return count + 1;
}
```

```text
After two adds:
c[0] = { name="Asha", phone="99999" }
c[1] = { name="Ravi", phone="88888" }
count = 2
```

Delete by shifting everyone after the found slot one step to the left.

```c
int deleteByName(Contact c[], int count, const char *name) {
    int i = findByName(c, count, name);
    if (i == -1) { printf("Not found.\n"); return count; }
    // Slide every later contact one slot left to cover the hole.
    for (int k = i; k < count - 1; k++) {
        c[k] = c[k + 1];     // copy the whole struct in one go
    }
    printf("Deleted %s\n", name);
    return count - 1;        // one fewer contact now
}
```

Deleting "Asha" (index 0) copies Ravi into slot 0 and returns count 1.

7. **Full program**

> 📂 Also saved as [`src/day30/q120_complete_mini_project.c`](../src/day30/q120_complete_mini_project.c)

```c
#include <stdio.h>
#include <string.h>          // for strcmp

#define MAX 100

typedef struct {
    char name[50];
    char phone[20];          // phone kept as text (may have +, leading 0, etc.)
} Contact;

// strcmp returns 0 when both words are exactly equal.
int findByName(const Contact c[], int count, const char *name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(c[i].name, name) == 0) return i;
    }
    return -1;
}

int addContact(Contact c[], int count) {
    if (count >= MAX) { printf("Contacts full!\n"); return count; }
    printf("Enter name: ");
    scanf("%49s", c[count].name);
    printf("Enter phone: ");
    scanf("%19s", c[count].phone);
    return count + 1;
}

void listContacts(const Contact c[], int count) {
    if (count == 0) { printf("No contacts yet.\n"); return; }
    for (int i = 0; i < count; i++) {
        printf("%d) %s : %s\n", i + 1, c[i].name, c[i].phone);
    }
}

void searchContact(const Contact c[], int count, const char *name) {
    int i = findByName(c, count, name);
    if (i == -1) printf("Not found.\n");
    else printf("%s : %s\n", c[i].name, c[i].phone);
}

int deleteByName(Contact c[], int count, const char *name) {
    int i = findByName(c, count, name);
    if (i == -1) { printf("Not found.\n"); return count; }
    // Slide every later contact one slot left to cover the hole.
    for (int k = i; k < count - 1; k++) {
        c[k] = c[k + 1];     // copy the whole struct in one go
    }
    printf("Deleted %s\n", name);
    return count - 1;        // one fewer contact now
}

int main(void) {
    Contact c[MAX];
    int count = 0;
    int choice;
    char name[50];

    do {
        printf("\n--- Contact Book ---\n");
        printf("1. Add\n2. List\n3. Search\n4. Delete\n5. Count\n6. Exit\n");
        printf("Choose: ");
        if (scanf("%d", &choice) != 1) break;

        if (choice == 1) count = addContact(c, count);
        else if (choice == 2) listContacts(c, count);
        else if (choice == 3) {
            printf("Enter name to search: ");
            if (scanf("%49s", name) == 1) searchContact(c, count, name);
        } else if (choice == 4) {
            printf("Enter name to delete: ");
            if (scanf("%49s", name) == 1) count = deleteByName(c, count, name);
        } else if (choice == 5) {
            printf("Total contacts: %d\n", count);
        } else if (choice == 6) printf("Bye!\n");
        else printf("Invalid choice.\n");
    } while (choice != 6);

    return 0;
}
```

8. **Dry run** (add Asha/99999, add Ravi/88888, delete Asha, list)

| Step | choice | name | action | count | output |
|------|--------|------|--------|-------|--------|
| 1 | 1 | Asha | add into slot 0 | 0 → 1 | (prompts) |
| 2 | 1 | Ravi | add into slot 1 | 1 → 2 | (prompts) |
| 3 | 4 | Asha | findByName→0, shift Ravi to slot 0 | 2 → 1 | Deleted Asha |
| 4 | 2 | — | list slot 0 | 1 | 1) Ravi : 88888 |
| 5 | 6 | — | exit | 1 | Bye! |

9. **Sample input / output**

```text
--- Contact Book ---
Choose: 1
Enter name: Asha
Enter phone: 99999

--- Contact Book ---
Choose: 1
Enter name: Ravi
Enter phone: 88888

--- Contact Book ---
Choose: 4
Enter name to delete: Asha
Deleted Asha

--- Contact Book ---
Choose: 2
1) Ravi : 88888

--- Contact Book ---
Choose: 6
Bye!
```

10. **Watch out!** ⚠️
    - `strcmp` returns 0 for equal words — so the match test is `== 0`, NOT just `if (strcmp(...))`.
    - When deleting, the shift loop must stop at `count - 1` or you read past the array.
    - Store phone numbers as strings, not `int` — an `int` drops leading zeros and chokes on `+`.
    - Use `%49s` / `%19s` so long input cannot overflow the name and phone boxes.

11. **Speed (complexity)** — Search is O(n). Delete is O(n) too (find plus shift). Add and count are O(1). Memory is O(MAX) for the array. In plain words: we look at each contact at most once or twice, so it stays fast for small phone books.

12. **Interview tip** 🎯 — Explain delete-by-shift out loud: "I overwrite the gap by sliding the tail left and decrement count" — that single sentence shows real array fluency.

---

## ✅ Recap

- A **struct** bundles related fields into one box; an **array of structs** stores many records.
- A **menu-driven loop** (`do...while`) keeps offering choices until the user exits.
- Small **functions** (`add`, `list`, `find`, `delete`, `raise`) keep each project clean and reusable.
- Reuse the **"-1 means not found"** search pattern everywhere.
- Use **`strcmp`** to compare names, **pointers** (`&record`, `->`) to change a record in place, and **shifting** to delete from an array.
- Always guard with **`#define MAX`** and width-limited `%49s` reads so input never overflows.

You finished all 30 days — amazing work! 🎉 Head back to the [README](../README.md) to review the full course and pick what to practice next.
