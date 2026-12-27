#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Menu node (BST)
struct MenuNode {
    int id;
    char name[50];
    float price;
    int available;
    struct MenuNode *left, *right;
};

// Order node (Doubly Linked List)
struct Node {
    int id, qty;
    char name[50];
    float price;
    struct Node *next, *prev;
};

struct MenuNode *menuRoot = NULL;
struct Node *pending = NULL;
struct Node *historyHead = NULL;
struct Node *historyTail = NULL;

// Create a new menu node
struct MenuNode* createMenuNode(int id, char name[], float price) {
    struct MenuNode *newNode = malloc(sizeof(struct MenuNode));
    if (newNode == NULL) return NULL;
    newNode->id = id;
    strcpy(newNode->name, name);
    newNode->price = price;
    newNode->available = 1;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// Insert item into BST
struct MenuNode* insertMenu(struct MenuNode *root, int id, char name[], float price) {
    if (root == NULL) return createMenuNode(id, name, price);
    if (id < root->id)
        root->left = insertMenu(root->left, id, name, price);
    else if (id > root->id)
        root->right = insertMenu(root->right, id, name, price);
    return root;
}

// Search menu item
struct MenuNode* searchMenu(struct MenuNode *root, int id) {
    if (root == NULL || root->id == id) return root;
    if (id < root->id) return searchMenu(root->left, id);
    if(id>root->id) return searchMenu(root->right, id);
}

// Find the smallest node
struct MenuNode* findMin(struct MenuNode *root) {
    while (root->left != NULL)
        root = root->left;
    return root;
}

// Delete menu item
struct MenuNode* deleteMenu(struct MenuNode *root, int id) {
    if (root == NULL) return NULL;
    if (id < root->id)
        root->left = deleteMenu(root->left, id);
    else if (id > root->id)
        root->right = deleteMenu(root->right, id);
    else {
        if (root->left == NULL && root->right == NULL) {
            free(root);
            return NULL;
        }
        else if (root->left == NULL) {
            struct MenuNode *temp = root->right;
            free(root);
            return temp;
        }
        else if (root->right == NULL) {
            struct MenuNode *temp = root->left;
            free(root);
            return temp;
        }
        else {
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

// Mark item unavailable
void markItemUnavailable(struct MenuNode **root, int id) {
    if (*root == NULL) return;
    if ((*root)->id == id && (*root)->available==0)
        (*root)->available = 1;
    else if ((*root)->id == id && (*root)->available==1)
        (*root)->available = 0;
    else if (id < (*root)->id)
        markItemUnavailable(&(*root)->left, id);
    else
        markItemUnavailable(&(*root)->right, id);
}

// Display menu
void displayMenu(struct MenuNode *root) {
    if (root != NULL) {
        displayMenu(root->left);
        if (root->available)
            printf("%d. %s - $%.2f\n", root->id, root->name, root->price);
        else
            printf("%d. %s - $%.2f (Unavailable)\n", root->id, root->name, root->price);
        displayMenu(root->right);
    }
}

// Create a new order node
struct Node* createNode(int id, char name[], float price, int qty) {
    struct Node *newNode = malloc(sizeof(struct Node));
    if (newNode == NULL) return NULL;
    newNode->id = id;
    strcpy(newNode->name, name);
    newNode->price = price;
    newNode->qty = qty;
    newNode->next = NULL;
    newNode->prev = NULL;
    return newNode;
}

// Place a new order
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
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }
    if (pending == NULL)
        pending = newNode;
    else {
        struct Node *p = pending;
        while (p->next != NULL)
            p = p->next;
        p->next = newNode;
        newNode->prev = p;
    }
    printf("Order placed successfully!\n");
    printf("Total amount to pay: $%.2f\n", item->price * qty);
}

// Show pending orders
void showPending() {
    struct Node *temp = pending;
    printf("\n--- Pending Orders ---\n");
    if (temp == NULL) {
        printf("No pending orders.\n");
        return;
    }
    while (temp != NULL) {
        printf("ID: %d | %s | Qty: %d | Total: $%.2f\n", temp->id, temp->name, temp->qty, temp->price * temp->qty);
        temp = temp->next;
    }
}

// Serve the first pending order
void serveOrder() {
    if (pending == NULL) {
        printf("No orders to serve.\n");
        return;
    }
    struct Node *temp = pending;
    pending = pending->next;
    if (pending != NULL)
        pending->prev = NULL;
    temp->next = NULL;
    temp->prev = NULL;
    if (historyHead == NULL) {
        historyHead = temp;
        historyTail = temp;
    }
    else {
        historyTail->next = temp;
        temp->prev = historyTail;
        historyTail = temp;
    }
    printf("Served: %s\n", temp->name);
}

// Show order history
void showHistory() {
    struct Node *temp = historyHead;
    printf("\n--- Order History ---\n");
    if (temp == NULL) {
        printf("No order history.\n");
        return;
    }
    while (temp != NULL) {
        printf("ID: %d | %s | Qty: %d | Total: $%.2f\n", temp->id, temp->name, temp->qty, temp->price * temp->qty);
        temp = temp->next;
    }
}

// Cancel the last pending order
void cancelOrder() {
    if (pending == NULL) {
        printf("No pending orders to cancel.\n");
        return;
    }
    if (pending->next == NULL) {
        struct Node *temp = pending;
        pending = NULL;
        printf("Last order cancelled: %s\n", temp->name);
        free(temp);
        return;
    }
    struct Node *temp = pending;
    while (temp->next != NULL)
        temp = temp->next;
    temp->prev->next = NULL;
    printf("Last order cancelled: %s\n", temp->name);
    free(temp);
}

// Main function
int main() {
    menuRoot = insertMenu(menuRoot, 103, "Latte", 4.00);
    insertMenu(menuRoot, 101, "Espresso", 2.50);
    insertMenu(menuRoot, 102, "Cappuccino", 3.50);
    insertMenu(menuRoot, 104, "Black Coffee", 3.00);
    insertMenu(menuRoot, 105, "Muffin", 2.75);

    int choice, id, qty;
    float price;
    char name[50];
    int c;

    while (1) {
        printf("\n1. Show Menu");
        printf("\n2. Place Order");
        printf("\n3. Pending Orders");
        printf("\n4. Serve Order");
        printf("\n5. Order History");
        printf("\n6. Add Menu Item");
        printf("\n7. Delete Menu Item");
        printf("\n8. Mark Item Unavailable");
        printf("\n9. Cancel Order");
        printf("\n10. Exit");
        printf("\nEnter choice: ");

        if (scanf("%d", &choice) != 1) {
            while ((c = getchar()) != '\n' && c != EOF);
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
                    while ((c = getchar()) != '\n' && c != EOF);
                    printf("Invalid input!\n");
                    break;
                }
                printf("Enter quantity: ");
                if (scanf("%d", &qty) != 1) {
                    while ((c = getchar()) != '\n' && c != EOF);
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
                    while ((c = getchar()) != '\n' && c != EOF);
                    printf("Invalid input!\n");
                    break;
                }
                if (searchMenu(menuRoot, id) != NULL) {
                    printf("ID already exists!\n");
                    break;
                }
                printf("Enter item name: ");
                while ((c = getchar()) != '\n' && c != EOF);
                if (fgets(name, sizeof(name), stdin) == NULL) {
                    printf("Invalid name!\n");
                    break;
                }
                name[strcspn(name, "\n")] = '\0';
                printf("Enter item price: ");
                if (scanf("%f", &price) != 1) {
                    while ((c = getchar()) != '\n' && c != EOF);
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
                    while ((c = getchar()) != '\n' && c != EOF);
                    printf("Invalid input!\n");
                    break;
                }
                if (searchMenu(menuRoot, id) != NULL) {
                    menuRoot = deleteMenu(menuRoot, id);
                    printf("Item deleted successfully!\n");
                }
                else
                    printf("Item not found!\n");
                break;

            case 8:
                printf("\n--- Cafe Menu ---\n");
                displayMenu(menuRoot);
                printf("Enter item ID: ");
                if (scanf("%d", &id) != 1) {
                    while ((c = getchar()) != '\n' && c != EOF);
                    printf("Invalid input!\n");
                    break;
                }
                if (searchMenu(menuRoot, id) != NULL) {
                    markItemUnavailable(&menuRoot, id);
                    printf("Item marked unavailable.\n");
                }
                else
                    printf("Item not found!\n");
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
