#pragma once
#include "FoodItem.h"
using namespace std;

class VegItem : public FoodItem {
private:
    bool jain;

public:
    VegItem(string name, double price, bool isJain);

    double getPrice()      { return basePrice - (basePrice * 0.10); }
    int    getPrepTime()   { return 10; }
    bool   isJain()        { return jain; }
    void   setJain(bool j) { jain = j; }

    string toString();
};
