# Cafe Management System in C

A comprehensive terminal-based Cafe Management System implemented in C, leveraging core data structures such as **Binary Search Trees (BST)** and **Doubly Linked Lists**.

## Features & Data Structures Used

1. **Menu Management (Binary Search Tree - BST)**
   - Store and organize menu items efficiently by Item ID.
   - Automatically display menu items in sorted order via in-order traversal.
   - **Add Menu Item**: Add new items dynamically with custom IDs, names, and prices.
   - **Delete Menu Item**: Remove items from the menu tree.
   - **Mark Item Unavailable**: Toggle item availability without completely deleting them from the menu.

2. **Order Placement & Processing (Doubly Linked List)**
   - **Place Order**: Select available menu items and specify quantities (with a maximum order limit of 100 pieces per order). Automatically computes and displays the total amount to pay.
   - **Pending Orders**: Manage and view all current pending customer orders.
   - **Cancel Order**: Cancel the last placed pending order from the linked list.
   - **Serve Order**: Process pending orders and move them to the history log.
   - **Order History**: Track served orders chronologically using a doubly linked list.

3. **Robust Input Validation**
   - Safe input handling via `scanf` and `fgets` to prevent infinite loops and crashes from invalid user inputs.

## Main Menu Options
1. Show Menu
2. Place Order
3. Pending Orders
4. Serve Order
5. Order History
6. Add Menu Item
7. Delete Menu Item
8. Mark Item Unavailable
9. Cancel Order
10. Exit

## How to Compile and Run
1. Ensure you have a C compiler installed (e.g., GCC).
2. Clone the repository:
   ```bash
   git clone https://github.com/tanjim5158/cafe-management-system-in-c.git
   cd cafe-management-system-in-c
   ```
3. Compile the code:
   ```bash
   gcc -o Cafe_management_System Cafe_management_System.c
   ```
4. Run the program:
   ```bash
   ./Cafe_management_System
   ```

## System Requirements
- Any standard C compiler (GCC, Clang, MSVC, etc.)
- POSIX-compliant terminal (Linux/macOS) or Windows console
