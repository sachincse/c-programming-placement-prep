# Day 28 — Mini apps (part 3): bigger menu-driven systems

Welcome to Day 28! 🎉 Today we build four little "real apps" — a library, a bank, a bus ticket counter, and a phone book. Each one shows a **menu** (a list of choices), waits for you to pick a number, does the job, and then shows the menu again. This is exactly the kind of program TCS, Accenture, and Cognizant love to ask in interviews, because it proves you can glue together arrays, structs, loops, and `if` checks into one working tool. 🚀

A **menu-driven program** just means: the screen offers options like "1. Add  2. List  3. Exit", and the program keeps running until you choose to quit. The secret tool that makes this loop forever is a **do-while loop** — it runs the body once, then checks "should I go around again?" at the bottom.

## 🎯 What you'll learn today

- **struct** — a way to glue several pieces of info about one thing (like a book) into a single bundle.
- **Array of structs** — a row of those bundles, so we can store many books, accounts, or contacts.
- **do-while loop** — a loop that runs once and then repeats until a condition becomes false (perfect for menus).
- **switch-style branching with `if`/`else if`** — picking which job to do based on the menu number.
- **Linear search** — walking through the array one box at a time to find a match.
- **Reading text with `scanf(" %49[^\n]", ...)`** — grabbing a whole line including spaces, safely.
- **Helper functions** — small named jobs (like "find this account") so the code stays tidy.
- **Deleting from an array** — sliding everyone after the gap one step left to fill it.

## 📋 Today's questions

| # | Problem | Companies | File |
|---|---------|-----------|------|
| Q109 | Library management system | TCS, Accenture, Cognizant | [`src/day28/q109_library_management.c`](../src/day28/q109_library_management.c) |
| Q110 | Bank account system | TCS, Accenture, Cognizant | [`src/day28/q110_bank_account_system.c`](../src/day28/q110_bank_account_system.c) |
| Q111 | Ticket booking system | TCS, Accenture, Cognizant | [`src/day28/q111_ticket_booking.c`](../src/day28/q111_ticket_booking.c) |
| Q112 | Contact management system | TCS, Accenture, Cognizant | [`src/day28/q112_contact_management.c`](../src/day28/q112_contact_management.c) |

---

### Q109 — Library management system

> Companies: TCS, Accenture, Cognizant

1. **What is it asking?** — Build a small program that keeps a list of books and lets you add a book, list all books, borrow one, return one, and search by title. Example: you add "C Primer" by Lippman, then borrow it — the program shows its status change from `Available` to `Borrowed`.

2. **Real-life analogy** 💡 — It's like the front desk of your school library: each book has a card, the librarian writes down who took it, and crosses it off when it comes back.

3. **New ideas you'll meet here**
   - **struct** — one bundle holding a book's id, title, author, and "is it here?" flag together.
   - **Array of structs** — a shelf (`shelf[100]`) where each slot is a whole book bundle.
   - **do-while loop** — keeps showing the menu until the user types `0`.
   - **`if`/`else if` chain** — sends each menu number to the right job.
   - **Linear search** — to borrow/return/search we walk box by box looking for a match.
   - **`scanf(" %59[^\n]", ...)`** — reads a full title even if it has spaces in it.
   - **Ternary `? :`** — a one-line "if this then A else B", used to print `Available` or `Borrowed`.

4. **The plan (in human words)**
   1. Make an array `shelf` of book structs and a counter `count = 0`.
   2. Show the menu and read the user's `choice`.
   3. If `1` (add): make a new book, give it id `count+1`, mark it available, read title and author, store it, add 1 to `count`.
   4. If `2` (list): loop over all books and print each line.
   5. If `3` (borrow): search for the id; if available, set its flag to 0.
   6. If `4` (return): search for the id; set its flag back to 1.
   7. If `5` (search): loop and compare each title to the search word.
   8. If `0`: say goodbye and stop looping.

5. **Diagram**

```mermaid
flowchart TD
    A["start: count = 0"] --> B["show menu, read choice"]
    B --> C{"choice value ?"}
    C -- add --> D["store book at shelf index count, count = count + 1"]
    C -- list --> E["loop and print every book"]
    C -- borrow or return --> F["search id, change available flag"]
    C -- search --> G["loop, compare title to key"]
    C -- exit --> H["print goodbye"]
    D --> B
    E --> B
    F --> B
    G --> B
    H --> I["stop"]
```

