#pragma once
#include "Service.h"
#include <iostream>
#include <string>
using namespace std;
class Employee
{
private:
    Employee* right;
    Employee* left;
    int height;
    int id;
    static int count;
    string firstName;
    string lastName;
    string email;
    Service* service;
public:
    Employee(string fName, string lName, string e_mail, Service* s)
      : id(++count), firstName(fName), lastName(lName), email(e_mail), service(s) , right(nullptr), left(nullptr), height(0) {}
   
    Employee() : right(nullptr), left(nullptr), id(++count), firstName("fName"), lastName("lName"), email("e_mail"), height(0) {}
    
    int getId() const {
        return id;
    }
    int getHeight() const {
        return height;
    }
    Employee*& getLeft() {
        return left;
    }
    Employee*& getRight() {
        return right;
    }
    void setLeft(Employee* c) {
        left = c;
    }
    void setRight(Employee* c) {
        right = c;
    }
    void setHeight(int h) {
        height = h;
    }
    void setId(int id) {
        id = id;
    }

    void print() const {
        cout << "Employee First Name: " << firstName
            << ", Last Name: " << lastName
            << ", ID: " << id << endl;
        cout << "Service : \n " << service->printInfo() << endl;
    }
};

