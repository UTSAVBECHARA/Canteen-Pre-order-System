#pragma once
#include <stdexcept>
#include <string>
using namespace std;

class InsufficientBalanceException : public runtime_error {
public:
    InsufficientBalanceException(string msg) : runtime_error(msg) {}
};

class ItemNotFoundException : public runtime_error {
public:
    ItemNotFoundException(string msg) : runtime_error(msg) {}
};

class SlotFullException : public runtime_error {
public:
    SlotFullException(string msg) : runtime_error(msg) {}
};

class InvalidInputException : public runtime_error {
public:
    InvalidInputException(string msg) : runtime_error(msg) {}
};

class OrderNotFoundException : public runtime_error {
public:
    OrderNotFoundException(string msg) : runtime_error(msg) {}
};
