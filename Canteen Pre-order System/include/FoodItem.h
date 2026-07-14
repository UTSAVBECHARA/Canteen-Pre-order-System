#pragma once
#include <string>
#include "Enums.h"
using namespace std;

class FoodItem {
protected:
    string       name;
    double       basePrice;
    bool         available;
    FoodCategory category;

public:
    FoodItem(string name, double price, FoodCategory cat);
    virtual ~FoodItem() {}

    virtual double getPrice()    = 0;
    virtual int    getPrepTime() = 0;

    string       getName()      { return name; }
    double       getBasePrice() { return basePrice; }
    FoodCategory getCategory()  { return category; }
    bool         isAvailable()  { return available; }

    void setName(string n)    { name = n; }
    void setPrice(double p)   { basePrice = p; }
    void setAvailable(bool a) { available = a; }

    virtual string toString();
};
