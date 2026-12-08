#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct OrderNode {
    int id;
    char itemName[50];
    float price;
    int quantity;
    struct OrderNode *next;
} OrderNode;

OrderNode *menuHead = NULL;
OrderNode *pendingHead = NULL;
OrderNode *historyHead = NULL;

OrderNode* createNode(int id, char name[], float price) {
    OrderNode* n = (OrderNode*)malloc(sizeof(OrderNode));
    if (!n) return NULL;
    n->id = id;
    strcpy(n->itemName, name);
    n->price = price;
    n->quantity = 1;
    n->next = NULL;
    return n;
}

// Menu: add item to the end of the linked list
void addMenuItem(int id, char name[], float price) {
    OrderNode* n = createNode(id, name, price);
    if (!n) return;
    if (!menuHead) {
        menuHead = n;
    } else {
        OrderNode* temp = menuHead;
        while (temp->next) temp = temp->next;
        temp->next = n;
    }
}

// Find menu item by ID
OrderNode* findMenuItem(int id) {
    OrderNode* temp = menuHead;
    while (temp) {
        if (temp->id == id) return temp;
        temp = temp->next;
    }
    return NULL;
}

// Place order: add new node to the rear of the pending list (FIFO)
void placeOrder(int id, int qty) {
    OrderNode* item = findMenuItem(id);
    if (!item) {
        printf("Item not found in menu.\n");
        return;
    }
    OrderNode* n = createNode(0, item->itemName, item->price);
    n->quantity = qty;
    // Add to pending list rear
    if (!pendingHead) {
        pendingHead = n;
    } else {
        OrderNode* temp = pendingHead;
        while (temp->next) temp = temp->next;
        temp->next = n;
    }
    printf("Order placed: %dx %s\n", qty, item->itemName);
}

// Serve order: remove front node from pending, add to history
void serveOrder() {
    if (!pendingHead) {
        printf("No orders to serve.\n");
        return;
    }
    OrderNode* s = pendingHead;
    pendingHead = pendingHead->next;

    // Add to history list front (LIFO style, or could append to rear for FIFO history)
    s->next = historyHead;
    historyHead = s;

    printf("Serving: %dx %s\n", s->quantity, s->itemName);
}

// Display pending orders (traverse linked list)
void displayPending() {
    printf("\n--- Pending Orders ---\n");
    if (!pendingHead) {
        printf("No pending orders.\n");
        return;
    }
    for (OrderNode* t = pendingHead; t; t = t->next) {
        printf("ID: %d | %s | Qty: %d | $%.2f\n", t->id, t->itemName, t->quantity, t->price * t->quantity);
    }
}

// Display history (traverse linked list)
void displayHistory() {
    printf("\n--- Order History ---\n");
    if (!historyHead) {
        printf("No order history.\n");
        return;
    }
    for (OrderNode* t = historyHead; t; t = t->next) {
        printf("ID: %d | %s | Qty: %d | $%.2f\n", t->id, t->itemName, t->quantity, t->price * t->quantity);
    }
}

int main() {
    // Initialize menu
    addMenuItem(101, "Espresso", 2.50);
    addMenuItem(102, "Cappuccino", 3.50);
    addMenuItem(103, "Latte", 4.00);
    addMenuItem(104, "Croissant", 3.00);
    addMenuItem(105, "Muffin", 2.75);

    int choice, id, qty;
    while (1) {
        printf("\n1. Display Menu\n2. Place Order\n3. View Pending Orders\n4. Serve Order\n5. View History\n6. Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) break;
        int c; while ((c = getchar()) != '\n' && c != EOF);
        switch (choice) {
            case 1:
                printf("\n--- Cafe Menu ---\n");
                for (OrderNode* t = menuHead; t; t = t->next) {
                    printf("ID: %d | %-15s | $%.2f\n", t->id, t->itemName, t->price);
                }
                break;
            case 2:
                displayPending(); // just to show menu? no, place order needs menu view
                // Let's just print menu quickly
                printf("\n--- Cafe Menu ---\n");
                for (OrderNode* t = menuHead; t; t = t->next) {
                    printf("ID: %d | %-15s | $%.2f\n", t->id, t->itemName, t->price);
                }
                printf("Item ID: "); if (scanf("%d", &id) != 1) { while((c=getchar())!='\n'); break; }
                printf("Quantity: "); if (scanf("%d", &qty) != 1 || qty < 1) { printf("Invalid.\n"); break; }
                while ((c = getchar()) != '\n' && c != EOF);
                placeOrder(id, qty);
                break;
            case 3:
                displayPending();
                break;
            case 4:
                serveOrder();
                break;
            case 5:
                displayHistory();
                break;
            case 6:
                // Free all nodes
                while (menuHead) { OrderNode* t = menuHead; menuHead = menuHead->next; free(t); }
                while (pendingHead) { OrderNode* t = pendingHead; pendingHead = pendingHead->next; free(t); }
                while (historyHead) { OrderNode* t = historyHead; historyHead = historyHead->next; free(t); }
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }
    // Free on exit
    while (menuHead) { OrderNode* t = menuHead; menuHead = menuHead->next; free(t); }
    while (pendingHead) { OrderNode* t = pendingHead; pendingHead = pendingHead->next; free(t); }
    while (historyHead) { OrderNode* t = historyHead; historyHead = historyHead->next; free(t); }
    return 0;
}