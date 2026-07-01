#pragma once
#include <string>
#include <chrono>
using namespace std;
class StackNode {
public:
    string describe;
    chrono::system_clock::time_point ProcedureTime;
    StackNode* next;

    StackNode() : ProcedureTime(chrono::system_clock::now()), next(nullptr) {}
    StackNode(string desc, chrono::system_clock::time_point time) : describe(desc), ProcedureTime(time), next(nullptr) {}
    ~StackNode() {}

    void setDescribe(string d) {
        describe = d;
    }

    void setProcedureTime(chrono::system_clock::time_point time) { ProcedureTime = time; }

    string getDescribe() { return describe; }
    chrono::system_clock::time_point getProcedureTime() { return ProcedureTime; }
    StackNode* getNext() const { return next; }
    void setNext(StackNode* n) { next = n; }
};

