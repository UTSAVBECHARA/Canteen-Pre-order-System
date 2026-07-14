#include "Beverage.h"
using namespace std;

Beverage::Beverage(string name, double price, string temp)
    : FoodItem(name, price, FoodCategory::BEVERAGE) {
    this->temperature = temp;
}

string Beverage::toString() {
    return FoodItem::toString() + " | Temp: " + temperature;
}
