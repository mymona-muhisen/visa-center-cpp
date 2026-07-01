#pragma once
#include "Citizen.h"
#include "Employee.h"
class AvlNode {  //for AVL
public:
    int id;
    int height;
    AvlNode* left;
    AvlNode* right;
    Citizen* citizen;
    Employee* employee;

    AvlNode(int id, Citizen* citizen = nullptr, Employee* employee = nullptr)
        : id(id), height(1), left(nullptr), right(nullptr), citizen(citizen), employee(employee) {}

    int getId() { return id; }
    void setId(int newId) { id = newId; }

    int getHeight() { return height; }
    void setHeight(int h) { height = h; }

    AvlNode*& getLeft() { return left; }
    void setLeft(AvlNode* node) { left = node; }

    AvlNode*& getRight() { return right; }
    void setRight(AvlNode* node) { right = node; }
};
