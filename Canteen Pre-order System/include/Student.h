#pragma once
#include <string>
#include <vector>
#include "Exceptions.h"
using namespace std;

class Student {
private:
    string      studentId;
    string      password;
    string      name;
    double      walletBalance;
    vector<int> orderHistory;

public:
    Student(string id, string pw, string name, double balance);

    string getStudentId()     { return studentId; }
    string getPassword()      { return password; }
    string getName()          { return name; }
    double getWalletBalance() { return walletBalance; }

    void setPassword(string pw) { password = pw; }
    void setName(string n)      { name = n; }

    void addBalance(double amount);
    void deductBalance(double amount);

    vector<int>& getOrderHistory() { return orderHistory; }
    void addOrderToHistory(int orderId);

    string toString();
};
