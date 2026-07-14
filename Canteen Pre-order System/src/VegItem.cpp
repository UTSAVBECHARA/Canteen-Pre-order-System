#include "VegItem.h"
using namespace std;

VegItem::VegItem(string name, double price, bool isJain)
    : FoodItem(name, price, FoodCategory::VEG) {
    this->jain = isJain;
}

string VegItem::toString() {
    return FoodItem::toString() + " | Jain: " + (jain ? "Yes" : "No");
}
