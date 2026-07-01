#pragma once
#include <string>
#include <chrono>
#include <iostream>
#include <sstream>
using namespace std;
class Service {
    string name;
    static int serviceCount;
    int serviceId;
    chrono::minutes processTime;
    const chrono::minutes signTime = chrono::minutes(5);

public:
    Service(string n, chrono::minutes duration) {
        name = n;
        serviceId = ++serviceCount;
        processTime = duration + signTime;
    }

    chrono::minutes getServiceTime() const {
        return processTime;
    }

    string getServiceName() const {
        return name;
    }

    int getServiceId() const {
        return serviceId;
    }
    string printInfo() const {
        return "service : " + name +
            " , id : " + to_string(serviceId) +
            " , time : " + to_string(processTime.count()) + " minutes \n";
    }
};
