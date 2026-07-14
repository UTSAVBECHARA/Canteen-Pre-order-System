#pragma once
#include <string>
using namespace std;

class Token {
private:
    static int counter;
    int    tokenNumber;
    string timeSlot;
    bool   used;

public:
    Token(string timeSlot);

    int    getTokenNumber() { return tokenNumber; }
    string getTimeSlot()    { return timeSlot; }
    bool   isUsed()         { return used; }

    void setTokenNumber(int n)           { tokenNumber = n; }
    void markUsed()                      { used = true; }
    static void setTokenCounter(int val) { counter = val; }

    string toString();
};
