#include "Order.h"
#include <iostream>
#include <iomanip>
#include <map>
using namespace std;

int Order::orderCounter = 1;

Order::Order(string studentId, vector<shared_ptr<FoodItem>> items, Token token)
    : token(token) {
    this->orderId = orderCounter++;
    this->studentId = studentId;
    this->itemList = items;
    this->orderStatus = OrderStatus::PENDING;
    this->totalAmount = calculateTotal();
}

double Order::calculateTotal() {
    double total = 0;
    for (size_t i = 0; i < itemList.size(); i++) {
        if (itemList[i]) total += itemList[i]->getPrice();
    }
    return total;
}

double Order::applyDiscount(double amount) {
    if (amount > 100.0)
        return amount - (amount * 0.05);
    return amount;
}

void Order::printOrderDetails() {
    cout << "\n  ------ Order Details ------\n";
    cout << "  Order ID  : #" << orderId << "\n";
    cout << "  Student ID: "  << studentId << "\n";
    cout << "  Status    : "  << statusToStr(orderStatus) << "\n";
    cout << "  Token     : Token #" << token.getTokenNumber()
         << "  |  Slot: " << token.getTimeSlot() << "\n";
    cout << "  Items:\n";

    map<string, pair<int, double>> countMap;
    for (size_t i = 0; i < itemList.size(); i++) {
        if (!itemList[i]) continue;
        countMap[itemList[i]->getName()].first++;
        countMap[itemList[i]->getName()].second = itemList[i]->getPrice();
    }

    for (auto it = countMap.begin(); it != countMap.end(); it++) {
        string name = it->first;
        int qty = it->second.first;
        double unitPrice = it->second.second;
        cout << "    " << qty << " x " << name
             << "  @Rs." << fixed << setprecision(2) << unitPrice
             << "  =  Rs." << fixed << setprecision(2) << (unitPrice * qty) << "\n";
    }

    cout << "  --------------------------\n";
    cout << "  Total     : Rs." << fixed << setprecision(2) << totalAmount << "\n";
    cout << "  --------------------------\n";
}

string Order::toString() {
    return "Order #" + to_string(orderId)
         + " | Student: " + studentId
         + " | Total: Rs." + to_string(totalAmount)
         + " | Status: "  + statusToStr(orderStatus)
         + " | Token #"   + to_string(token.getTokenNumber())
         + " | Slot: "    + token.getTimeSlot();
}
