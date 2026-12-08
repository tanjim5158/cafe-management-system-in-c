#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    int id, qty;
    char name[50];
    float price;
    struct Node *next;
    struct Node *prev;
};

struct Node *menu = NULL;
struct Node *pending = NULL;
struct Node *historyHead = NULL;
struct Node *historyTail = NULL;

struct Node* createNode(int id, char name[], float price, int qty) {
    struct Node *newNode = malloc(sizeof(struct Node));

    if (newNode == NULL)
        return NULL;

    newNode->id = id;
    strcpy(newNode->name, name);
    newNode->price = price;
    newNode->qty = qty;
    newNode->next = NULL;
    newNode->prev = NULL;

    return newNode;
}

void addMenu(int id, char name[], float price) {
    struct Node *newNode = createNode(id, name, price, 1);

    if (newNode == NULL) return;

    if (menu == NULL) {
        menu = newNode;
    } else {
        struct Node *temp = menu;

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
        newNode->prev = temp;
    }
}

void showMenu() {
    struct Node *temp = menu;

    printf("\n--- Cafe Menu ---\n");

    while (temp != NULL) {
        printf("%d. %s - $%.2f\n",
               temp->id, temp->name, temp->price);
        temp = temp->next;
    }
}

void placeOrder(int id, int qty) {
    struct Node *temp = menu;

    while (temp != NULL && temp->id != id)
        temp = temp->next;

    if (temp == NULL) {
        printf("Item not found!\n");
        return;
    }

    struct Node *newNode =
        createNode(id, temp->name, temp->price, qty);

    if (newNode == NULL) return;

    if (pending == NULL) {
        pending = newNode;
    } else {
        struct Node *p = pending;

        while (p->next != NULL)
            p = p->next;

        p->next = newNode;
        newNode->prev = p;
    }

    printf("Order placed successfully!\n");
}

void showPending() {
    struct Node *temp = pending;

    printf("\n--- Pending Orders ---\n");

    if (temp == NULL) {
        printf("No pending orders.\n");
        return;
    }

    while (temp != NULL) {
        printf("%s | Qty: %d | Total: $%.2f\n",
               temp->name, temp->qty,
               temp->price * temp->qty);

        temp = temp->next;
    }
}

void serveOrder() {
    if (pending == NULL) {
        printf("No orders to serve.\n");
        return;
    }

    struct Node *temp = pending;
    pending = pending->next;
    if (pending != NULL) {
        pending->prev = NULL;
    }

    temp->next = NULL;
    temp->prev = NULL;

    if (historyHead == NULL) {
        historyHead = historyTail = temp;
    } else {
        historyTail->next = temp;
        temp->prev = historyTail;
        historyTail = temp;
    }

    printf("Served: %s\n", temp->name);
}

void showHistory() {
    struct Node *temp = historyHead;

    printf("\n--- Order History ---\n");

    if (temp == NULL) {
        printf("No order history.\n");
        return;
    }

    while (temp != NULL) {
        printf("%s | Qty: %d | Total: $%.2f\n",
               temp->name, temp->qty,
               temp->price * temp->qty);

        temp = temp->next;
    }
}

int main() {
    addMenu(101, "Espresso", 2.50);
    addMenu(102, "Cappuccino", 3.50);
    addMenu(103, "Latte", 4.00);
    addMenu(104, "Croissant", 3.00);
    addMenu(105, "Muffin", 2.75);

    int choice, id, qty;

    while (1) {
        printf("\n1. Show Menu");
        printf("\n2. Place Order");
        printf("\n3. Pending Orders");
        printf("\n4. Serve Order");
        printf("\n5. Order History");
        printf("\n6. Exit");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                showMenu();
                break;

            case 2:
                showMenu();

                printf("Enter item ID: ");
                scanf("%d", &id);

                printf("Enter quantity: ");
                scanf("%d", &qty);

                if (qty > 0)
                    placeOrder(id, qty);
                else
                    printf("Invalid quantity!\n");

                break;

            case 3:
                showPending();
                break;

            case 4:
                serveOrder();
                break;

            case 5:
                showHistory();
                break;

            case 6:
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}
