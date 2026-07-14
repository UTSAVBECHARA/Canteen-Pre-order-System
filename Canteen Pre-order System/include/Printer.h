#pragma once
#include <iostream>
#include <string>
using namespace std;

namespace Printer {
    void printLine();
    void success(string msg);
    void error(string msg);
    void info(string msg);
    void warning(string msg);
}