Here is how the array of structs looks after adding two books:

```text
index:      0                  1
        +----------------+ +----------------+
shelf:  | id=1           | | id=2           |
        | title=C Primer | | title=Algorithms|
        | author=Lippman | | author=Sedgewick|
        | available=1    | | available=1    |
        +----------------+ +----------------+
count = 2
```

6. **Build it step by step**

First, the bundle (struct) and the array that holds many of them:

```c
#include <stdio.h>
#include <string.h>
#define MAX 100
#define LEN 60

struct Book {
    int  id;
    char title[LEN];
    char author[LEN];
    int  available;   /* 1 = on shelf, 0 = borrowed */
};
```

```text
We now have a blueprint for ONE book and can make an array of up to 100 of them.
```

Next, the menu loop skeleton (we will fill the jobs in):

```c
struct Book shelf[MAX];
int count = 0, choice;
do {
    printf("1.Add 2.List 3.Borrow 4.Return 5.Search 0.Exit\nChoice: ");
    if (scanf("%d", &choice) != 1) return 0;  /* stop on bad input */
    /* jobs go here */
} while (choice != 0);
```

```text
Type 0 and the loop ends. Any other number falls through to the jobs.
```

Now the "add" job — notice we read a whole line with spaces:

```c
if (choice == 1) {
    struct Book b;
    b.id = count + 1;
    b.available = 1;
    printf("Enter title: ");
    scanf(" %59[^\n]", b.title);     /* read until newline */
    printf("Enter author: ");
    scanf(" %59[^\n]", b.author);
    shelf[count] = b;                /* drop bundle into the array */
    count++;
}
```

```text
After adding "C Primer" / "Lippman":
shelf[0].id = 1, title = "C Primer", available = 1, count = 1
```

7. **Full program**

> 📂 Also saved as [`src/day28/q109_library_management.c`](../src/day28/q109_library_management.c)

```c
/* Q109 — Library Management System */
#include <stdio.h>
#include <string.h>

#define MAX 100      /* most books our shelf can hold */
#define LEN 60       /* most letters in a title or author name */

/* A "struct" groups several pieces of info about ONE book together. */
struct Book {
    int  id;             /* a number that names this book */
    char title[LEN];     /* the book's name */
    char author[LEN];    /* who wrote it */
    int  available;      /* 1 = on the shelf, 0 = borrowed */
};

int main(void)
{
    struct Book shelf[MAX]; /* our whole library lives in this array */
    int count = 0;          /* how many books we have so far */
    int choice;             /* which menu option the user picked */

    do {
        /* Show the menu every time we loop back here. */
        printf("\n--- Library Menu ---\n");
        printf("1. Add book\n");
        printf("2. List books\n");
        printf("3. Borrow book\n");
        printf("4. Return book\n");
        printf("5. Search by title\n");
        printf("0. Exit\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1) return 0; /* stop on bad input */

        if (choice == 1) {
            if (count >= MAX) {
                printf("Shelf is full!\n");
            } else {
                struct Book b;
                b.id = count + 1;          /* simple auto id */
                b.available = 1;           /* new books start on the shelf */
                printf("Enter title: ");
                scanf(" %59[^\n]", b.title);   /* read a whole line of text */
                printf("Enter author: ");
                scanf(" %59[^\n]", b.author);
                shelf[count] = b;          /* drop the book into the array */
                count++;
                printf("Added book #%d.\n", b.id);
            }
        } else if (choice == 2) {
            if (count == 0) {
                printf("No books yet.\n");
            } else {
                printf("ID | Title | Author | Status\n");
                for (int i = 0; i < count; i++) {
                    printf("%d | %s | %s | %s\n",
                           shelf[i].id, shelf[i].title, shelf[i].author,
                           shelf[i].available ? "Available" : "Borrowed");
                }
            }
        } else if (choice == 3) {
            int id, found = 0;
            printf("Enter book id to borrow: ");
            scanf("%d", &id);
            for (int i = 0; i < count; i++) {
                if (shelf[i].id == id) {
                    found = 1;
                    if (shelf[i].available) {
                        shelf[i].available = 0;
                        printf("You borrowed '%s'.\n", shelf[i].title);
                    } else {
                        printf("Sorry, already borrowed.\n");
                    }
                }
            }
            if (!found) printf("No book with id %d.\n", id);
        } else if (choice == 4) {
            int id, found = 0;
            printf("Enter book id to return: ");
            scanf("%d", &id);
            for (int i = 0; i < count; i++) {
                if (shelf[i].id == id) {
                    found = 1;
                    shelf[i].available = 1;
                    printf("Returned '%s'.\n", shelf[i].title);
                }
            }
            if (!found) printf("No book with id %d.\n", id);
        } else if (choice == 5) {
            char key[LEN];
            int found = 0;
            printf("Enter title to search: ");
            scanf(" %59[^\n]", key);
            for (int i = 0; i < count; i++) {
                if (strcmp(shelf[i].title, key) == 0) {
                    printf("Found #%d by %s (%s).\n",
                           shelf[i].id, shelf[i].author,
                           shelf[i].available ? "Available" : "Borrowed");
                    found = 1;
                }
            }
            if (!found) printf("Title not found.\n");
        } else if (choice == 0) {
            printf("Goodbye!\n");
        } else {
            printf("Unknown option.\n");
        }
    } while (choice != 0);

    return 0;
}
```

