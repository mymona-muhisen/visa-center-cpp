#pragma once
#include "StackNode.h"
#include <chrono>
#include <string>
#include <iostream>
#include <stack>
using namespace std;
class Stack {
    StackNode* top;
public:
    Stack() : top(nullptr) {}
    ~Stack() {
        while (!isEmpty()) {
            pop();
        }
    }

    void pushToStack(string desc, chrono::system_clock::time_point time) {
        StackNode* newnode = new StackNode(desc, time);
        if (isEmpty()) {
            top = newnode;
        }
        else {
            newnode->setNext(top);
            top = newnode;
        }
    }

    void pushToStack(StackNode* newnode) {
        if (isEmpty()) {
            top = newnode;
        }
        else {
            newnode->setNext(top);
            top = newnode;
        }
    }

    void pop() {
        if (isEmpty()) {
            cout << "There are no procedures to delete.\n";
            return;
        }
        StackNode* tmp = top;
        top = top->getNext();
        delete tmp;
    }

    bool isEmpty() {
        return top == nullptr;
    }

    void print() {
        if (isEmpty()) {
            cout << "There are no procedures to display.\n";
            return;
        }
        stack<StackNode*> tempStack;

        while (!isEmpty()) {
            tempStack.push(top);
            cout << tempStack.top()->getDescribe() << endl;

            auto time = chrono::system_clock::to_time_t(tempStack.top()->getProcedureTime());
            char buffer[26];
            ctime_s(buffer, sizeof(buffer), &time);
            cout << buffer << endl;
            pop();
        }

        while (!tempStack.empty()) {
            pushToStack(tempStack.top());
            tempStack.pop();
        }
    }

    void printLastProcedures() {
        if (isEmpty()) {
            cout << "There are no procedures to display.\n";
            return;
        }

        stack<StackNode*> tempStack;
        int count = 0;

        while (!isEmpty() && count != 5) {
            tempStack.push(top);
            cout << tempStack.top()->getDescribe() << endl;

            auto time = chrono::system_clock::to_time_t(tempStack.top()->getProcedureTime());
            char buffer[26];
            ctime_s(buffer, sizeof(buffer), &time);
            cout << buffer << endl;
            pop();
            count++;
        }

        while (!tempStack.empty()) {
            pushToStack(tempStack.top());
            tempStack.pop();
        }
    }
    StackNode* topNode() {
        return top;
    }
    void search(chrono::system_clock::time_point time) {
        stack<StackNode*> tempStack;
        if (isEmpty()) {
            cout << "Stack is empty, no elements to search.\n";
            return;
        }
        bool found = false;
        auto targetTime = chrono::system_clock::to_time_t(time);
        tm targetTm;
        localtime_s(&targetTm, &targetTime);

        while (!isEmpty()) {
            tempStack.push(topNode());
            pop();
        }

        while (!tempStack.empty()) {
            StackNode* temp = tempStack.top();
            auto procTime = chrono::system_clock::to_time_t(temp->getProcedureTime());
            tm procTm;
            localtime_s(&procTm, &procTime);

            if (targetTm.tm_hour == procTm.tm_hour) {
                cout << temp->getDescribe();
                char buffer[26];
                ctime_s(buffer, sizeof(buffer), &procTime);
                cout << buffer << endl;
                found = true;
            }
            tempStack.pop();
            pushToStack(temp);
        }

        if (!found) {
            cout << "No element found with the specified hour.\n";
        }
    }
};
