#pragma once
#include "FoodItem.h"
using namespace std;

class Beverage : public FoodItem {
private:
    string temperature;

public:
    Beverage(string name, double price, string temp);

    double getPrice()               { return basePrice - (basePrice * 0.05); }
    int    getPrepTime()            { return (temperature == "hot") ? 3 : 2; }
    string getTemperature()         { return temperature; }
    void   setTemperature(string t) { temperature = t; }

    string toString();
};
