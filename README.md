# Order Lifecycle Tracker with Deep-Copy Snapshots

## Project Overview
The **Order Lifecycle Tracker** is a C++ console-based project that models an e-commerce order as it moves through different stages: **Placed, Packed, Shipped, and Delivered**.

It stores the items in an order, their quantities, order notes, and the current order state. The project also creates a snapshot of an order so that the saved version can be compared with the original after changes are made.

## Objectives
- Represent an e-commerce order and its items using C++ classes.
- Track changes to order status, item quantities, and notes.
- Demonstrate constructors, a copy constructor, a destructor, and the `this` pointer.
- Demonstrate **deep copying**, so changes to the original order do not change the saved snapshot.
- Compare the original order with its snapshot to identify changes.

## Main Features
- Create an order containing multiple items.
- Display order details, notes, quantities, and status.
- Update an item's quantity and edit order notes.
- Move an order through Packed, Shipped, and Delivered states.
- Create a deep-copy snapshot of an order.
- Compare the snapshot with the updated original order.
- Release dynamically allocated memory using the destructor.

## Classes Used

### 1. `Item`
Stores an item's name and quantity.

### 2. `Order`
Stores the order's items, notes, and current state. It provides functions to display and update the order, create a deep copy, and release allocated memory.

### 3. `OrderTracker`
Provides a static `compare()` function to compare a saved snapshot with the original order and report differences.

## Concepts Demonstrated
- Classes and objects
- Default and parameterized constructors
- Copy constructor
- Dynamic memory allocation using `new[]`
- Deep copy of a dynamically allocated array
- Destructor and memory management using `delete[]`
- Encapsulation through private data members
- Function chaining using methods that return `*this`
- Comparison of object states

## How Deep Copy Works
When the snapshot is created with `Order snapshot(original);`, the copy constructor allocates a separate array for the snapshot and copies each item into it. The notes and state are copied as well.

After that, updating the original order does not change the snapshot. The snapshot preserves the order's earlier data, allowing the program to compare the saved and updated versions.

## How to Compile and Run

You need a C++ compiler such as `g++`.

1. Save the source code in a file named `main.cpp`.
2. Open a terminal in the folder containing the file.
3. Compile the program:

   ```bash
   g++ main.cpp -o order_tracker
   ```

4. Run it:

   **Windows**
   ```bash
   .\order_tracker.exe
   ```

   **Linux / macOS**
   ```bash
   ./order_tracker
   ```

## Expected Program Behaviour
The program:
1. Creates an order containing a Laptop and a Mouse.
2. Displays the original order.
3. Creates a snapshot using the copy constructor.
4. Changes the original Laptop quantity, notes, and order status.
5. Displays both the updated original and the unchanged snapshot.
6. Prints the differences between the two orders.
7. Releases dynamically allocated item arrays when the objects are destroyed.

Exact output may include constructor and destructor messages.

## Real-World Use
E-commerce systems need to track order progress and preserve records of earlier order details. A snapshot-like approach can help demonstrate how an earlier version of an order can be kept separate from later updates. This project is an educational console demonstration, not a production order-management system.

## Limitations
- The program uses sample data written directly in the source code.
- It does not store orders permanently in a database or file.
- It does not provide a graphical user interface.
- It does not validate every possible input or enforce legal order-state transitions.
- `getItemName()` assumes the supplied index is valid; callers should validate indices before using it.

## Project Domain
**E-commerce**

## Language
**C++**
