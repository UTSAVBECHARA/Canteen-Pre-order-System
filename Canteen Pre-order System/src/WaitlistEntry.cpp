#include "WaitlistEntry.h"
using namespace std;

WaitlistEntry::WaitlistEntry(shared_ptr<Student> student,
                             vector<shared_ptr<FoodItem>> items,
                             string timeSlot) {
    this->student = student;
    this->items = items;
    this->timeSlot = timeSlot;
}
