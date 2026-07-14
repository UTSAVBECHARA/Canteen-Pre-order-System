#include "CanteenManager.h"
#include "FileHandler.h"
#include "VegItem.h"
#include "NonVegItem.h"
#include "Beverage.h"
#include "Printer.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <sstream>
#include <map>
using namespace std;

int timeToMinutes(string t) {
    int h = 0, m = 0;
    char ampm[3] = {};
    sscanf(t.c_str(), "%d:%d %2s", &h, &m, ampm);
    string ap(ampm);
    if (ap == "PM" && h != 12) h += 12;
    if (ap == "AM" && h == 12) h = 0;
    return h * 60 + m;
}

CanteenManager::CanteenManager() {
    students  = FileHandler::loadStudents();
    menu      = FileHandler::loadMenu();
    allOrders = FileHandler::loadOrders(menu);

    if (menu.empty()) loadSampleMenu();

    rebuildTokenOrderMap();
    setupSlots();
}

void CanteenManager::loadSampleMenu() {
    menu.push_back(make_shared<VegItem>("Dal Chawal",        50,  false));
    menu.push_back(make_shared<VegItem>("Paneer Sabji Roti", 70,  false));
    menu.push_back(make_shared<VegItem>("Jain Thali",        65,  true));
    menu.push_back(make_shared<VegItem>("Aloo Paratha",      45,  false));
    menu.push_back(make_shared<VegItem>("Chole Rice",        55,  false));
    menu.push_back(make_shared<NonVegItem>("Chicken Curry Rice", 100, "Chicken"));
    menu.push_back(make_shared<NonVegItem>("Egg Bhurji Roti",    60,  "Egg"));
    menu.push_back(make_shared<NonVegItem>("Mutton Curry Rice",  120, "Mutton"));
    menu.push_back(make_shared<Beverage>("Chai",            15, "hot"));
    menu.push_back(make_shared<Beverage>("Cold Coffee",     40, "cold"));
    menu.push_back(make_shared<Beverage>("Lassi",           30, "cold"));
    menu.push_back(make_shared<Beverage>("Fresh Lime Soda", 25, "cold"));
}

void CanteenManager::setupSlots() {
    slotCapacity["11:00 AM"] = 20;
    slotCapacity["11:30 AM"] = 20;
    slotCapacity["12:00 PM"] = 20;
    slotCapacity["12:30 PM"] = 20;
    slotCapacity["01:00 PM"] = 20;
    slotCapacity["01:30 PM"] = 20;
    slotCapacity["07:00 PM"] = 15;
    slotCapacity["07:30 PM"] = 15;
    slotCapacity["08:00 PM"] = 20;
}

void CanteenManager::rebuildTokenOrderMap() {
    for (int i = 0; i < (int)allOrders.size(); i++) {
        if (!allOrders[i]) continue;
        tokenOrderMap[allOrders[i]->getToken().getTokenNumber()] = allOrders[i];
        auto it = students.find(allOrders[i]->getStudentId());
        if (it != students.end() && it->second)
            it->second->addOrderToHistory(allOrders[i]->getOrderId());
    }
}

void CanteenManager::registerStudent(string id, string pw, string name, double balance) {
    if (students.count(id)) return;
    students[id] = make_shared<Student>(id, pw, name, balance);
}

shared_ptr<Student> CanteenManager::getStudent(string id) {
    auto it = students.find(id);
    if (it != students.end()) return it->second;
    return nullptr;
}

void CanteenManager::displayMenu() {
    cout << "\n";
    Printer::printLine();
    cout << "               CANTEEN MENU                     \n";
    Printer::printLine();

    cout << "\n  VEG ITEMS\n";
    cout << "  -----------------------------------------------\n";
    for (int i = 0; i < (int)menu.size(); i++) {
        if (!menu[i] || menu[i]->getCategory() != FoodCategory::VEG || !menu[i]->isAvailable()) continue;
        cout << "  " << left << setw(24) << menu[i]->getName()
             << "Rs." << fixed << setprecision(2) << setw(9) << menu[i]->getPrice()
             << "| Prep: " << menu[i]->getPrepTime() << " mins\n";
    }

    cout << "\n  NON-VEG ITEMS\n";
    cout << "  -----------------------------------------------\n";
    for (int i = 0; i < (int)menu.size(); i++) {
        if (!menu[i] || menu[i]->getCategory() != FoodCategory::NON_VEG || !menu[i]->isAvailable()) continue;
        cout << "  " << left << setw(24) << menu[i]->getName()
             << "Rs." << fixed << setprecision(2) << setw(9) << menu[i]->getPrice()
             << "| Prep: " << menu[i]->getPrepTime() << " mins\n";
    }

    cout << "\n  BEVERAGES\n";
    cout << "  -----------------------------------------------\n";
    for (int i = 0; i < (int)menu.size(); i++) {
        if (!menu[i] || menu[i]->getCategory() != FoodCategory::BEVERAGE || !menu[i]->isAvailable()) continue;
        cout << "  " << left << setw(24) << menu[i]->getName()
             << "Rs." << fixed << setprecision(2) << setw(9) << menu[i]->getPrice()
             << "| Prep: " << menu[i]->getPrepTime() << " mins\n";
    }

    cout << "\n";
    Printer::printLine();
}