8. **Dry run** — adding one book then borrowing it:

| Step | choice | count | shelf[0].available | output |
|------|--------|-------|--------------------|--------|
| 1 | 1 (add) | 0 then 1 | 1 | Added book #1 |
| 2 | 2 (list) | 1 | 1 | 1, C Primer, Lippman, Available |
| 3 | 3 (borrow id 1) | 1 | 1 then 0 | You borrowed 'C Primer' |
| 4 | 2 (list) | 1 | 0 | 1, C Primer, Lippman, Borrowed |
| 5 | 0 (exit) | 1 | 0 | Goodbye! |

9. **Sample input / output**

```text
--- Library Menu ---
Choice: 1
Enter title: C Primer
Enter author: Lippman
Added book #1.
Choice: 3
Enter book id to borrow: 1
You borrowed 'C Primer'.
Choice: 2
ID | Title | Author | Status
1 | C Primer | Lippman | Borrowed
Choice: 0
Goodbye!
```

10. **Watch out!** ⚠️
    - Use `scanf(" %59[^\n]", title)` with the leading space, or a leftover newline from the previous `scanf("%d")` will be read as an empty title.
    - Always check `count >= MAX` before adding, or you write past the end of the array.
    - Cap the read width (`%59`) so a long title can't overflow a `char[60]` box.

11. **Speed (complexity)** — Adding is instant, O(1). Listing, borrowing, returning, and searching each walk the whole shelf once, so they are O(n) where n is the number of books. Memory is O(MAX) — we reserve the full shelf up front.

12. **Interview tip** 🎯 — Say "I model each entity as a struct and store them in an array; every operation is either O(1) insert or O(n) linear search."

---

### Q110 — Bank account system

> Companies: TCS, Accenture, Cognizant

1. **What is it asking?** — Build a menu app that opens bank accounts and lets you deposit, withdraw, and check the balance. Example: open an account (number 1000), deposit 500, withdraw 200 — the balance ends at 300.

2. **Real-life analogy** 💡 — It's an ATM: pick your account, add or take out cash, and it always tells you the leftover balance, never letting you take out more than you have.

3. **New ideas you'll meet here**
   - **struct with a `double`** — money needs decimals, so balance is a `double` (a number that can hold paise/cents).
   - **Helper function** — `find_account` does the searching job once, so we do not repeat the loop four times.
   - **Returning an index** — the helper hands back the slot number, or `-1` to mean "not found".
   - **Guard checks** — refusing negative deposits and over-withdrawals before touching the money.
   - **`%.2f` format** — printing money with exactly two digits after the dot.

4. **The plan (in human words)**
   1. Keep an array `acc` of account structs and a `count`.
   2. Show menu, read `choice`.
   3. Open: make a new account numbered `1000 + count`, balance 0, read the name, store it.
   4. For deposit/withdraw/balance: read the account number, call `find_account` to get its index.
   5. If index is `-1`, say "no such account".
   6. Deposit: add (only if amount is positive). Withdraw: subtract (only if positive and you have enough).
   7. Balance: print name, number, and `%.2f` balance.

5. **Diagram**

```mermaid
flowchart TD
    A["read choice"] --> B{"choice value ?"}
    B -- open --> C["new account, balance = 0, store it"]
    B -- deposit or withdraw or balance --> D["find_account by number"]
    D --> E{"index is minus 1 ?"}
    E -- yes --> F["print no such account"]
    E -- no --> G["check amount, then change balance"]
    B -- exit --> H["goodbye"]
    C --> A
    F --> A
    G --> A
    H --> I["stop"]
```

