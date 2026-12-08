#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct MenuNode {
    int id;
    char name[50];
    float price;
    struct MenuNode *left;
    struct MenuNode *right;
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
    if (!newNode) {
        return NULL;
    }
    newNode->id = id;
    strcpy(newNode->name, name);
    newNode->price = price;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

MenuNode* insertMenu(MenuNode* root, int id, char name[], float price) {
    if (!root) {
        return createMenuNode(id, name, price);
    }
    if (id < root->id) {
        root->left = insertMenu(root->left, id, name, price);
    } else if (id > root->id) {
        root->right = insertMenu(root->right, id, name, price);
    }
    return root;
}

MenuNode* searchMenu(MenuNode* root, int id) {
    if (!root || root->id == id) {
        return root;
    }
    if (id < root->id) {
        return searchMenu(root->left, id);
    }
    return searchMenu(root->right, id);
}

void displayMenu(MenuNode* root) {
    if (root) {
        displayMenu(root->left);
        printf("ID: %d | %-20s | $%.2f\n", root->id, root->name, root->price);
        displayMenu(root->right);
    }
}

void freeTree(MenuNode* root) {
    if (root) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

void initQueue(OrderQueue *q) {
    q->front = NULL;
    q->rear = NULL;
}

void enqueue(OrderQueue *q, int id, char name[], int qty, float price) {
    Order* n = (Order*)malloc(sizeof(Order));
    if (!n) {
        return;
    }
    n->orderId = id;
    strcpy(n->itemName, name);
    n->quantity = qty;
    n->price = price;
    n->next = NULL;
    if (!q->rear) {
        q->front = q->rear = n;
    } else {
        q->rear->next = n;
        q->rear = n;
    }
}

Order* dequeue(OrderQueue *q) {
    if (!q->front) {
        return NULL;
    }
    Order* t = q->front;
    q->front = q->front->next;
    if (!q->front) {
        q->rear = NULL;
    }
    return t;
}

void displayOrders(OrderQueue *q) {
    for (Order* t = q->front; t; t = t->next) {
        printf("ID: %d | %-15s | Qty: %d | $%.2f\n", t->orderId, t->itemName, t->quantity, t->price * t->quantity);
    }
    if (!q->front) {
        printf("No pending orders.\n");
    }
}

void initStack(OrderStack *s) {
    s->top = NULL;
}

void push(OrderStack *s, int id, char name[], int qty, float price) {
    HistoryNode* n = (HistoryNode*)malloc(sizeof(HistoryNode));
    if (!n) {
        return;
    }
    n->orderId = id;
    strcpy(n->itemName, name);
    n->quantity = qty;
    n->price = price;
    n->next = s->top;
    s->top = n;
}

void displayHistory(OrderStack *s) {
    for (HistoryNode* t = s->top; t; t = t->next) {
        printf("ID: %d | %-15s | Qty: %d | $%.2f\n", t->orderId, t->itemName, t->quantity, t->price * t->quantity);
    }
    if (!s->top) {
        printf("No order history.\n");
    }
}

int main() {
    int c;
    int choice;
    MenuNode* menuRoot = NULL;
    OrderQueue orders;
    initQueue(&orders);
    OrderStack history;
    initStack(&history);

    menuRoot = insertMenu(menuRoot, 101, "Espresso", 2.50);
    insertMenu(menuRoot, 102, "Cappuccino", 3.50);
    insertMenu(menuRoot, 103, "Latte", 4.00);
    insertMenu(menuRoot, 104, "Croissant", 3.00);
    insertMenu(menuRoot, 105, "Muffin", 2.75);

    int orderIdCounter = 1;

    while (1) {
        printf("\n1. Menu | 2. Order | 3. Orders | 4. Serve | 5. History | 6. Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) {
            break;
        }
        while ((c = getchar()) != '\n' && c != EOF);

        switch (choice) {
            case 1: {
                printf("\nMenu:\n");
                displayMenu(menuRoot);
                break;
            }
            case 2: {
                int id;
                int qty;
                displayMenu(menuRoot);
                printf("Item ID: ");
                if (scanf("%d", &id) != 1) {
                    while ((c = getchar()) != '\n' && c != EOF);
                    break;
                }
                while ((c = getchar()) != '\n' && c != EOF);
                printf("Qty: ");
                if (scanf("%d", &qty) != 1 || qty < 1) {
                    printf("Invalid.\n");
                    break;
                }
                while ((c = getchar()) != '\n' && c != EOF);
                MenuNode* it = searchMenu(menuRoot, id);
                if (it) {
                    enqueue(&orders, orderIdCounter++, it->name, qty, it->price);
                    printf("Order: %dx %s\n", qty, it->name);
                } else {
                    printf("Not found.\n");
                }
                break;
            }
            case 3: {
                displayOrders(&orders);
                break;
            }
            case 4: {
                Order* s = dequeue(&orders);
                if (s) {
                    printf("Serving: %dx %s\n", s->quantity, s->itemName);
                    push(&history, s->orderId, s->itemName, s->quantity, s->price);
                    free(s);
                } else {
                    printf("No orders.\n");
                }
                break;
            }
            case 5: {
                displayHistory(&history);
                break;
            }
            case 6: {
                freeTree(menuRoot);
                return 0;
            }
            default: {
                printf("Invalid.\n");
                break;
            }
        }
    }

    freeTree(menuRoot);
    return 0;
}
