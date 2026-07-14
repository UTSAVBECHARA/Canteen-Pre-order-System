#pragma once
#include <vector>
#include <unordered_map>
#include <memory>
#include <string>
#include "Student.h"
#include "FoodItem.h"
#include "Order.h"
using namespace std;

class FileHandler {
public:
    static void saveStudents(unordered_map<string, shared_ptr<Student>>& students);
    static unordered_map<string, shared_ptr<Student>> loadStudents();

    static void saveMenu(vector<shared_ptr<FoodItem>>& menu);
    static vector<shared_ptr<FoodItem>> loadMenu();

    static void saveOrders(vector<shared_ptr<Order>>& orders);
    static vector<shared_ptr<Order>> loadOrders(vector<shared_ptr<FoodItem>>& menu);

    static void saveReport(string content);
};