Picture of the accounts array after opening two and depositing into the first:

```text
index:       0                    1
        +-----------------+ +-----------------+
acc:    | accno=1000      | | accno=1001      |
        | name=Asha       | | name=Ravi       |
        | balance=500.00  | | balance=0.00    |
        +-----------------+ +-----------------+
count = 2
```

6. **Build it step by step**

The struct and the search helper:

```c
#include <stdio.h>
#include <string.h>
#define MAX 100
#define LEN 50

struct Account {
    int    accno;
    char   name[LEN];
    double balance;   /* money can have decimals */
};

int find_account(const struct Account *acc, int count, int accno) {
    for (int i = 0; i < count; i++)
        if (acc[i].accno == accno) return i;  /* found: give back the slot */
    return -1;                                /* not found */
}
```

```text
find_account walks the array; returns the index, or -1 if the number is missing.
```

The deposit job uses the helper and guards against bad amounts:

```c
int idx = find_account(acc, count, accno);
if (idx == -1) {
    printf("No such account.\n");
} else if (amount <= 0) {
    printf("Amount must be positive.\n");
} else {
    acc[idx].balance += amount;
    printf("New balance: %.2f\n", acc[idx].balance);
}
```

```text
Deposit 500 into account 1000 -> balance 0.00 becomes 500.00
```

The withdraw job adds one more guard — you cannot take out more than you have:

```c
else if (amount > acc[idx].balance) {
    printf("Not enough money. Balance is %.2f\n", acc[idx].balance);
} else {
    acc[idx].balance -= amount;
}
```

```text
Withdraw 200 from 500.00 -> 300.00 (allowed). Withdraw 999 -> refused.
```

7. **Full program**

> 📂 Also saved as [`src/day28/q110_bank_account_system.c`](../src/day28/q110_bank_account_system.c)

```c
/* Q110 — Bank Account System */
#include <stdio.h>
#include <string.h>

#define MAX 100   /* most accounts the bank can hold */
#define LEN 50     /* most letters in a name */

/* One account = a number, an owner name, and how much money is inside. */
struct Account {
    int    accno;        /* account number */
    char   name[LEN];    /* owner's name */
    double balance;      /* money in the account (rupees) */
};

/* Helper: find the array index of an account number, or -1 if missing. */
int find_account(const struct Account *acc, int count, int accno)
{
    for (int i = 0; i < count; i++) {
        if (acc[i].accno == accno) return i;
    }
    return -1;
}

int main(void)
{
    struct Account acc[MAX]; /* all accounts live here */
    int count = 0;           /* how many accounts exist */
    int choice;

    do {
        printf("\n--- Bank Menu ---\n");
        printf("1. Open account\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Check balance\n");
        printf("0. Exit\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1) return 0;

        if (choice == 1) {
            if (count >= MAX) {
                printf("Bank is full!\n");
            } else {
                struct Account a;
                a.accno = 1000 + count;  /* account numbers start at 1000 */
                a.balance = 0.0;         /* new accounts start empty */
                printf("Enter holder name: ");
                scanf(" %49[^\n]", a.name);
                acc[count] = a;
                count++;
                printf("Account opened. Your number is %d.\n", a.accno);
            }
        } else if (choice == 2) {
            int accno;
            double amount;
            printf("Account number: ");
            scanf("%d", &accno);
            int idx = find_account(acc, count, accno);
            if (idx == -1) {
                printf("No such account.\n");
            } else {
                printf("Amount to deposit: ");
                scanf("%lf", &amount);
                if (amount <= 0) {
                    printf("Amount must be positive.\n");
                } else {
                    acc[idx].balance += amount;
                    printf("New balance: %.2f\n", acc[idx].balance);
                }
            }
        } else if (choice == 3) {
            int accno;
            double amount;
            printf("Account number: ");
            scanf("%d", &accno);
            int idx = find_account(acc, count, accno);
            if (idx == -1) {
                printf("No such account.\n");
            } else {
                printf("Amount to withdraw: ");
                scanf("%lf", &amount);
                if (amount <= 0) {
                    printf("Amount must be positive.\n");
                } else if (amount > acc[idx].balance) {
                    printf("Not enough money. Balance is %.2f\n", acc[idx].balance);
                } else {
                    acc[idx].balance -= amount;
                    printf("New balance: %.2f\n", acc[idx].balance);
                }
            }
        } else if (choice == 4) {
            int accno;
            printf("Account number: ");
            scanf("%d", &accno);
            int idx = find_account(acc, count, accno);
            if (idx == -1) {
                printf("No such account.\n");
            } else {
                printf("%s (#%d) has %.2f\n",
                       acc[idx].name, acc[idx].accno, acc[idx].balance);
            }
        } else if (choice == 0) {
            printf("Goodbye!\n");
        } else {
            printf("Unknown option.\n");
        }
    } while (choice != 0);

    return 0;
}
```

