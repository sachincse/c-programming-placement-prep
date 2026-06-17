/*
 * Q116 — Create inventory management system
 * Companies: TCS, Accenture, Cognizant
 *
 * Problem: Build a menu-driven inventory system. Each product is a record
 *          (id, name, quantity, price). The user can add, display, search,
 *          update quantity, delete products, and see the total stock value,
 *          all stored in memory in an array of structs.
 *
 * Sample input:
 *   1
 *   101 Pen 50 10.5
 *   1
 *   102 Notebook 20 45.0
 *   2
 *   5
 *   0
 * Sample output:
 *   Added product 101 (Pen).
 *   Added product 102 (Notebook).
 *   ID    Name            Qty   Price
 *   101   Pen             50    10.50
 *   102   Notebook        20    45.00
 *   Total stock value = 1425.00
 *   Goodbye!
 *
 * Compile: gcc -std=c11 -Wall -Wextra -o prog q116_inventory_management.c
 */

#include <stdio.h>

#define MAX 100        /* maximum number of products */
#define NAME_LEN 30    /* maximum characters in a product name */

/* A single inventory record. */
struct Product {
    int    id;
    char   name[NAME_LEN];
    int    quantity;
    double price;
};

/* Print the table header used by display(). */
static void print_header(void)
{
    printf("%-6s%-16s%-6s%s\n", "ID", "Name", "Qty", "Price");
}

/* Find the array index of a product by id, or -1 if not present. */
static int find_index(const struct Product inv[], int count, int id)
{
    for (int i = 0; i < count; i++) {
        if (inv[i].id == id) {
            return i;
        }
    }
    return -1;
}

/* Add a new product. Returns the new product count. */
static int add_product(struct Product inv[], int count)
{
    if (count >= MAX) {
        printf("Inventory is full (max %d).\n", MAX);
        return count;
    }

    struct Product p;
    printf("Enter id, name, quantity, price: ");
    /* %29s bounds the name read so it cannot overflow inv[].name. */
    if (scanf("%d %29s %d %lf", &p.id, p.name, &p.quantity, &p.price) != 4) {
        printf("Invalid product data.\n");
        return count;
    }

    if (find_index(inv, count, p.id) != -1) {
        printf("A product with id %d already exists.\n", p.id);
        return count;
    }

    inv[count] = p;
    count++;
    printf("Added product %d (%s).\n", p.id, p.name);
    return count;
}

/* Print every product as a table. */
static void display(const struct Product inv[], int count)
{
    if (count == 0) {
        printf("Inventory is empty.\n");
        return;
    }
    print_header();
    for (int i = 0; i < count; i++) {
        printf("%-6d%-16s%-6d%.2f\n",
               inv[i].id, inv[i].name, inv[i].quantity, inv[i].price);
    }
}

/* Search for a product by id and print its details. */
static void search_product(const struct Product inv[], int count)
{
    int id;
    printf("Enter id to search: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid id.\n");
        return;
    }
    int idx = find_index(inv, count, id);
    if (idx == -1) {
        printf("Product %d not found.\n", id);
        return;
    }
    print_header();
    printf("%-6d%-16s%-6d%.2f\n",
           inv[idx].id, inv[idx].name, inv[idx].quantity, inv[idx].price);
}

/* Update the quantity of an existing product. */
static void update_quantity(struct Product inv[], int count)
{
    int id, new_qty;
    printf("Enter id and new quantity: ");
    if (scanf("%d %d", &id, &new_qty) != 2) {
        printf("Invalid input.\n");
        return;
    }
    int idx = find_index(inv, count, id);
    if (idx == -1) {
        printf("Product %d not found.\n", id);
        return;
    }
    inv[idx].quantity = new_qty;
    printf("Updated product %d quantity to %d.\n", id, new_qty);
}

/* Delete a product by id. Returns the new count. We shift later records left. */
static int delete_product(struct Product inv[], int count)
{
    int id;
    printf("Enter id to delete: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid id.\n");
        return count;
    }
    int idx = find_index(inv, count, id);
    if (idx == -1) {
        printf("Product %d not found.\n", id);
        return count;
    }
    for (int i = idx; i < count - 1; i++) {
        inv[i] = inv[i + 1];
    }
    count--;
    printf("Deleted product %d.\n", id);
    return count;
}

/* Sum of quantity * price across all products. */
static void total_value(const struct Product inv[], int count)
{
    double total = 0.0;
    for (int i = 0; i < count; i++) {
        total += inv[i].quantity * inv[i].price;
    }
    printf("Total stock value = %.2f\n", total);
}

static void print_menu(void)
{
    printf("\n===== Inventory Management System =====\n");
    printf("1. Add product\n");
    printf("2. Display all products\n");
    printf("3. Search product by id\n");
    printf("4. Update quantity\n");
    printf("5. Total stock value\n");
    printf("6. Delete product\n");
    printf("0. Exit\n");
    printf("Enter your choice: ");
}

int main(void)
{
    struct Product inventory[MAX];
    int count = 0;  /* number of products currently stored */
    int choice;

    while (1) {
        print_menu();

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        if (choice == 0) {
            printf("Goodbye!\n");
            break;
        }

        switch (choice) {
            case 1:
                count = add_product(inventory, count);
                break;
            case 2:
                display(inventory, count);
                break;
            case 3:
                search_product(inventory, count);
                break;
            case 4:
                update_quantity(inventory, count);
                break;
            case 5:
                total_value(inventory, count);
                break;
            case 6:
                count = delete_product(inventory, count);
                break;
            default:
                printf("Unknown choice. Please pick a number from the menu.\n");
                break;
        }
    }

    return 0;
}
