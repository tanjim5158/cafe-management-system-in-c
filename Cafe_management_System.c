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
    float price;
    struct HistoryNode *next;
} HistoryNode;

typedef struct {
    HistoryNode *top;
} OrderStack;

// Creates a new menu node with the given ID, name, and price
MenuNode* createMenuNode(int id, char name[], float price) {
    MenuNode* newNode = (MenuNode*)malloc(sizeof(MenuNode));
    if (newNode == NULL) {
        printf("Error: Memory allocation failed.\n");
        return NULL;
    }

    newNode->id = id;
    strcpy(newNode->name, name);
    newNode->price = price;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

// Inserts a new menu item into the Binary Search Tree
MenuNode* insertMenu(MenuNode* root, int id, char name[], float price) {
    if (root == NULL) {
        return createMenuNode(id, name, price);
    }

    if (id < root->id) {
        root->left = insertMenu(root->left, id, name, price);
    }
    else if (id > root->id) {
        root->right = insertMenu(root->right, id, name, price);
    }

    return root;
}

// Searches for a menu item by ID in the Binary Search Tree
MenuNode* searchMenu(MenuNode* root, int id) {
    if (root == NULL || root->id == id) {
        return root;
    }

    if (id < root->id) {
        return searchMenu(root->left, id);
    }

    return searchMenu(root->right, id);
}

// Displays all menu items in the tree
void displayMenu(MenuNode* root) {
    if (root != NULL) {
        displayMenu(root->left);
        printf("ID: %d | Name: %-20s | Price: $%.2f\n",
               root->id, root->name, root->price);
        displayMenu(root->right);
    }
}

// Frees all memory used by the menu tree
void freeTree(MenuNode* root) {
    if (root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

// Initializes an empty order queue
void initQueue(OrderQueue *q) {
    q->front = NULL;
    q->rear = NULL;
}

// Adds a new order to the rear of the queue
void enqueue(OrderQueue *q, int id, char name[], float price) {
    Order* newNode = (Order*)malloc(sizeof(Order));
    if (newNode == NULL) {
        printf("Error: Memory allocation failed. Could not add order.\n");
        return;
    }

    newNode->orderId = id;
    strcpy(newNode->itemName, name);
    newNode->price = price;
    newNode->next = NULL;

    if (q->rear == NULL) {
        q->front = newNode;
        q->rear = newNode;
        return;
    }

    q->rear->next = newNode;
    q->rear = newNode;
}

// Removes and returns the order at the front of the queue
Order* dequeue(OrderQueue *q) {
    if (q->front == NULL) {
        return NULL;
    }

    Order* temp = q->front;
    q->front = q->front->next;

    if (q->front == NULL) {
        q->rear = NULL;
    }

    return temp;
}

// Displays all pending orders in the queue
void displayOrders(OrderQueue *q) {
    Order* temp = q->front;
    if (temp == NULL) {
        printf("No pending orders.\n");
        return;
    }

    printf("\n--- Pending Orders ---\n");
    while (temp != NULL) {
        printf("Order ID: %d | Item: %-20s | Price: $%.2f\n",
               temp->orderId, temp->itemName, temp->price);
        temp = temp->next;
    }
}

// Initializes an empty order history stack
void initStack(OrderStack *s) {
    s->top = NULL;
}

// Adds a new order to the top of the stack
void push(OrderStack *s, int id, char name[], float price) {
    HistoryNode* newNode = (HistoryNode*)malloc(sizeof(HistoryNode));
    if (newNode == NULL) {
        printf("Error: Memory allocation failed. Could not add to history.\n");
        return;
    }

    newNode->orderId = id;
    strcpy(newNode->itemName, name);
    newNode->price = price;
    newNode->next = s->top;
    s->top = newNode;
}

// Displays the order history
void displayHistory(OrderStack *s) {
    HistoryNode* temp = s->top;
    if (temp == NULL) {
        printf("No order history.\n");
        return;
    }

    printf("\n--- Order History (Most Recent First) ---\n");
    while (temp != NULL) {
        printf("Order ID: %d | Item: %-20s | Price: $%.2f\n",
               temp->orderId, temp->itemName, temp->price);
        temp = temp->next;
    }
}

int main() {
    int choice;
    MenuNode* menuRoot = NULL;
    OrderQueue orders;
    initQueue(&orders);
    OrderStack history;
    initStack(&history);

    menuRoot = insertMenu(menuRoot, 101, "Espresso", 2.50);
    menuRoot = insertMenu(menuRoot, 102, "Cappuccino", 3.50);
    menuRoot = insertMenu(menuRoot, 103, "Latte", 4.00);
    menuRoot = insertMenu(menuRoot, 104, "Croissant", 3.00);
    menuRoot = insertMenu(menuRoot, 105, "Muffin", 2.75);

    int orderIdCounter = 1;

    while (1) {
        printf("\n=== Cafe Management System ===\n");
        printf("1. Display Menu\n");
        printf("2. Place Order\n");
        printf("3. View Pending Orders\n");
        printf("4. Process Order (Serve)\n");
        printf("5. View Order History\n");
        printf("6. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            break;
        }

        int c;
        while ((c = getchar()) != '\n' && c != EOF);

        switch (choice) {
            case 1:
                printf("\n--- Cafe Menu ---\n");
                displayMenu(menuRoot);
                break;

            case 2: {
                int itemId;
                printf("\n--- Cafe Menu ---\n");
                displayMenu(menuRoot);
                printf("\nEnter Menu Item ID to order: ");

                if (scanf("%d", &itemId) != 1) {
                    printf("Invalid input.\n");
                    while ((getchar()) != '\n');
                    break;
                }
                while ((getchar()) != '\n');

                MenuNode* item = searchMenu(menuRoot, itemId);
                if (item != NULL) {
                    enqueue(&orders, orderIdCounter++, item->name, item->price);
                    printf("Order placed successfully for %s!\n", item->name);
                }
                else {
                    printf("Item not found in menu.\n");
                }
                break;
            }

            case 3:
                displayOrders(&orders);
                break;

            case 4: {
                Order* served = dequeue(&orders);
                if (served != NULL) {
                    printf("Serving: Order ID %d (%s)\n", served->orderId, served->itemName);
                    push(&history, served->orderId, served->itemName, served->price);
                    free(served);
                }
                else {
                    printf("No orders to serve.\n");
                }
                break;
            }

            case 5:
                displayHistory(&history);
                break;

            case 6:
                printf("Exiting system. Goodbye!\n");
                freeTree(menuRoot);
                return 0;

            default:
                printf("Invalid choice.\n");
                break;
        }
    }

    freeTree(menuRoot);
    return 0;
}
