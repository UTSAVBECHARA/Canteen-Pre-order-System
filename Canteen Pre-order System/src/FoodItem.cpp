#include "FoodItem.h"
#include <iostream>
#include <iomanip>
#include <sstream>
using namespace std;

FoodItem::FoodItem(string name, double price, FoodCategory cat) {
    this->name = name;
    this->basePrice = price;
    this->available = true;
    this->category = cat;
}

string FoodItem::toString() {
    ostringstream ss;
    ss << left << setw(22) << name
       << " | Rs." << fixed << setprecision(2) << getPrice()
       << " | " << categoryToStr(category)
       << " | Prep: " << getPrepTime() << " mins";
    return ss.str();
}
