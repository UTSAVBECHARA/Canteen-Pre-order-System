#pragma once
#include <string>
using namespace std;

enum class FoodCategory { VEG, NON_VEG, BEVERAGE };

enum class OrderStatus { PENDING, PREPARING, READY, DELIVERED, CANCELLED };

inline string statusToStr(OrderStatus s) {
    if (s == OrderStatus::PENDING)   return "PENDING";
    if (s == OrderStatus::PREPARING) return "PREPARING";
    if (s == OrderStatus::READY)     return "READY";
    if (s == OrderStatus::DELIVERED) return "DELIVERED";
    return "CANCELLED";
}

inline OrderStatus strToStatus(string s) {
    if (s == "PREPARING") return OrderStatus::PREPARING;
    if (s == "READY")     return OrderStatus::READY;
    if (s == "DELIVERED") return OrderStatus::DELIVERED;
    if (s == "CANCELLED") return OrderStatus::CANCELLED;
    return OrderStatus::PENDING;
}

inline string categoryToStr(FoodCategory c) {
    if (c == FoodCategory::VEG)     return "VEG";
    if (c == FoodCategory::NON_VEG) return "NON_VEG";
    return "BEVERAGE";
}
