#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <memory>
#include "CanteenManager.h"
#include "Printer.h"
#include "Exceptions.h"
#include "VegItem.h"
#include "NonVegItem.h"
#include "Beverage.h"
using namespace std;

CanteenManager manager;

int getIntInput() {
    int v;
    while (!(cin >> v)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Invalid! Enter a number: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return v;
}

double getDoubleInput() {
    double v;
    while (!(cin >> v)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Invalid amount! Try again: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return v;
}

string getLine() {
    string s;
    getline(cin, s);
    return s;
}

void handlePlaceOrder(string studentId) {
    try {
        manager.displayMenu();
        manager.displaySlots();

        vector<shared_ptr<FoodItem>> selected;
        Printer::info("Type item name, press Enter. Type 'done' when finished.");
        cout << "\n";

        while (true) {
            cout << "  Item name: ";
            string itemName = getLine();
            if (itemName == "done") break;

            try {
                shared_ptr<FoodItem> item = manager.findItem(itemName);
                cout << "  Quantity for " << item->getName() << ": ";
                int qty = getIntInput();
                if (qty <= 0) { Printer::warning("Quantity must be at least 1."); continue; }
                for (int i = 0; i < qty; i++) selected.push_back(item);
                Printer::success("Added: " + to_string(qty) + " x " + item->getName());
            } catch (ItemNotFoundException& e) {
                Printer::error(string(e.what()) + " — try again.");
            }
        }

        if (selected.empty()) { Printer::warning("No items selected. Order cancelled."); return; }

        string slot = "";
        while (slot.empty()) {
            cout << "  Select slot number: ";
            int n = getIntInput();
            slot = manager.getSlotByNumber(n);
            if (slot.empty())                          Printer::error("Invalid slot number.");
            else if (manager.getSlotSeats(slot) <= 0) { Printer::warning("Slot is FULL!"); slot = ""; }
        }

        double total = 0;
        for (int i = 0; i < (int)selected.size(); i++) total += selected[i]->getPrice();
        if (total > 100) total -= total * 0.05;

        shared_ptr<Student> student = manager.getStudent(studentId);
        cout << "\n";
        Printer::printLine();
        cout << "  Order Summary:\n";
        cout << "  Total Amount : Rs." << fixed << setprecision(2) << total << "\n";
        cout << "  Current Bal  : Rs." << fixed << setprecision(2) << student->getWalletBalance() << "\n";
        cout << "  After Order  : Rs." << fixed << setprecision(2) << (student->getWalletBalance() - total) << "\n";
        Printer::printLine();
        cout << "  Confirm? (yes/no): ";
        string confirm = getLine();
        if (confirm != "yes") { Printer::warning("Order cancelled."); return; }

        manager.placeOrder(studentId, selected, slot);

    } catch (exception& e) {
        Printer::error(e.what());
    }
}

void handleTrackOrder() {
    try {
        cout << "  Enter Token Number: ";
        manager.trackOrder(getIntInput());
    } catch (OrderNotFoundException& e) { Printer::error(e.what()); }
}

void handleCancelOrder(string studentId) {
    try {
        cout << "  Enter Order ID to cancel: ";
        manager.cancelOrder(getIntInput(), studentId);
    } catch (OrderNotFoundException& e) { Printer::error(e.what()); }
}

void handleAddBalance(string studentId) {
    shared_ptr<Student> student = manager.getStudent(studentId);
    if (!student) return;
    cout << "  Enter amount to add: Rs.";
    double amt = getDoubleInput();
    if (amt <= 0) { Printer::error("Amount must be greater than 0."); return; }
    student->addBalance(amt);
}

void handleResetPassword(shared_ptr<Student> student) {
    cout << "  Current password: ";
    string cur = getLine();
    if (cur != student->getPassword()) { Printer::error("Wrong password!"); return; }

    cout << "  New password: ";     string p1 = getLine();
    cout << "  Confirm password: "; string p2 = getLine();

    if (p1.empty())                   { Printer::error("Password cannot be empty."); return; }
    if (p1 == student->getPassword()) { Printer::error("New password same as old."); return; }
    if (p1 != p2)                     { Printer::error("Passwords do not match!"); return; }

    student->setPassword(p1);
    Printer::success("Password updated!");
}

void studentMenu() {
    cout << "\n  Enter your Student ID: ";
    string studentId = getLine();

    shared_ptr<Student> student = manager.getStudent(studentId);

    if (!student) {
        Printer::warning("Student ID not found!");
        cout << "  Register now? (yes/no): ";
        if (getLine() == "yes") {
            cout << "  Name: ";     string name = getLine();
            cout << "  Password: "; string pw   = getLine();
            cout << "  Starting wallet balance: Rs.";
            double bal = getDoubleInput();
            manager.registerStudent(studentId, pw, name, bal);
            Printer::success("Registered! Please log in.");
        }
        return;
    }

    cout << "  Password: ";
    if (getLine() != student->getPassword()) { Printer::error("Wrong password!"); return; }

    cout << "\n"; Printer::printLine();
    cout << "  Welcome, " << student->getName()
         << "!   Wallet: Rs." << fixed << setprecision(2) << student->getWalletBalance() << "\n";
    Printer::printLine();

    bool back = false;
    while (!back) {
        cout << "\n"; Printer::printLine();
        cout << "              STUDENT PANEL              \n";
        Printer::printLine();
        cout << "  1. View Menu\n"
             << "  2. Place Order\n"
             << "  3. Track Order by Token\n"
             << "  4. Cancel Order\n"
             << "  5. View Order History\n"
             << "  6. Add Wallet Balance\n"
             << "  7. Reset Password\n"
             << "  8. Back to Main Menu\n";
        Printer::printLine();
        cout << "  Choice: ";

        int ch = getIntInput();
        if      (ch == 1) manager.displayMenu();
        else if (ch == 2) handlePlaceOrder(studentId);
        else if (ch == 3) handleTrackOrder();
        else if (ch == 4) handleCancelOrder(studentId);
        else if (ch == 5) manager.viewOrderHistory(studentId);
        else if (ch == 6) handleAddBalance(studentId);
        else if (ch == 7) handleResetPassword(student);
        else if (ch == 8) back = true;
        else Printer::error("Invalid choice.");
    }
}

void handleUpdateStatus() {
    try {
        cout << "  Order ID: ";
        int orderId = getIntInput();
        cout << "  1. PREPARING  2. READY  3. DELIVERED\n  Choice: ";
        int ch = getIntInput();
        OrderStatus status = OrderStatus::PREPARING;
        if      (ch == 1) status = OrderStatus::PREPARING;
        else if (ch == 2) status = OrderStatus::READY;
        else if (ch == 3) status = OrderStatus::DELIVERED;
        else { Printer::error("Invalid choice."); return; }
        manager.updateOrderStatus(orderId, status);
    } catch (OrderNotFoundException& e) { Printer::error(e.what()); }
}

void handleAddMenuItem() {
    cout << "  1. Veg   2. Non-Veg   3. Beverage\n  Category: ";
    int cat = getIntInput();
    cout << "  Item name: ";  string name  = getLine();
    cout << "  Price: Rs.";   double price = getDoubleInput();

    if (cat == 1) {
        cout << "  Jain item? (yes/no): ";
        bool jain = (getLine() == "yes");
        manager.addMenuItem(make_shared<VegItem>(name, price, jain));
    } else if (cat == 2) {
        cout << "  Meat type (Chicken/Egg/Mutton): ";
        string meat = getLine();
        manager.addMenuItem(make_shared<NonVegItem>(name, price, meat));
    } else if (cat == 3) {
        cout << "  Temperature (hot/cold): ";
        string temp = getLine();
        manager.addMenuItem(make_shared<Beverage>(name, price, temp));
    } else {
        Printer::error("Invalid category.");
    }
}

void handleRemoveMenuItem() {
    cout << "  Item name to remove: ";
    string name = getLine();
    try { manager.removeMenuItem(name); }
    catch (ItemNotFoundException& e) { Printer::error(e.what()); }
}

void adminMenu() {
    cout << "\n  Admin Password: ";
    if (getLine() != "admin123") { Printer::error("Wrong password!"); return; }
    Printer::success("Admin access granted!");

    bool back = false;
    while (!back) {
        cout << "\n"; Printer::printLine();
        cout << "               ADMIN PANEL               \n";
        Printer::printLine();
        cout << "  1. View All Orders\n"
             << "  2. Update Order Status\n"
             << "  3. Add Menu Item\n"
             << "  4. Remove Menu Item\n"
             << "  5. View Waitlist\n"
             << "  6. Generate Daily Report\n"
             << "  7. Back to Main Menu\n";
        Printer::printLine();
        cout << "  Choice: ";

        int ch = getIntInput();
        if      (ch == 1) manager.viewAllOrders();
        else if (ch == 2) handleUpdateStatus();
        else if (ch == 3) handleAddMenuItem();
        else if (ch == 4) handleRemoveMenuItem();
        else if (ch == 5) manager.viewWaitlist();
        else if (ch == 6) manager.generateReport();
        else if (ch == 7) back = true;
        else Printer::error("Invalid choice.");
    }
}

int main() {
    cout << "\n";
    Printer::printLine();
    cout << "      COLLEGE CANTEEN PRE-ORDER SYSTEM       \n";
    cout << "        Fast Food. No Queue. Just Order.      \n";
    Printer::printLine();

    bool running = true;
    while (running) {
        cout << "\n"; Printer::printLine();
        cout << "                MAIN MENU                \n";
        Printer::printLine();
        cout << "  1. Student Panel\n"
             << "  2. Admin Panel\n"
             << "  3. Exit\n";
        Printer::printLine();
        cout << "  Choice: ";

        int ch = getIntInput();
        if      (ch == 1) studentMenu();
        else if (ch == 2) adminMenu();
        else if (ch == 3) {
            running = false;
            cout << "\n"; Printer::printLine();
            manager.saveAll();
            Printer::success("All data saved!");
            cout << "  Thank you for using Canteen System!\n";
            Printer::printLine();
        }
        else Printer::error("Invalid choice.");
    }

    return 0;
}
