# Cafe Management System in C

A simple, robust terminal-based application to manage a cafe's operations, utilizing core Data Structures like Binary Search Trees, Queues, and Stacks.

## Features
- **Menu Management**: Uses a **Binary Search Tree (BST)** to store and display menu items efficiently.
- **Order Processing**: Uses a **Queue** (First-In, First-Out) to manage pending customer orders.
- **Order History**: Uses a **Stack** (Last-In, First-Out) to track served orders and maintain history.
- **Robust Error Handling**: Includes input validation to prevent crashes from invalid user entries.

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
- Any standard C compiler (GCC, Clang, etc.)
- POSIX-compliant terminal (Linux/macOS) or Windows console
