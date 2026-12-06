#include <iostream>
#include <string>
using namespace std;

// Class 1: Item
class Item {
public:
    string name;
    int quantity;

    Item() {
        name = "Unknown";
        quantity = 0;
    }

    Item(string n, int q) {
        name = n;
        quantity = q;
    }
};

// Class 2: Order
class Order {
private:
    int itemCount;
    Item* items;
    string notes;
    string state;

public:
    // Default constructor
    Order() {
        itemCount = 0;
        items = nullptr;
        notes = "";
        state = "Placed";

        cout << "Default constructor called\n";
    }

    // Parameterized constructor
    Order(int count, Item source[], string n) {
        itemCount = count;
        items = new Item[itemCount];

        for (int i = 0; i < itemCount; i++) {
            items[i] = source[i];
        }

        notes = n;
        state = "Placed";

        cout << "Parameterized constructor called\n";
    }

    // Copy constructor: Deep copy
    Order(const Order& other) {
        itemCount = other.itemCount;
        items = new Item[itemCount];

        for (int i = 0; i < itemCount; i++) {
            items[i] = other.items[i];
        }

        notes = other.notes;
        state = other.state;

        cout << "Copy constructor called\n";
    }

    // Display order details
    void display() const {
        cout << "State: " << state << endl;
        cout << "Notes: " << notes << endl;

        for (int i = 0; i < itemCount; i++) {
            cout << "Item: " << items[i].name
                 << ", Quantity: "
                 << items[i].quantity << endl;
        }
    }

    // Update item quantity
    void updateQuantity(int index, int quantity) {
        if (index >= 0 && index < itemCount) {
            items[index].quantity = quantity;
        }
    }

    // Update notes
    Order& updateNotes(string n) {
        notes = n;
        return *this;
    }

    // Change order state
    Order& pack() {
        state = "Packed";
        return *this;
    }

    Order& ship() {
        state = "Shipped";
        return *this;
    }

    Order& deliver() {
        state = "Delivered";
        return *this;
    }

    // Getters for comparison
    int getItemCount() const {
        return itemCount;
    }

    int getQuantity(int index) const {
        if (index >= 0 && index < itemCount) {
            return items[index].quantity;
        }
        return -1;
    }

    string getItemName(int index) const {
        return items[index].name;
    }

    string getNotes() const {
        return notes;
    }

    string getState() const {
        return state;
    }

    // Destructor
    ~Order() {
        delete[] items;
        cout << "Destructor called: Memory released\n";
    }
};

// Class 3: OrderTracker
class OrderTracker {
public:
    static void compare(const Order& snapshot,
                        const Order& original) {
        cout << "\n--- Snapshot Comparison ---\n";

        if (snapshot.getState() != original.getState()) {
            cout << "State changed from "
                 << snapshot.getState() << " to "
                 << original.getState() << endl;
        }

        if (snapshot.getNotes() != original.getNotes()) {
            cout << "Notes changed from "
                 << snapshot.getNotes() << " to "
                 << original.getNotes() << endl;
        }

        for (int i = 0; i < snapshot.getItemCount(); i++) {
            if (snapshot.getQuantity(i) !=
                original.getQuantity(i)) {
                cout << snapshot.getItemName(i)
                     << " quantity changed from "
                     << snapshot.getQuantity(i) << " to "
                     << original.getQuantity(i) << endl;
            }
        }
    }
};

// Main function
int main() {
    cout << "=== ORDER LIFECYCLE TRACKER ===\n\n";

    // Create items
    Item products[] = {
        Item("Laptop", 2),
        Item("Mouse", 3)
    };

    // Create original order
    Order original(2, products, "Order received");

    cout << "\nOriginal Order:\n";
    original.display();

    // Create snapshot
    cout << "\nCreating Snapshot...\n";
    Order snapshot(original);

    // Modify original order
    cout << "\nUpdating Original Order...\n";

    original.updateQuantity(0, 5);
    original.updateNotes("Quantity updated");
    original.pack().ship().deliver();

    cout << "\nUpdated Original Order:\n";
    original.display();

    cout << "\nSaved Snapshot:\n";
    snapshot.display();

    // Compare snapshot and original
    OrderTracker::compare(snapshot, original);

    // Demonstrate deep-copy independence
    cout << "\n--- Deep Copy Demonstration ---\n";

    cout << "Original Laptop quantity: "
         << original.getQuantity(0) << endl;

    cout << "Snapshot Laptop quantity: "
         << snapshot.getQuantity(0) << endl;

    cout << "\n=== PROGRAM ENDED ===\n";

    return 0;
}