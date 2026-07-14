#include "FileHandler.h"
#include "VegItem.h"
#include "NonVegItem.h"
#include "Beverage.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <map>
using namespace std;

string STUDENTS_FILE = "data/students.txt";
string MENU_FILE     = "data/menu.txt";
string ORDERS_FILE   = "data/orders.txt";
string REPORT_FILE   = "data/report.txt";

vector<string> splitLine(string line, char delim, int maxParts) {
    vector<string> parts;
    istringstream ss(line);
    string token;
    while (getline(ss, token, delim)) {
        parts.push_back(token);
        if (maxParts > 0 && (int)parts.size() == maxParts - 1) {
            string remainder;
            getline(ss, remainder);
            parts.push_back(remainder);
            break;
        }
    }
    return parts;
}

void FileHandler::saveStudents(unordered_map<string, shared_ptr<Student>>& students) {
    ofstream out(STUDENTS_FILE);
    if (!out) { cerr << "[ERR] Cannot open students.txt\n"; return; }

    for (auto it = students.begin(); it != students.end(); it++) {
        shared_ptr<Student> s = it->second;
        if (s)
            out << s->getStudentId()     << ","
                << s->getPassword()      << ","
                << s->getName()          << ","
                << s->getWalletBalance() << "\n";
    }
}

unordered_map<string, shared_ptr<Student>> FileHandler::loadStudents() {
    unordered_map<string, shared_ptr<Student>> map;
    ifstream in(STUDENTS_FILE);
    if (!in) { cout << "[i]   No students file found.\n"; return map; }

    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        vector<string> p = splitLine(line, ',', 4);
        if (p.size() < 4) continue;

        string id      = p[0];
        string pw      = p[1];
        string name    = p[2];
        double balance = stod(p[3]);

        map[id] = make_shared<Student>(id, pw, name, balance);
    }
    return map;
}

void FileHandler::saveMenu(vector<shared_ptr<FoodItem>>& menu) {
    ofstream out(MENU_FILE);
    if (!out) { cerr << "[ERR] Cannot open menu.txt\n"; return; }

    for (int i = 0; i < (int)menu.size(); i++) {
        shared_ptr<FoodItem> item = menu[i];
        if (!item) continue;

        shared_ptr<VegItem>    v  = dynamic_pointer_cast<VegItem>(item);
        shared_ptr<NonVegItem> nv = dynamic_pointer_cast<NonVegItem>(item);
        shared_ptr<Beverage>   b  = dynamic_pointer_cast<Beverage>(item);

        if (v)
            out << "VEG," << v->getName() << "," << v->getBasePrice() << ","
                << (v->isAvailable() ? "true" : "false") << ","
                << (v->isJain() ? "true" : "false") << "\n";
        else if (nv)
            out << "NONVEG," << nv->getName() << "," << nv->getBasePrice() << ","
                << (nv->isAvailable() ? "true" : "false") << ","
                << nv->getMeatType() << "\n";
        else if (b)
            out << "BEVERAGE," << b->getName() << "," << b->getBasePrice() << ","
                << (b->isAvailable() ? "true" : "false") << ","
                << b->getTemperature() << "\n";
    }
}

vector<shared_ptr<FoodItem>> FileHandler::loadMenu() {
    vector<shared_ptr<FoodItem>> menu;
    ifstream in(MENU_FILE);
    if (!in) { cout << "[i]   No menu file found.\n"; return menu; }

    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        vector<string> p = splitLine(line, ',', 5);
        if (p.size() < 5) continue;

        string type      = p[0];
        string name      = p[1];
        double price     = stod(p[2]);
        bool   available = (p[3] == "true");
        string extra     = p[4];

        shared_ptr<FoodItem> item;
        if      (type == "VEG")      item = make_shared<VegItem>(name, price, extra == "true");
        else if (type == "NONVEG")   item = make_shared<NonVegItem>(name, price, extra);
        else if (type == "BEVERAGE") item = make_shared<Beverage>(name, price, extra);

        if (item) {
            item->setAvailable(available);
            menu.push_back(item);
        }
    }
    return menu;
}

