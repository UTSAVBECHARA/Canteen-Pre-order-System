#pragma once
#include "FoodItem.h"
using namespace std;

class NonVegItem : public FoodItem {
private:
    string meatType;

public:
    NonVegItem(string name, double price, string meatType);

    double getPrice()            { return basePrice; }
    int    getPrepTime()         { return 15; }
    string getMeatType()         { return meatType; }
    void   setMeatType(string m) { meatType = m; }

    string toString();
};
