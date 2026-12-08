#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// BST Node for Menu Items
struct MenuNode {
    int id;
    char name[50];
    float price;
    int available;  // 1 = Available, 0 = Unavailable
    struct MenuNode *left, *right;
};

// Doubly Linked List Node for Orders and History
struct Node {
    int id, qty;
    char name[50];
    float price;
    struct Node *next;
    struct Node *prev;
};

struct MenuNode *menuRoot = NULL;
struct Node *pending = NULL;
struct Node *historyHead = NULL;
struct Node *historyTail = NULL;

// --- BST Functions for Menu ---

struct MenuNode* createMenuNode(int id, char name[], float price) {
    struct MenuNode *newNode = malloc(sizeof(struct MenuNode));
    if (!newNode) return NULL;
    newNode->id = id;
    strcpy(newNode->name, name);
    newNode->price = price;
    newNode->available = 1;  // Default: Available
    newNode->left = newNode->right = NULL;
    return newNode;
}

struct MenuNode* insertMenu(struct MenuNode* root, int id, char name[], float price) {
    if (root == NULL) return createMenuNode(id, name, price);
    if (id < root->id) root->left = insertMenu(root->left, id, name, price);
    else if (id > root->id) root->right = insertMenu(root->right, id, name, price);
    return root;
}

struct MenuNode* findMin(struct MenuNode* root) {
    while (root->left != NULL) root = root->left;
    return root;
}

struct MenuNode* deleteMenu(struct MenuNode* root, int id) {
    if (root == NULL) return NULL;

    if (id < root->id) {
        root->left = deleteMenu(root->left, id);
    } else if (id > root->id) {
        root->right = deleteMenu(root->right, id);
    } else {
        // Node found
        if (root->left == NULL && root->right == NULL) {
            free(root);
            return NULL;
        } else if (root->left == NULL) {
            struct MenuNode *temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            struct MenuNode *temp = root->left;
            free(root);
            return temp;
        } else {
            struct MenuNode *temp = findMin(root->right);
            root->id = temp->id;
            strcpy(root->name, temp->name);
            root->price = temp->price;
            root->available = temp->available;
            root->right = deleteMenu(root->right, temp->id);
        }
    }
    return root;
}

struct MenuNode* searchMenu(struct MenuNode* root, int id) {
    if (root == NULL || root->id == id) return root;
    if (id < root->id) return searchMenu(root->left, id);
    return searchMenu(root->right, id);
}

// Helper: Mark menu item as unavailable
void markItemUnavailable(struct MenuNode** root, int id) {
    if (!root || !*root) return;
    if ((*root)->id == id) {
        (*root)->available = 0;
    } else if (id < (*root)->id) {
        markItemUnavailable(&(*root)->left, id);
    } else {
        markItemUnavailable(&(*root)->right, id);
    }
}

void displayMenu(struct MenuNode* root) {
    if (root != NULL) {
        displayMenu(root->left);
        if (root->available)
            printf("%d. %s - $%.2f\n", root->id, root->name, root->price);
        else
            printf("%d. %s - $%.2f (Unavailable)\n", root->id, root->name, root->price);
        displayMenu(root->right);
    }
}

// --- Linked List Functions for Orders ---

struct Node* createNode(int id, char name[], float price, int qty) {
    struct Node *newNode = malloc(sizeof(struct Node));
    if (!newNode) return NULL;
    newNode->id = id;
    strcpy(newNode->name, name);
    newNode->price = price;
    newNode->qty = qty;
    newNode->next = newNode->prev = NULL;
    return newNode;
}

void placeOrder(int id, int qty) {
    struct MenuNode *item = searchMenu(menuRoot, id);
    if (item == NULL) {
        printf("Item not found!\n");
        return;
    }
    if (item->available == 0) {
        printf("Item is currently unavailable!\n");
        return;
    }
    if (qty > 100) {
        printf("You can order maximum 100 pieces.\n");
        printf("Please place the order again.\n");
        return;
    }

    struct Node *newNode = createNode(id, item->name, item->price, qty);
    if (!newNode) {
        printf("Error: Memory allocation failed.\n");
        return;
    }

    if (pending == NULL) {
        pending = newNode;
    } else {
        struct Node *p = pending;
        while (p->next != NULL) p = p->next;
        p->next = newNode;
        newNode->prev = p;
    }

    printf("Order placed successfully!\n");
    printf("Total amount to pay: $%.2f\n", item->price * qty);
}