8. **Dry run** — open, deposit 500, withdraw 200:

| Step | choice | accno | balance | output |
|------|--------|-------|---------|--------|
| 1 | 1 (open) | 1000 | 0.00 | Account opened. number 1000 |
| 2 | 2 (deposit 500) | 1000 | 500.00 | New balance: 500.00 |
| 3 | 3 (withdraw 200) | 1000 | 300.00 | New balance: 300.00 |
| 4 | 3 (withdraw 999) | 1000 | 300.00 | Not enough money. Balance is 300.00 |
| 5 | 0 (exit) | - | 300.00 | Goodbye! |

9. **Sample input / output**

```text
--- Bank Menu ---
Choice: 1
Enter holder name: Asha
Account opened. Your number is 1000.
Choice: 2
Account number: 1000
Amount to deposit: 500
New balance: 500.00
Choice: 3
Account number: 1000
Amount to withdraw: 200
New balance: 300.00
Choice: 0
Goodbye!
```

10. **Watch out!** ⚠️
    - Use `%lf` to read a `double` with `scanf` (but `%f` to print it — a classic mix-up).
    - Always check "is index `-1`?" before using `acc[idx]`, or you read a random slot.
    - Block negative deposits/withdrawals, otherwise someone could "deposit" minus money.
    - Money should be `double`, not `int`, so 99.50 does not get chopped to 99.

11. **Speed (complexity)** — Opening is O(1). Deposit, withdraw, and balance each do one linear search, O(n). Memory is O(MAX).

12. **Interview tip** 🎯 — Mention "I pulled the lookup into a `find_account` helper so the four operations share one tested search instead of copy-pasting the loop."

---

### Q111 — Ticket booking system

> Companies: TCS, Accenture, Cognizant

1. **What is it asking?** — Build a menu app that books seats on a bus with a fixed number of seats. You can show the seat map, book a free seat, and cancel a booked seat. Example: seat 3 is free, you book it, the map shows `[3X]`; cancel it and it shows `[3 ]` again.

2. **Real-life analogy** 💡 — It's the seat chart at a movie hall: green seats are free, red seats are taken, and you tap one to switch it.

3. **New ideas you'll meet here**
   - **Integer array as flags** — each seat is just `0` (free) or `1` (taken); no struct needed.
   - **Fixed size with `#define`** — `SEATS` is set once, so the array and checks all agree.
   - **Index vs human number** — seat 1 lives at index 0, so we use `n - 1` to convert.
   - **Range guard** — refusing seat numbers below 1 or above SEATS before touching the array.
   - **A drawing function** — `show_seats` prints the whole map in a loop.

4. **The plan (in human words)**
   1. Make `seat[SEATS]` all set to 0 (every seat free).
   2. Show menu, read `choice`.
   3. Show: loop and print each seat as `[n ]` if free or `[nX]` if taken.
   4. Book: read seat number `n`; if out of range say so; if `seat[n-1]` is already 1 say taken; else set it to 1.
   5. Cancel: read `n`; if `seat[n-1]` is 0 say "not booked"; else set it to 0.
   6. Exit on `0`.

5. **Diagram**

```mermaid
flowchart TD
    A["seat array all 0"] --> B["read choice"]
    B --> C{"choice value ?"}
    C -- show --> D["loop and print each seat"]
    C -- book --> E{"in range and free ?"}
    E -- yes --> F["seat at n minus 1 = 1"]
    E -- no --> G["print error"]
    C -- cancel --> H["seat at n minus 1 = 0"]
    C -- exit --> I["goodbye"]
    D --> B
    F --> B
    G --> B
    H --> B
    I --> J["stop"]
```

Here is the seat array after booking seats 1 and 3 (remember: human seat number is index plus 1):

```text
human seat:  1    2    3    4    5
index:       0    1    2    3    4
seat[]:    [ 1 ][ 0 ][ 1 ][ 0 ][ 0 ]
            taken free taken free free
```