vector<string> CanteenManager::getSortedSlots() {
    vector<string> v;
    for (auto it = slotCapacity.begin(); it != slotCapacity.end(); it++)
        v.push_back(it->first);
    sort(v.begin(), v.end(), [](string a, string b) {
        return timeToMinutes(a) < timeToMinutes(b);
    });
    return v;
}

string CanteenManager::getSlotByNumber(int n) {
    vector<string> sorted = getSortedSlots();
    if (n < 1 || n > (int)sorted.size()) return "";
    return sorted[n - 1];
}

int CanteenManager::getSlotSeats(string slot) {
    auto it = slotCapacity.find(slot);
    if (it != slotCapacity.end()) return it->second;
    return 0;
}

void CanteenManager::displaySlots() {
    cout << "\n";
    Printer::printLine();
    cout << "            AVAILABLE TIME SLOTS                \n";
    Printer::printLine();
    vector<string> sorted = getSortedSlots();
    for (int i = 0; i < (int)sorted.size(); i++) {
        string slot  = sorted[i];
        int    seats = slotCapacity[slot];
        string label = (seats > 0) ? to_string(seats) + " seats left" : "FULL";
        cout << "  " << right << setw(2) << (i+1) << ".  "
             << left  << setw(12) << slot << "  " << label << "\n";
    }
    Printer::printLine();
}

shared_ptr<FoodItem> CanteenManager::findItem(string name) {
    for (int i = 0; i < (int)menu.size(); i++) {
        if (menu[i] && menu[i]->isAvailable() && menu[i]->getName() == name)
            return menu[i];
    }
    throw ItemNotFoundException("Item not found: " + name);
}

void CanteenManager::addMenuItem(shared_ptr<FoodItem> item) {
    if (item) {
        menu.push_back(item);
        Printer::success("Added to menu: " + item->getName());
    }
}

void CanteenManager::removeMenuItem(string name) {
    shared_ptr<FoodItem> item = findItem(name);
    item->setAvailable(false);
    Printer::success("Removed from menu: " + name);
}

shared_ptr<Order> CanteenManager::placeOrder(string studentId,
                                              vector<shared_ptr<FoodItem>> items,
                                              string slot) {
    if (items.empty())
        throw InvalidInputException("No items selected!");

    shared_ptr<Student> student = getStudent(studentId);
    if (!student) {
        cout << "  Student not found!\n";
        return nullptr;
    }

    if (!slotCapacity.count(slot))
        throw InvalidInputException("Invalid time slot!");

    if (slotCapacity[slot] <= 0) {
        waitlist.push_back(WaitlistEntry(student, items, slot));
        throw SlotFullException("Slot " + slot + " is full! " + student->getName() + " added to waitlist.");
    }

    Token token(slot);
    shared_ptr<Order> order = make_shared<Order>(studentId, items, token);

    double discounted = order->applyDiscount(order->getTotalAmount());
    order->setTotalAmount(discounted);

    student->deductBalance(discounted);
    student->addOrderToHistory(order->getOrderId());

    allOrders.push_back(order);
    tokenOrderMap[order->getToken().getTokenNumber()] = order;
    slotCapacity[slot]--;

    cout << "\n  Order placed successfully!\n";
    order->printOrderDetails();
    return order;
}

void CanteenManager::updateOrderStatus(int orderId, OrderStatus status) {
    for (int i = 0; i < (int)allOrders.size(); i++) {
        if (allOrders[i] && allOrders[i]->getOrderId() == orderId) {
            allOrders[i]->setOrderStatus(status);
            cout << "  Order #" << orderId << " → " << statusToStr(status) << "\n";
            return;
        }
    }
    throw OrderNotFoundException("Order #" + to_string(orderId) + " not found!");
}

void CanteenManager::cancelOrder(int orderId, string studentId) {
    for (int i = 0; i < (int)allOrders.size(); i++) {
        shared_ptr<Order> order = allOrders[i];
        if (!order || order->getOrderId() != orderId || order->getStudentId() != studentId)
            continue;

        if (order->getOrderStatus() != OrderStatus::PENDING) {
            cout << "  Cannot cancel — status is: " << statusToStr(order->getOrderStatus()) << "\n";
            return;
        }

        order->setOrderStatus(OrderStatus::CANCELLED);
        double fee    = order->getTotalAmount() * 0.05;
        double refund = order->getTotalAmount() - fee;

        students[studentId]->addBalance(refund);
        string slot = order->getToken().getTimeSlot();
        slotCapacity[slot]++;

        cout << "  Order #" << orderId << " cancelled.\n";
        cout << "  5% fee: Rs." << fixed << setprecision(2) << fee << "\n";
        cout << "  Refund: Rs." << fixed << setprecision(2) << refund << " added to wallet.\n";

        processWaitlist(slot);
        return;
    }
    throw OrderNotFoundException("Order not found for cancellation!");
}

