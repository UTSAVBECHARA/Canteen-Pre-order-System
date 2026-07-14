#include "NonVegItem.h"
using namespace std;

NonVegItem::NonVegItem(string name, double price, string meatType)
    : FoodItem(name, price, FoodCategory::NON_VEG) {
    this->meatType = meatType;
}

string NonVegItem::toString() {
    return FoodItem::toString() + " | Meat: " + meatType;
}