6. **Build it step by step**

Start the array and write the drawing helper:

```c
#include <stdio.h>
#define SEATS 10

void show_seats(const int *seat) {
    printf("Seats: ");
    for (int i = 0; i < SEATS; i++) {
        if (seat[i] == 0) printf("[%d ] ", i + 1);  /* free */
        else              printf("[%dX] ", i + 1);  /* taken */
    }
    printf("\n");
}
```

```text
With all seats free, show_seats prints:
Seats: [1 ] [2 ] [3 ] [4 ] [5 ] [6 ] [7 ] [8 ] [9 ] [10 ]
```

The booking job converts the human number to an index and guards the range:

```c
int n;
scanf("%d", &n);
if (n < 1 || n > SEATS) {
    printf("Invalid seat number.\n");
} else if (seat[n - 1] == 1) {     /* seat 1 -> index 0 */
    printf("Seat %d is already taken.\n", n);
} else {
    seat[n - 1] = 1;
    printf("Seat %d booked.\n", n);
}
```

```text
Book seat 3 -> seat[2] becomes 1 -> "Seat 3 booked."
Book seat 3 again -> "Seat 3 is already taken."
```

7. **Full program**

> 📂 Also saved as [`src/day28/q111_ticket_booking.c`](../src/day28/q111_ticket_booking.c)

```c
/* Q111 — Ticket Booking System */
#include <stdio.h>

#define SEATS 10  /* total seats on the bus */

/* Print every seat: [ ] means free, [X] means taken. */
void show_seats(const int *seat)
{
    printf("Seats: ");
    for (int i = 0; i < SEATS; i++) {
        if (seat[i] == 0) printf("[%d ] ", i + 1);  /* seat numbers start at 1 */
        else              printf("[%dX] ", i + 1);
    }
    printf("\n");
}

int main(void)
{
    int seat[SEATS] = {0}; /* all seats start free (0) */
    int choice;

    do {
        printf("\n--- Ticket Booking ---\n");
        printf("1. Show seats\n");
        printf("2. Book a seat\n");
        printf("3. Cancel a seat\n");
        printf("0. Exit\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1) return 0;

        if (choice == 1) {
            show_seats(seat);
        } else if (choice == 2) {
            int n;
            printf("Seat number to book (1-%d): ", SEATS);
            scanf("%d", &n);
            if (n < 1 || n > SEATS) {
                printf("Invalid seat number.\n");
            } else if (seat[n - 1] == 1) {  /* seat 1 lives at index 0 */
                printf("Seat %d is already taken.\n", n);
            } else {
                seat[n - 1] = 1;
                printf("Seat %d booked.\n", n);
            }
        } else if (choice == 3) {
            int n;
            printf("Seat number to cancel (1-%d): ", SEATS);
            scanf("%d", &n);
            if (n < 1 || n > SEATS) {
                printf("Invalid seat number.\n");
            } else if (seat[n - 1] == 0) {
                printf("Seat %d is not booked.\n", n);
            } else {
                seat[n - 1] = 0;
                printf("Seat %d cancelled.\n", n);
            }
        } else if (choice == 0) {
            printf("Goodbye!\n");
        } else {
            printf("Unknown option.\n");
        }
    } while (choice != 0);

    return 0;
}
```

8. **Dry run** — book seat 3, try again, cancel:

| Step | choice | n | seat[2] | output |
|------|--------|---|---------|--------|
| 1 | 2 (book) | 3 | 0 then 1 | Seat 3 booked. |
| 2 | 2 (book) | 3 | 1 | Seat 3 is already taken. |
| 3 | 3 (cancel) | 3 | 1 then 0 | Seat 3 cancelled. |
| 4 | 2 (book) | 99 | - | Invalid seat number. |
| 5 | 0 (exit) | - | 0 | Goodbye! |

9. **Sample input / output**

```text
--- Ticket Booking ---
Choice: 2
Seat number to book (1-10): 3
Seat 3 booked.
Choice: 1
Seats: [1 ] [2 ] [3X] [4 ] [5 ] [6 ] [7 ] [8 ] [9 ] [10 ]
Choice: 3
Seat number to cancel (1-10): 3
Seat 3 cancelled.
Choice: 0
Goodbye!
```