void CanteenManager::processWaitlist(string slot) {
    for (auto it = waitlist.begin(); it != waitlist.end(); ) {
        if (it->getTimeSlot() != slot) { it++; continue; }
        WaitlistEntry entry = *it;
        it = waitlist.erase(it);
        try {
            placeOrder(entry.getStudent()->getStudentId(), entry.getItems(), slot);
            cout << "  Waitlist order placed for " << entry.getStudent()->getName() << "!\n";
            return;
        } catch (exception& e) {
            cout << "  Waitlist skip: " << e.what() << "\n";
        }
    }
}

void CanteenManager::trackOrder(int tokenNumber) {
    auto it = tokenOrderMap.find(tokenNumber);
    if (it == tokenOrderMap.end() || !it->second)
        throw OrderNotFoundException("No order for Token #" + to_string(tokenNumber));
    cout << "\n  --- Tracking Order ---\n";
    it->second->printOrderDetails();
}

void CanteenManager::viewOrderHistory(string studentId) {
    shared_ptr<Student> student = getStudent(studentId);
    if (!student) { cout << "  Student not found!\n"; return; }

    cout << "\n  === Order History: " << student->getName() << " ===\n";
    vector<int>& history = student->getOrderHistory();
    if (history.empty()) { cout << "  No orders yet.\n"; return; }

    for (int i = 0; i < (int)history.size(); i++) {
        for (int j = 0; j < (int)allOrders.size(); j++) {
            if (allOrders[j] && allOrders[j]->getOrderId() == history[i])
                allOrders[j]->printOrderDetails();
        }
    }
}

void CanteenManager::viewAllOrders() {
    cout << "\n  ===== ALL ORDERS =====\n";
    if (allOrders.empty()) { cout << "  No orders yet.\n"; return; }
    for (int i = 0; i < (int)allOrders.size(); i++)
        if (allOrders[i]) cout << "  " << allOrders[i]->toString() << "\n";
}

void CanteenManager::viewWaitlist() {
    cout << "\n  ===== WAITLIST =====\n";
    if (waitlist.empty()) { cout << "  Waitlist is empty.\n"; return; }
    for (auto it = waitlist.begin(); it != waitlist.end(); it++)
        cout << "  " << it->getStudent()->getName()
             << "  →  Slot: " << it->getTimeSlot() << "\n";
}

void CanteenManager::generateReport() {
    cout << "\n";
    Printer::printLine();
    cout << "            DAILY SALES REPORT                  \n";
    Printer::printLine();

    double totalRevenue = 0;
    int    totalOrders  = 0;
    int    cancelled    = 0;
    map<string, int> itemCount;

    for (int i = 0; i < (int)allOrders.size(); i++) {
        if (!allOrders[i]) continue;
        if (allOrders[i]->getOrderStatus() == OrderStatus::CANCELLED) { cancelled++; continue; }
        totalRevenue += allOrders[i]->getTotalAmount();
        totalOrders++;
        vector<shared_ptr<FoodItem>>& items = allOrders[i]->getItemList();
        for (int j = 0; j < (int)items.size(); j++)
            if (items[j]) itemCount[items[j]->getName()]++;
    }

    cout << "  Total Orders  : " << totalOrders  << "\n";
    cout << "  Cancelled     : " << cancelled     << "\n";
    cout << "  Total Revenue : Rs." << fixed << setprecision(2) << totalRevenue << "\n";

    cout << "\n  Item-wise Sales:\n";
    if (itemCount.empty()) { Printer::warning("No items sold yet."); }
    else {
        for (auto it = itemCount.begin(); it != itemCount.end(); it++)
            cout << "     " << left << setw(24) << it->first
                 << it->second << " order(s)\n";
    }

    cout << "\n  Slot-wise Remaining Seats:\n";
    vector<string> sorted = getSortedSlots();
    for (int i = 0; i < (int)sorted.size(); i++)
        cout << "     " << left << setw(14) << sorted[i]
             << slotCapacity[sorted[i]] << " seats left\n";

    ostringstream ss;
    ss << "Total Orders: " << totalOrders << "\n"
       << "Cancelled: "    << cancelled    << "\n"
       << "Total Revenue: Rs." << fixed << setprecision(2) << totalRevenue;
    FileHandler::saveReport(ss.str());

    cout << "\n";
    Printer::printLine();
}

void CanteenManager::saveAll() {
    FileHandler::saveStudents(students);
    FileHandler::saveMenu(menu);
    FileHandler::saveOrders(allOrders);
}
