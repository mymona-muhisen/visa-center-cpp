#pragma once
#include <string>
#include "Transaction.h"
using namespace std;
class Citizen
{
private:
    Citizen* right;
    Citizen* left;
    int height;
    int id;
    static int count;
    string name;
    Transaction* transaction;
public:
    Citizen(string n, Service* s, string status) : right(nullptr), left(nullptr), height(0) {
        name = n;
        id = count;
        id = ++count;
        transaction = new Transaction( s, id, status);

    }
    Citizen() {
        name = "";
        id = ++count;
        right = nullptr;
        left = nullptr;
        height = 0;
    }
    ~Citizen() {
        delete transaction;
    }
    int getId() const {
        return id;
    }
    int getHeight() const {
        return height;
    }
    Citizen*& getLeft() {
        return left;
    }
    Citizen*& getRight() {
        return right;
    }
    void setLeft(Citizen* c) {
        left = c;
    }
    void setRight(Citizen* c) {
        right = c;
    }
    void setHeight(int h) {
        height = h;
    }
    void setId(int id) {
        id = id;
    }
    void setTransaction(Transaction* t) {
        transaction = t;
    }
    Transaction* getTransaction() { return transaction; }
    void print() const {
        cout << "Citizen Name: " << name << ", ID: " << id << endl;
        if (transaction) {
            transaction->printAllInfo();
        }
    }
};