10. **Watch out!** ⚠️
    - Forgetting `n - 1` books the wrong seat (or crashes when n equals SEATS).
    - Always check `n < 1 || n > SEATS` first, before reading `seat[n-1]`.
    - Initialise the array with `= {0}` so seats start free, not full of garbage.

11. **Speed (complexity)** — Booking and cancelling are O(1) (we jump straight to one seat). Showing the map is O(SEATS). Memory is O(SEATS).

12. **Interview tip** 🎯 — Say "a boolean array is the cheapest model — direct index access makes book and cancel O(1)."

---

### Q112 — Contact management system

> Companies: TCS, Accenture, Cognizant

1. **What is it asking?** — Build a phone book that can add a contact (name + phone), list everyone, search by name, and delete by name. Example: add "Ravi / 99999", then delete "Ravi" — the list becomes empty again.

2. **Real-life analogy** 💡 — It's the Contacts app on a phone: type a name and number to save it, scroll the list, search to dial, and swipe to delete.

3. **New ideas you'll meet here**
   - **struct of two strings** — each contact bundles a name and a phone, both text.
   - **`strcmp`** — compares two strings letter by letter; returns 0 when they are equal.
   - **Linear search with a position marker** — remember the index where we found the match.
   - **Deleting from an array** — slide every later contact one step left to close the gap, then shrink `count`.
   - **`break`** — stop the loop early once we have found what we need.

4. **The plan (in human words)**
   1. Keep `book[MAX]` of contact structs and a `count`.
   2. Show menu, read `choice`.
   3. Add: read name and phone into `book[count]`, then `count++`.
   4. List: loop and print each contact with its number.
   5. Search: loop, compare each name with `strcmp`, print matches.
   6. Delete: find the position; if found, slide everyone after it left by one and do `count--`.
   7. Exit on `0`.

5. **Diagram**

```mermaid
flowchart TD
    A["read choice"] --> B{"choice value ?"}
    B -- add --> C["store at index count, count = count + 1"]
    B -- list --> D["loop and print all"]
    B -- search --> E["loop, strcmp name to key"]
    B -- delete --> F{"found at pos ?"}
    F -- yes --> G["slide later items left, count = count - 1"]
    F -- no --> H["print not found"]
    B -- exit --> I["goodbye"]
    C --> A
    D --> A
    E --> A
    G --> A
    H --> A
    I --> J["stop"]
```

Deleting "Ravi" at index 1 — everyone after slides one box left:

```text
before:  index 0     1       2
         [Asha]   [Ravi]   [Meena]      count = 3

slide:   Meena moves from index 2 into index 1

after:   index 0     1
         [Asha]   [Meena]                count = 2
```

6. **Build it step by step**

The struct and the "add" job:

```c
#include <stdio.h>
#include <string.h>
#define MAX 100
#define LEN 50

struct Contact {
    char name[LEN];
    char phone[LEN];
};
/* ... */
printf("Enter name: ");
scanf(" %49[^\n]", book[count].name);
printf("Enter phone: ");
scanf(" %49[^\n]", book[count].phone);
count++;
```

```text
Add "Ravi" / "99999" -> book[0].name = "Ravi", count = 1
```

Search compares names with `strcmp`:

```c
char key[LEN];
int found = 0;
scanf(" %49[^\n]", key);
for (int i = 0; i < count; i++) {
    if (strcmp(book[i].name, key) == 0) {   /* 0 means equal */
        printf("%s - %s\n", book[i].name, book[i].phone);
        found = 1;
    }
}
if (!found) printf("Not found.\n");
```

```text
Search "Ravi" -> "Ravi - 99999"
```

Delete finds the position, then slides later contacts left:

```c
int pos = -1;
for (int i = 0; i < count; i++) {
    if (strcmp(book[i].name, key) == 0) { pos = i; break; }
}
if (pos != -1) {
    for (int i = pos; i < count - 1; i++)
        book[i] = book[i + 1];   /* shift left to fill the gap */
    count--;
}
```

```text
Delete "Ravi" at pos 0 with count 1 -> the shift loop runs 0 times, count becomes 0
```

7. **Full program**

> 📂 Also saved as [`src/day28/q112_contact_management.c`](../src/day28/q112_contact_management.c)

