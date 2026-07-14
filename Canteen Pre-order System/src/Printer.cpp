#include "Printer.h"
#include <iostream>
using namespace std;

namespace Printer {

void printLine() {
    cout << "=================================================\n";
}

void success(string msg) {
    cout << "  [OK]  " << msg << "\n";
}

void error(string msg) {
    cout << "  [ERR] " << msg << "\n";
}

void info(string msg) {
    cout << "  [i]   " << msg << "\n";
}

void warning(string msg) {
    cout << "  [!]   " << msg << "\n";
}

}
