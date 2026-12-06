#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct MenuNode {
    int id;
    char name[50];
    float price;
    struct MenuNode *left, *right;
} MenuNode;

typedef struct Order {
    int orderId;
    char itemName[50];
    int quantity;
    float price;
    struct Order *next;
} Order;

typedef struct {
    Order *front;
    Order *rear;
} OrderQueue;

typedef struct HistoryNode {
    int orderId;
    char itemName[50];
    int quantity;
    float price;
    struct HistoryNode *next;
} HistoryNode;

typedef struct {
    HistoryNode *top;
} OrderStack;

MenuNode* createMenuNode(int id, char name[], float price) {
    MenuNode* newNode = (MenuNode*)malloc(sizeof(MenuNode));
    if (newNode == NULL) return NULL;
    newNode->id = id;
    strcpy(newNode->name, name);
    newNode->price = price;
    newNode->left = newNode->right = NULL;
    return newNode;
}

MenuNode* insertMenu(MenuNode* root, int id, char name[], float price) {
    if (root == NULL) return createMenuNode(id, name, price);
    if (id < root->id) root->left = insertMenu(root->left, id, name, price);
    else if (id > root->id) root->right = insertMenu(root->right, id, name, price);
    return root;
}

MenuNode* searchMenu(MenuNode* root, int id) {
    if (root == NULL || root->id == id) return root;
    if (id < root->id) return searchMenu(root->left, id);
    return searchMenu(root->right, id);
}

void displayMenu(MenuNode* root) {
    if (root != NULL) {
        displayMenu(root->left);
        printf("ID: %d | Name: %-20s | Price: $%.2f\n", root->id, root->name, root->price);
        displayMenu(root->right);
    }
}

void freeTree(MenuNode* root) {
    if (root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

void initQueue(OrderQueue *q) {
    q->front = q->rear = NULL;
}

void enqueue(OrderQueue *q, int id, char name[], int quantity, float price) {
    Order* newNode = (Order*)malloc(sizeof(Order));
    if (newNode == NULL) return;
    newNode->orderId = id;
    strcpy(newNode->itemName, name);
    newNode->quantity = quantity;
    newNode->price = price;
    newNode->next = NULL;
    if (q->rear == NULL) q->front = q->rear = newNode;
    else { q->rear->next = newNode; q->rear = newNode; }
}

Order* dequeue(OrderQueue *q) {
    if (q->front == NULL) return NULL;
    Order* temp = q->front;
    q->front = q->front->next;
    if (q->front == NULL) q->rear = NULL;
    return temp;
}

void displayOrders(OrderQueue *q) {
    Order* temp = q->front;
    if (temp == NULL) { printf("No pending orders.\n"); return; }
    printf("\n--- Pending Orders ---\n");
    while (temp != NULL) {
        printf("Order ID: %d | Item: %-15s | Qty: %d | Total: $%.2f\n",
               temp->orderId, temp->itemName, temp->quantity, temp->price * temp->quantity);
        temp = temp->next;
    }
}

void initStack(OrderStack *s) { s->top = NULL; }

void push(OrderStack *s, int id, char name[], int quantity, float price) {
    HistoryNode* newNode = (HistoryNode*)malloc(sizeof(HistoryNode));
    if (newNode == NULL) return;
    newNode->orderId = id;
    strcpy(newNode->itemName, name);
    newNode->quantity = quantity;
    newNode->price = price;
    newNode->next = s->top;
    s->top = newNode;
}

void displayHistory(OrderStack *s) {
    HistoryNode* temp = s->top;
    if (temp == NULL) { printf("No order history.\n"); return; }
    printf("\n--- Order History (Most Recent First) ---\n");
    while (temp != NULL) {
        printf("Order ID: %d | Item: %-15s | Qty: %d | Total: $%.2f\n",
               temp->orderId, temp->itemName, temp->quantity, temp->price * temp->quantity);
        temp = temp->next;
    }
}

int main() {
    int choice;
    MenuNode* menuRoot = NULL;
    OrderQueue orders; initQueue(&orders);
    OrderStack history; initStack(&history);

    menuRoot = insertMenu(menuRoot, 101, "Espresso", 2.50);
    menuRoot = insertMenu(menuRoot, 102, "Cappuccino", 3.50);
    menuRoot = insertMenu(menuRoot, 103, "Latte", 4.00);
    menuRoot = insertMenu(menuRoot, 104, "Croissant", 3.00);
    menuRoot = insertMenu(menuRoot, 105, "Muffin", 2.75);

    int orderIdCounter = 1;
    while (1) {
        printf("\n=== Cafe Management System ===\n1. Display Menu\n2. Place Order\n3. View Pending Orders\n4. Process Order (Serve)\n5. View Order History\n6. Exit\nEnter choice: ");
        if (scanf("%d", &choice) != 1) break;
        int c; while ((c = getchar()) != '\n' && c != EOF);
        switch (choice) {
            case 1: printf("\n--- Cafe Menu ---\n"); displayMenu(menuRoot); break;
            case 2: {
                int itemId, qty;
                displayMenu(menuRoot);
                printf("\nEnter Menu Item ID to order: ");
                if (scanf("%d", &itemId) != 1) { while((getchar())!='\n'); break; }
                printf("Enter quantity: ");
                if (scanf("%d", &qty) != 1 || qty <= 0) { printf("Invalid quantity.\n"); while((getchar())!='\n'); break; }
                while((getchar())!='\n');
                MenuNode* item = searchMenu(menuRoot, itemId);
                if (item != NULL) {
                    enqueue(&orders, orderIdCounter++, item->name, qty, item->price);
                    printf("Order placed: %d x %s!\n", qty, item->name);
                } else printf("Item not found.\n");
                break;
            }
            case 3: displayOrders(&orders); break;
            case 4: {
                Order* served = dequeue(&orders);
                if (served != NULL) {
                    printf("Serving: Order ID %d (%d x %s)\n", served->orderId, served->quantity, served->itemName);
                    push(&history, served->orderId, served->itemName, served->quantity, served->price);
                    free(served);
                } else printf("No orders to serve.\n");
                break;
            }
            case 5: displayHistory(&history); break;
            case 6: freeTree(menuRoot); return 0;
            default: printf("Invalid choice.\n");
        }
    }
    freeTree(menuRoot);
    return 0;
}
