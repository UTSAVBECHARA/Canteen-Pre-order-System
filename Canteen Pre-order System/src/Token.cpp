#include "Token.h"
using namespace std;

int Token::counter = 1;

Token::Token(string timeSlot) {
    this->timeSlot = timeSlot;
    this->tokenNumber = counter++;
    this->used = false;
}

string Token::toString() {
    return "Token #" + to_string(tokenNumber)
         + " | Slot: " + timeSlot
         + " | Used: " + (used ? "Yes" : "No");
}