void showPending() {
    struct Node *temp = pending;
    printf("\n--- Pending Orders ---\n");
    if (!temp) { printf("No pending orders.\n"); return; }
    while (temp != NULL) {
        printf("ID: %d | %s | Qty: %d | Total: $%.2f\n", temp->id, temp->name, temp->qty, temp->price * temp->qty);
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
    if (pending != NULL) pending->prev = NULL;

    temp->next = temp->prev = NULL;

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
    if (!temp) { printf("No order history.\n"); return; }
    while (temp != NULL) {
        printf("ID: %d | %s | Qty: %d | Total: $%.2f\n", temp->id, temp->name, temp->qty, temp->price * temp->qty);
        temp = temp->next;
    }
}

// Cancel the last pending order from the linked list
void cancelOrder() {
    if (pending == NULL) {
        printf("No pending orders to cancel.\n");
        return;
    }

    // If there is only one order in the pending list
    if (pending->next == NULL) {
        struct Node *temp = pending;
        pending = NULL;
        printf("Last order cancelled: %s\n", temp->name);
        free(temp);
        return;
    }

    // Traverse to the last node of the doubly linked list
    struct Node *temp = pending;
    while (temp->next != NULL) {
        temp = temp->next;
    }

    // Unlink the last node
    temp->prev->next = NULL;

    printf("Last order cancelled: %s\n", temp->name);
    free(temp);
}

int main() {
    menuRoot = insertMenu(menuRoot, 103, "Latte", 4.00);
    insertMenu(menuRoot, 101, "Espresso", 2.50);
    insertMenu(menuRoot, 102, "Cappuccino", 3.50);
    insertMenu(menuRoot, 104, "Black Coffee", 3.00);
    insertMenu(menuRoot, 105, "Muffin", 2.75);

    int choice, id, qty;
    float price;
    char name[50];

    while (1) {
        printf("\n1. Show Menu\n2. Place Order\n3. Pending Orders\n4. Serve Order\n5. Order History\n6. Add Menu Item\n7. Delete Menu Item\n8. Mark Item Unavailable\n9. Cancel Order\n10. Exit\nEnter choice: ");
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid input!\n");
            continue;
        }

        switch (choice) {
            case 1:
                printf("\n--- Cafe Menu ---\n");
                displayMenu(menuRoot);
                break;
            case 2:
                printf("\n--- Cafe Menu ---\n");
                displayMenu(menuRoot);
                printf("Enter item ID: ");
                if (scanf("%d", &id) != 1) {
                    while (getchar() != '\n');
                    printf("Invalid input!\n");
                    break;
                }

                printf("Enter quantity: ");
                if (scanf("%d", &qty) != 1) {
                    while (getchar() != '\n');
                    printf("Invalid input!\n");
                    break;
                }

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
                printf("Enter item ID: ");
                if (scanf("%d", &id) != 1) {
                    while (getchar() != '\n');
                    printf("Invalid input!\n");
                    break;
                }

                if (searchMenu(menuRoot, id) != NULL) {
                    printf("ID already exists!\n");
                    break;
                }

                printf("Enter item name: ");
                while (getchar() != '\n');
                if (fgets(name, sizeof(name), stdin) != NULL) {
                    name[strcspn(name, "\n")] = '\0';
                }

                printf("Enter item price: ");
                if (scanf("%f", &price) != 1) {
                    while (getchar() != '\n');
                    printf("Invalid input!\n");
                    break;
                }

                menuRoot = insertMenu(menuRoot, id, name, price);
                printf("Menu item added successfully!\n");

                break;
            case 7:
                printf("\n--- Cafe Menu ---\n");
                displayMenu(menuRoot);
                printf("Enter item ID to delete: ");
                if (scanf("%d", &id) != 1) {
                    while (getchar() != '\n');
                    printf("Invalid input!\n");
                    break;
                }

                if (searchMenu(menuRoot, id) != NULL) {
                    menuRoot = deleteMenu(menuRoot, id);
                    printf("Item deleted successfully!\n");
                } else {
                    printf("Item not found!\n");
                }

                break;
            case 8:
                printf("\n--- Cafe Menu ---\n");
                displayMenu(menuRoot);
                printf("Enter item ID: ");
                if (scanf("%d", &id) != 1) {
                    while (getchar() != '\n');
                    printf("Invalid input!\n");
                    break;
                }

                if (searchMenu(menuRoot, id) != NULL) {
                    markItemUnavailable(&menuRoot, id);
                    printf("Item marked unavailable.\n");
                } else {
                    printf("Item not found!\n");
                }
                break;
            case 9:
                printf("\n--- Cancel Last Pending Order ---\n");
                cancelOrder();
                break;
            case 10:
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}
