#pragma once
#include "Service.h"
#include <string>

class Transaction {
    int transactionId;
    Service* service;
    string condition;

public:
    Transaction(Service* s, int citizenId, string status)
        : transactionId(citizenId), service(s), condition(status) {}

    int getTransactionId() const {
        return transactionId;
    }

    string printInfo() const {
        ostringstream info;
        info << "Transaction ID: " << transactionId << "\n"
            << "Service: " << service->printInfo() << "\n";
        return info.str();
    }

    void printAllInfo() const {
        cout << "Transaction ID: " << transactionId
            << ", Status: " << condition << "\n"
            << service->printInfo() << "\n";
    }
};

