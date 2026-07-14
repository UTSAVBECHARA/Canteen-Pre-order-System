#pragma once
#include <vector>
#include <memory>
#include "FoodItem.h"
#include "Token.h"
#include "Enums.h"
using namespace std;

class Order {
private:
    static int orderCounter;

    int                          orderId;
    string                       studentId;
    vector<shared_ptr<FoodItem>> itemList;
    Token                        token;
    double                       totalAmount;
    OrderStatus                  orderStatus;

public:
    Order(string studentId, vector<shared_ptr<FoodItem>> items, Token token);

    int         getOrderId()     { return orderId; }
    string      getStudentId()   { return studentId; }
    vector<shared_ptr<FoodItem>>& getItemList() { return itemList; }
    Token&      getToken()       { return token; }
    double      getTotalAmount() { return totalAmount; }
    OrderStatus getOrderStatus() { return orderStatus; }

    void setOrderId(int id)            { orderId = id; }
    void setTotalAmount(double a)      { totalAmount = a; }
    void setOrderStatus(OrderStatus s) { orderStatus = s; }

    double calculateTotal();
    double applyDiscount(double amount);
    void   printOrderDetails();

    static void setOrderCounter(int val) { orderCounter = val; }
    static int  getOrderCounter()        { return orderCounter; }

    string toString();
};