void FileHandler::saveOrders(vector<shared_ptr<Order>>& orders) {
    ofstream out(ORDERS_FILE);
    if (!out) { cerr << "[ERR] Cannot open orders.txt\n"; return; }

    for (int i = 0; i < (int)orders.size(); i++) {
        shared_ptr<Order> order = orders[i];
        if (!order) continue;

        out << order->getOrderId()                   << ","
            << order->getStudentId()                 << ","
            << order->getTotalAmount()               << ","
            << statusToStr(order->getOrderStatus())  << ","
            << order->getToken().getTokenNumber()    << ","
            << (order->getToken().isUsed() ? "true" : "false") << ","
            << order->getToken().getTimeSlot()       << "\n";

        map<string, int> countMap;
        vector<shared_ptr<FoodItem>>& items = order->getItemList();
        for (int j = 0; j < (int)items.size(); j++)
            if (items[j]) countMap[items[j]->getName()]++;

        string itemsStr = "";
        for (auto it = countMap.begin(); it != countMap.end(); it++)
            itemsStr += it->first + ":" + to_string(it->second) + "|";
        if (!itemsStr.empty()) itemsStr.pop_back();

        out << itemsStr << "\n---\n";
    }
}

vector<shared_ptr<Order>> FileHandler::loadOrders(vector<shared_ptr<FoodItem>>& menu) {
    vector<shared_ptr<Order>> orders;
    ifstream in(ORDERS_FILE);
    if (!in) { cout << "[i]   No orders file found.\n"; return orders; }

    int maxOrderId  = 0;
    int maxTokenNum = 0;
    string line;

    while (getline(in, line)) {
        if (line.empty() || line == "---") continue;

        vector<string> p = splitLine(line, ',', 7);
        if (p.size() < 7) continue;

        int         savedOrderId  = stoi(p[0]);
        string      studentId     = p[1];
        double      total         = stod(p[2]);
        OrderStatus status        = strToStatus(p[3]);
        int         savedTokenNum = stoi(p[4]);
        bool        tokenUsed     = (p[5] == "true");
        string      timeSlot      = p[6];

        string itemLine;
        getline(in, itemLine);

        vector<shared_ptr<FoodItem>> itemList;
        if (!itemLine.empty()) {
            istringstream ss(itemLine);
            string entry;
            while (getline(ss, entry, '|')) {
                if (entry.empty()) continue;
                size_t colon = entry.rfind(':');
                string itemName = (colon != string::npos) ? entry.substr(0, colon) : entry;
                int qty = 1;
                if (colon != string::npos) {
                    try { qty = stoi(entry.substr(colon + 1)); } catch (...) {}
                }
                for (int i = 0; i < (int)menu.size(); i++) {
                    if (menu[i] && menu[i]->getName() == itemName) {
                        for (int q = 0; q < qty; q++) itemList.push_back(menu[i]);
                        break;
                    }
                }
            }
        }

        Token token(timeSlot);
        token.setTokenNumber(savedTokenNum);
        if (tokenUsed) token.markUsed();

        shared_ptr<Order> order = make_shared<Order>(studentId, itemList, token);
        order->setOrderId(savedOrderId);
        order->setTotalAmount(total);
        order->setOrderStatus(status);
        orders.push_back(order);

        if (savedOrderId  > maxOrderId)  maxOrderId  = savedOrderId;
        if (savedTokenNum > maxTokenNum) maxTokenNum = savedTokenNum;

        getline(in, line);
    }

    Order::setOrderCounter(maxOrderId  + 1);
    Token::setTokenCounter(maxTokenNum + 1);
    return orders;
}

void FileHandler::saveReport(string content) {
    ofstream out(REPORT_FILE);
    if (!out) { cerr << "[ERR] Cannot open report.txt\n"; return; }
    out << "====== DAILY REPORT ======\n" << content << "\n";
}