```c
/* Q112 — Contact Management System */
#include <stdio.h>
#include <string.h>

#define MAX 100   /* most contacts we can store */
#define LEN 50     /* most letters in a name or phone */

/* One contact = a name plus a phone number. */
struct Contact {
    char name[LEN];
    char phone[LEN];
};

int main(void)
{
    struct Contact book[MAX]; /* the phone book */
    int count = 0;            /* how many contacts we have */
    int choice;

    do {
        printf("\n--- Contact Menu ---\n");
        printf("1. Add contact\n");
        printf("2. List contacts\n");
        printf("3. Search by name\n");
        printf("4. Delete by name\n");
        printf("0. Exit\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1) return 0;

        if (choice == 1) {
            if (count >= MAX) {
                printf("Phone book is full!\n");
            } else {
                printf("Enter name: ");
                scanf(" %49[^\n]", book[count].name);
                printf("Enter phone: ");
                scanf(" %49[^\n]", book[count].phone);
                count++;
                printf("Contact saved.\n");
            }
        } else if (choice == 2) {
            if (count == 0) {
                printf("No contacts yet.\n");
            } else {
                for (int i = 0; i < count; i++) {
                    printf("%d. %s - %s\n", i + 1, book[i].name, book[i].phone);
                }
            }
        } else if (choice == 3) {
            char key[LEN];
            int found = 0;
            printf("Enter name to search: ");
            scanf(" %49[^\n]", key);
            for (int i = 0; i < count; i++) {
                if (strcmp(book[i].name, key) == 0) {
                    printf("%s - %s\n", book[i].name, book[i].phone);
                    found = 1;
                }
            }
            if (!found) printf("Not found.\n");
        } else if (choice == 4) {
            char key[LEN];
            int pos = -1;
            printf("Enter name to delete: ");
            scanf(" %49[^\n]", key);
            for (int i = 0; i < count; i++) {
                if (strcmp(book[i].name, key) == 0) { pos = i; break; }
            }
            if (pos == -1) {
                printf("Not found.\n");
            } else {
                /* slide everyone after pos one step left to fill the gap */
                for (int i = pos; i < count - 1; i++) {
                    book[i] = book[i + 1];
                }
                count--;
                printf("Deleted.\n");
            }
        } else if (choice == 0) {
            printf("Goodbye!\n");
        } else {
            printf("Unknown option.\n");
        }
    } while (choice != 0);

    return 0;
}
```

8. **Dry run** — add Asha and Ravi, delete Asha:

| Step | choice | count | book[0].name | output |
|------|--------|-------|--------------|--------|
| 1 | 1 (add Asha) | 1 | Asha | Contact saved. |
| 2 | 1 (add Ravi) | 2 | Asha | Contact saved. |
| 3 | 2 (list) | 2 | Asha | 1. Asha ... / 2. Ravi ... |
| 4 | 4 (delete Asha) | 1 | Ravi | Deleted. (Ravi slid into slot 0) |
| 5 | 0 (exit) | 1 | Ravi | Goodbye! |

9. **Sample input / output**

```text
--- Contact Menu ---
Choice: 1
Enter name: Ravi
Enter phone: 99999
Contact saved.
Choice: 3
Enter name to search: Ravi
Ravi - 99999
Choice: 4
Enter name to delete: Ravi
Deleted.
Choice: 2
No contacts yet.
Choice: 0
Goodbye!
```

10. **Watch out!** ⚠️
    - Never compare strings with `==`; that compares addresses, not letters. Use `strcmp` and check for 0.
    - When deleting, the shift loop must stop at `count - 1`, or you read one box past the end.
    - Use the `" %49[^\n]"` form to read names with spaces and to skip the leftover newline.
    - Decrease `count` after deleting, or a stale extra slot will show up in the list.

11. **Speed (complexity)** — Add is O(1). List and search are O(n). Delete is O(n) too — finding the name is O(n) and the shift is O(n). Memory is O(MAX).

12. **Interview tip** 🎯 — Say "array delete is search plus a left-shift, both O(n); a linked list would make the delete O(1) once you hold the node."

---

## ✅ Recap

- A **menu-driven app** is just a **do-while loop** that shows choices, reads a number, runs one job, and repeats until you pick exit.
- A **struct** bundles related info (a book, an account, a contact); an **array of structs** stores many of them.
- Most operations are **linear search** (walk the array) — that is O(n) — while jumping to a known index (like a seat) is O(1).
- Always **guard the edges**: check `count >= MAX`, validate ranges, block bad amounts, and compare strings with **`strcmp`**, not `==`.
- **Deleting from an array** means sliding later items left and shrinking the count.

Next: [Day 29](../docs/day29.md) →
