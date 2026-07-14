#pragma once
#include <memory>
#include <vector>
#include "Student.h"
#include "FoodItem.h"
using namespace std;

class WaitlistEntry {
private:
    shared_ptr<Student>          student;
    vector<shared_ptr<FoodItem>> items;
    string                       timeSlot;

public:
    WaitlistEntry(shared_ptr<Student> student,
                  vector<shared_ptr<FoodItem>> items,
                  string timeSlot);

    shared_ptr<Student>          getStudent()  { return student; }
    vector<shared_ptr<FoodItem>>& getItems()   { return items; }
    string                       getTimeSlot() { return timeSlot; }
};
