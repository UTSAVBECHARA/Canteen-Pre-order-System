#include "Student.h"
#include "Exceptions.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
using namespace std;

Student::Student(string id, string pw, string name, double balance) {
    this->studentId = id;
    this->password = pw;
    this->name = name;
    this->walletBalance = balance;
}

void Student::addBalance(double amount) {
    walletBalance += amount;
    cout << "  Rs." << fixed << setprecision(2) << amount
         << " added! New balance: Rs." << walletBalance << "\n";
}

void Student::deductBalance(double amount) {
    if (amount > walletBalance) {
        throw InsufficientBalanceException(
            "Insufficient balance! Required: Rs." + to_string(amount)
          + ", Available: Rs." + to_string(walletBalance));
    }
    walletBalance -= amount;
}

void Student::addOrderToHistory(int orderId) {
    if (find(orderHistory.begin(), orderHistory.end(), orderId) == orderHistory.end()) {
        orderHistory.push_back(orderId);
    }
}

string Student::toString() {
    return "Student[" + studentId + "] " + name
         + " | Balance: Rs." + to_string(walletBalance);
}
