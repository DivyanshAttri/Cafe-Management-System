#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MENU 10
#define MAX_ITEMS 10

const char *MENU_FILE = "menu.txt";
const char *BILL_FILE = "bills.txt";

typedef struct {
    int id;
    char name[30];
    float price;
} MenuItem;

typedef struct {
    char name[30];
    int qty;
    float subtotal;
} OrderItem;

typedef struct {
    char customer[30];
    OrderItem items[MAX_ITEMS];
    int count;
    float total;
} Order;

void saveMenu(MenuItem menu[], int n);
int loadMenu(MenuItem menu[], int *n);
void showMenu(MenuItem menu[], int n);
void addItem(Order *o, MenuItem menu[], int n);
void generateBill(Order *o);
void viewPreviousOrders();
void clearOrder(Order *o);

int main() {

    MenuItem menu[MAX_MENU];
    int menuCount = 0;
    int choice;

    Order order;

    clearOrder(&order);

    if (!loadMenu(menu, &menuCount)) {

        menu[0] = (MenuItem){101, "Espresso", 60};
        menu[1] = (MenuItem){102, "Cappuccino", 90};
        menu[2] = (MenuItem){103, "Cold Coffee", 110};
        menu[3] = (MenuItem){104, "Masala Chai", 40};
        menu[4] = (MenuItem){105, "Veg Sandwich", 80};
        menu[5] = (MenuItem){106, "French Fries", 90};
        menu[6] = (MenuItem){107, "Chocolate Cake", 150};
        menu[7] = (MenuItem){108, "Mango Smoothie", 120};
        menu[8] = (MenuItem){109, "Brownie", 120};
        menu[9] = (MenuItem){110, "Mineral Water", 20};

        menuCount = 10;

        saveMenu(menu, menuCount);
    }

    printf("\n====================================");
    printf("\n        WELCOME TO KILTAN CAFE");
    printf("\n====================================\n");

    do {

        printf("\n=========== MAIN MENU ===========");
        printf("\n1. View Menu");
        printf("\n2. Add Item To Order");
        printf("\n3. Generate Bill");
        printf("\n4. View Previous Orders");
        printf("\n5. Clear Current Order");
        printf("\n6. Exit");

        printf("\n\nEnter Choice: ");

        scanf("%d", &choice);

        switch (choice) {

            case 1:
                showMenu(menu, menuCount);
                break;

            case 2:
                addItem(&order, menu, menuCount);
                break;

            case 3:
                generateBill(&order);
                break;

            case 4:
                viewPreviousOrders();
                break;

            case 5:
                clearOrder(&order);
                printf("\nCurrent Order Cleared Successfully\n");
                break;

            case 6:
                printf("\nThank You! Visit Again.\n");
                break;

            default:
                printf("\nInvalid Choice\n");
        }

    } while (choice != 6);

    return 0;
}

void saveMenu(MenuItem menu[], int n) {

    FILE *fp = fopen(MENU_FILE, "w");

    int i;

    if (fp == NULL) {

        printf("\nError Opening Menu File\n");
        return;
    }

    fprintf(fp, "%d\n", n);

    for (i = 0; i < n; i++) {

        fprintf(fp,
                "%d|%s|%.2f\n",
                menu[i].id,
                menu[i].name,
                menu[i].price);
    }

    fclose(fp);
}

int loadMenu(MenuItem menu[], int *n) {

    FILE *fp = fopen(MENU_FILE, "r");

    int total, i;

    if (fp == NULL)
        return 0;

    fscanf(fp, "%d\n", &total);

    for (i = 0; i < total && i < MAX_MENU; i++) {

        fscanf(fp,
               "%d|%29[^|]|%f\n",
               &menu[i].id,
               menu[i].name,
               &menu[i].price);
    }

    *n = i;

    fclose(fp);

    return 1;
}

void showMenu(MenuItem menu[], int n) {

    int i;

    printf("\n=============== MENU ===============\n");

    printf("%-5s %-25s %s\n", "ID", "Item", "Price");

    printf("-------------------------------------\n");

    for (i = 0; i < n; i++) {

        printf("%-5d %-25s Rs %.2f\n",
               menu[i].id,
               menu[i].name,
               menu[i].price);
    }

    printf("-------------------------------------\n");
}

void addItem(Order *o, MenuItem menu[], int n) {

    int id, qty;
    int i, found;
    int option;

    if (o->count == 0) {

        getchar();

        printf("\nEnter Customer Name: ");

        fgets(o->customer, 30, stdin);

        o->customer[strcspn(o->customer, "\n")] = '\0';
    }

    while (1) {

        found = -1;

        showMenu(menu, n);

        printf("\nEnter Item ID: ");
        scanf("%d", &id);

        for (i = 0; i < n; i++) {

            if (menu[i].id == id) {

                found = i;
                break;
            }
        }

        if (found == -1) {

            printf("\nItem Not Found\n");
            continue;
        }

        printf("Enter Quantity: ");
        scanf("%d", &qty);

        if (qty <= 0) {

            printf("\nInvalid Quantity\n");
            continue;
        }

        strcpy(o->items[o->count].name,
               menu[found].name);

        o->items[o->count].qty = qty;

        o->items[o->count].subtotal =
            qty * menu[found].price;

        o->total +=
            o->items[o->count].subtotal;

        o->count++;

        printf("\nItem Added Successfully\n");

        printf("\n1. Add More Items");
        printf("\n2. Generate Bill");
        printf("\n3. Return To Main Menu");

        printf("\n\nEnter Choice: ");
        scanf("%d", &option);

        if (option == 1) {

            continue;
        }

        else if (option == 2) {

            generateBill(o);
            return;
        }

        else if (option == 3) {

            return;
        }

        else {

            printf("\nInvalid Choice\n");
            return;
        }
    }
}

void generateBill(Order *o) {

    FILE *fp;

    int i;

    if (o->count == 0) {

        printf("\nNo Items In Order\n");
        return;
    }

    printf("\n============== BILL ==============\n");

    printf("Customer: %s\n", o->customer);

    printf("----------------------------------\n");

    for (i = 0; i < o->count; i++) {

        printf("%-20s x%d = Rs %.2f\n",
               o->items[i].name,
               o->items[i].qty,
               o->items[i].subtotal);
    }

    printf("----------------------------------\n");

    printf("TOTAL = Rs %.2f\n", o->total);

    printf("==================================\n");

    fp = fopen(BILL_FILE, "a");

    if (fp != NULL) {

        fprintf(fp,
                "\n========== BILL ==========\n");

        fprintf(fp,
                "Customer: %s\n",
                o->customer);

        for (i = 0; i < o->count; i++) {

            fprintf(fp,
                    "%-20s x%d = Rs %.2f\n",
                    o->items[i].name,
                    o->items[i].qty,
                    o->items[i].subtotal);
        }

        fprintf(fp,
                "TOTAL = Rs %.2f\n",
                o->total);

        fprintf(fp,
                "==========================\n");

        fclose(fp);

        printf("\nBill Saved Successfully\n");
    }

    clearOrder(o);
}

void viewPreviousOrders() {

    FILE *fp = fopen(BILL_FILE, "r");

    char ch;

    if (fp == NULL) {

        printf("\nNo Previous Orders Found\n");
        return;
    }

    printf("\n========= PREVIOUS ORDERS =========\n");

    while ((ch = fgetc(fp)) != EOF) {

        printf("%c", ch);
    }

    printf("\n===================================\n");

    fclose(fp);
}

void clearOrder(Order *o) {

    strcpy(o->customer, "");

    o->count = 0;

    o->total = 0;
}