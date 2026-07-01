#pragma once
#include "Service.h"
#include "AVL.h"
#include "Stack.h"
#include <vector>
#include <thread>
class Center {
private:
    vector<Service*> services;
    AVL<Citizen>* citizensTree;
    AVL<Employee>* employeesTree;
    Stack* classifier;

public:
   
    Center() : citizensTree(new AVL<Citizen>()), employeesTree(new AVL<Employee>()), classifier(new Stack()){}

    ~Center() {
        for (auto service : services) {
            delete service;
        }
        services.clear();
        delete citizensTree;
        delete employeesTree;
    }

    Service* addServiceToCenter(string name, chrono::minutes duration) {
        Service* s = new Service(name, duration);
        services.push_back(s);
        return s;
    }

    Employee* addEmployeeToTree(string fName, string lName, string e_mail, int serviceId) {
        string procedure;
        if (services.empty()) {
            cerr << "The center has no services.\n";
            return nullptr;
        }
        for (Service* s : services) {
            if (s->getServiceId() == serviceId) {
                Employee* emp = new Employee(fName, lName, e_mail, s);
                procedure = "A new employee has been created at \n";
                classifier->pushToStack(procedure, chrono::system_clock::now());
                this_thread::sleep_for(chrono::seconds(2));
                employeesTree->insert(emp);
                procedure = "An employee has been added to the tree at\n";
                classifier->pushToStack(procedure, chrono::system_clock::now());
                this_thread::sleep_for(chrono::seconds(2));
                return emp;
            }
        }
        cerr << "The service number '" << serviceId << "' is not available at the center.\n";
        return nullptr;
    }

    Employee* addEmployeeToTree(string fName, string lName, string e_mail, Service* service) {
        string procedure;
        if (services.empty()) {
            cerr << "The center has no services.\n";
            return nullptr;
        }
        Employee* emp = new Employee(fName, lName, e_mail, service);
        procedure = "A new employee has been created at \n";
        classifier->pushToStack(procedure, chrono::system_clock::now());
        this_thread::sleep_for(chrono::seconds(2));
        employeesTree->insert(emp);
        procedure = "An employee has been added to the tree at\n";
        classifier->pushToStack(procedure, chrono::system_clock::now());
        this_thread::sleep_for(chrono::seconds(2));
        printEmployeeInfo(emp);
        return emp;
    }

    Citizen* addNewCitizenToTree(string n, int serviceId, string status) {
        string procedure;
        auto now = chrono::system_clock::now();
        if (services.empty()) {
            cerr << "The center has no services.\n";
            return nullptr;
        }
        for (Service* s : services) {
            if (s->getServiceId() == serviceId) {
                Citizen* citizen = new Citizen(n, s, status);
                procedure = "A new citizen has been created at \n";
                classifier->pushToStack(procedure, now);
                this_thread::sleep_for(chrono::seconds(2));
                citizensTree->insert(citizen);
                procedure = "A citizen has been added to the tree at\n";
                classifier->pushToStack(procedure, chrono::system_clock::now());
                this_thread::sleep_for(chrono::seconds(2));
                printCitizenInfo(citizen);
                return citizen;
            }
        }
        cerr << "The service number '" << serviceId << "' is not available at the center.\n";
        return nullptr;
    }
    Citizen* addCitizenToTree(string n, Service* service, string status) {
        string procedure;
        auto now = chrono::system_clock::now();
        if (services.empty()) {
            cerr << "The center has no services.\n";
            return nullptr;
        }
        Citizen* citizen = new Citizen(n, service, status);
        procedure = "A new citizen has been created at \n";
        classifier->pushToStack(procedure, now);
        this_thread::sleep_for(chrono::seconds(2));
        citizensTree->insert(citizen);
        procedure = "A citizen has been added to the tree at\n";
        classifier->pushToStack(procedure, chrono::system_clock::now());
        this_thread::sleep_for(chrono::seconds(2));
        printCitizenInfo(citizen);
        return citizen;
    }
    Citizen* addCitizenToTree(Citizen* c) {
        string procedure;
        auto now = chrono::system_clock::now();
        if (services.empty()) {
            cerr << "The center has no services.\n";
            return nullptr;
        }
        citizensTree->insert(c);
        procedure = "A citizen has been added to the tree at\n";
        classifier->pushToStack(procedure, chrono::system_clock::now());
        this_thread::sleep_for(chrono::seconds(2));
        printCitizenInfo(c);
        return c;
            
    }
    void printService(Service* s) {
        cout << s->printInfo() << endl;
    }

    void printAllServicesInfo() const {
        for (Service* s : services) {
            cout << s->printInfo() << endl;
        }
    }

    void printServicesName() const {
        for (Service* s : services) {
            cout << s->getServiceName() << endl;
        }
    }
    void deleteEmployeeFromCenter(int empId) {
        employeesTree->deleteHelper(empId);
    }

    void printCitizenInfo(Citizen* c) const {
        if (c) c->print();
    }
    void printEmployeeInfo(Employee* emp) const {
        if (emp) emp->print();
    }
    void printCitizenTree() {
        citizensTree->printTree();
    }
    void printEmployeeTree() {
        employeesTree->printTree();
    }
    void searchForCitizen(int id) {
        citizensTree->search(id);
    }
    void searchForEmployee(int id) {
        employeesTree->search(id);
    }
    void printLast_5_Procedure() {
        classifier->printLastProcedures();
    }
    void printAllProcedures() {
        classifier->print();
    }
    void searchForProcedure(chrono::system_clock::time_point time) {
        classifier->search(time);
    }

};

