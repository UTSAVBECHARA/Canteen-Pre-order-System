#pragma once
#include <vector>
#include <list>
#include <unordered_map>
#include <memory>
#include <string>
#include "FoodItem.h"
#include "Student.h"
#include "Order.h"
#include "WaitlistEntry.h"
#include "Enums.h"
#include "Exceptions.h"
using namespace std;

class CanteenManager {
private:
    vector<shared_ptr<FoodItem>>               menu;
    vector<shared_ptr<Order>>                  allOrders;
    unordered_map<string, shared_ptr<Student>> students;
    unordered_map<int,    shared_ptr<Order>>   tokenOrderMap;
    list<WaitlistEntry>                        waitlist;
    unordered_map<string, int>                 slotCapacity;

    void loadSampleMenu();
    void setupSlots();
    void rebuildTokenOrderMap();
    void processWaitlist(string slot);

public:
    CanteenManager();

    void registerStudent(string id, string pw, string name, double balance);
    shared_ptr<Student> getStudent(string id);

    void displayMenu();
    shared_ptr<FoodItem> findItem(string name);
    void addMenuItem(shared_ptr<FoodItem> item);
    void removeMenuItem(string name);

    vector<string> getSortedSlots();
    string getSlotByNumber(int n);
    int    getSlotSeats(string slot);
    void   displaySlots();

    shared_ptr<Order> placeOrder(string studentId,
                                  vector<shared_ptr<FoodItem>> items,
                                  string slot);
    void updateOrderStatus(int orderId, OrderStatus status);
    void cancelOrder(int orderId, string studentId);
    void trackOrder(int tokenNumber);
    void viewOrderHistory(string studentId);
    void viewAllOrders();
    void viewWaitlist();

    void generateReport();
    void saveAll();
};
