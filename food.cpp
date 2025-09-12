#include <iostream>
#include <string>
using namespace std;

const int MAX_ITEMS = 100;

class FoodItem {
public:
    string name;
    float price;
    string category;
    int quantity;

    void input() {
        cout << "Enter food name: ";
        getline(cin, name);
        cout << "Enter price: ";
        cin >> price;
        cin.ignore();
        cout << "Enter category (veg/non-veg): ";
        getline(cin, category);
        cout << "Enter quantity: ";
        cin >> quantity;
        cin.ignore();
    }

    void display() {
        cout << "Name: " << name << endl;
        cout << "Price: Rs." << price << endl;
        cout << "Category: " << category << endl;
        cout << "Quantity: " << quantity << endl;
    }

    void update() {
        cout << "Updating item - " << name << endl;
        cout << "Enter new price: ";
        cin >> price;
        cin.ignore();
        cout << "Enter new category: ";
        getline(cin, category);
        cout << "Enter new quantity: ";
        cin >> quantity;
        cin.ignore();
        cout << "Item updated successfully!\n";
    }
};

class Inventory {
    FoodItem items[MAX_ITEMS];
    int count;

public:
    Inventory() {
        count = 0;
    }

    void addItem() {
        if (count >= MAX_ITEMS) {
            cout << "Inventory full!\n";
            return;
        }
        items[count].input();
        count++;
        cout << "Item added successfully!\n";
    }

    void displayItems() {
        if (count == 0) {
            cout << "No items to display.\n";
            return;
        }
        for (int i = 0; i < count; ++i) {
            cout << "\nItem " << i + 1 << ":\n";
            items[i].display();
        }
    }

    void deleteItem() {
        string name;
        cout << "Enter name of item to delete: ";
        getline(cin, name);
        for (int i = 0; i < count; ++i) {
            if (items[i].name == name) {
                for (int j = i; j < count - 1; ++j) {
                    items[j] = items[j + 1];
                }
                count--;
                cout << "Item deleted successfully!\n";
                return;
            }
        }
        cout << "Item not found.\n";
    }

    void updateItem() {
        string name;
        cout << "Enter name of item to update: ";
        getline(cin, name);
        for (int i = 0; i < count; ++i) {
            if (items[i].name == name) {
                items[i].update();
                return;
            }
        }
        cout << "Item not found.\n";
    }

    void checkLowStock() {
        cout << "\nItems with low stock (less than 5):\n";
        bool found = false;
        for (int i = 0; i < count; ++i) {
            if (items[i].quantity < 5) {
                items[i].display();
                found = true;
            }
        }
        if (!found) cout << "All items are sufficiently stocked.\n";
    }

    void generateBill() {
        string name;
        int qty;
        float total = 0;
        char more;

        do {
            cout << "Enter item name: ";
            getline(cin, name);
            cout << "Enter quantity: ";
            cin >> qty;
            cin.ignore();
            for (int i = 0; i < count; ++i) {
                if (items[i].name == name && items[i].quantity >= qty) {
                    float price = items[i].price * qty;
                    float discount = (qty >= 5) ? 0.10f * price : 0; // 10% discount on 5 or more
                    total += (price - discount);
                    items[i].quantity -= qty;
                    cout << "Added to bill with Rs." << discount << " discount.\n";
                    break;
                }
            }
            cout << "Add more items? (y/n): ";
            cin >> more;
            cin.ignore();
        } while (more == 'y' || more == 'Y');

        cout << "\nTotal Bill: Rs." << total << endl;
    }
};

int main() {
    Inventory inv;
    int choice;

    while (true) {
        cout << "\n--- Food Management System ---\n";
        cout << "1. Add Food Item\n";
        cout << "2. Display All Items\n";
        cout << "3. Delete Item\n";
        cout << "4. Update Item\n";
        cout << "5. Check Low Stock\n";
        cout << "6. Generate Bill\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: inv.addItem(); break;
            case 2: inv.displayItems(); break;
            case 3: inv.deleteItem(); break;
            case 4: inv.updateItem(); break;
            case 5: inv.checkLowStock(); break;
            case 6: inv.generateBill(); break;
            case 7: cout << "Exiting...\n"; return 0;
            default: cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}