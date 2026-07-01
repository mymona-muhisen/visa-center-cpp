#pragma once
#include <iostream>
#include <iomanip>
#include "Citizen.h"
#include "Employee.h"

template <typename T>
class AVL {
    T* root;
public:
    AVL(T* c) { root = c; }
    AVL() { root = nullptr; }
    ~AVL() {
        destroyTree(root);
    }
    int getHeight(T* c) { return c ? c->getHeight() : 0; }
    int getBalanceFactor(T* c) { return c ? getHeight(c->getLeft()) - getHeight(c->getRight()) : 0; }
    bool isEmpty() { return root == nullptr; }
    T*& getRoot() { return root; }
    void printInOrder(T* currentNode) {
        if (currentNode == nullptr) {
            return;
        }
        printInOrder(currentNode->getLeft());
        currentNode->print();
        printInOrder(currentNode->getRight());
    }
    void rightRotate(T*& c) {
        T* x = c->getLeft();
        T* T2 = x->getRight();
        x->setRight(c);
        c->setLeft(T2);
        c->setHeight(max(getHeight(c->getLeft()), getHeight(c->getRight())) + 1);
        x->setHeight(max(getHeight(x->getLeft()), getHeight(x->getRight())) + 1);
        c = x;
    }
    void leftRotate(T*& c) {
        T* y = c->getRight();
        T* T2 = y->getLeft();
        y->setLeft(c);
        c->setRight(T2);
        c->setHeight(max(getHeight(c->getLeft()), getHeight(c->getRight())) + 1);
        y->setHeight(max(getHeight(y->getLeft()), getHeight(y->getRight())) + 1);
        c = y;
    }
    void deleteHelper(int id) { deleteNode(root , id); }
    void deleteNode(T*& node, int id) {
        if (!node) {
            std::cout << "can't delete node. Empty tree\n";
            return;
        }
        if (id < node->getId()) {
            deleteNode(node->getLeft(), id);
        }
        else if (id > node->getId()) {
            deleteNode(node->getRight(), id);
        }
        else {
            if (!node->getLeft() || !node->getRight()) {
                T* temp = node->getLeft() ? node->getLeft() : node->getRight();
                if (!temp) {
                    temp = node;
                    node = nullptr;
                }
                else *node = *temp;
                delete temp;
            }
            else {
                T* temp = find_min(node->getRight());
                node->setId(temp->getId());
                deleteNode(node->getRight(), temp->getId());
            }
        }
        if (!node) return;
        node->setHeight(1 + std::max(getHeight(node->getLeft()), getHeight(node->getRight())));
        int balance = getBalanceFactor(node);
        // LL 
        if (balance > 1 && getBalanceFactor(node->getLeft()) >= 0) {
            rightRotate(node);
            return;
        }
        // RR
        if (balance < -1 && getBalanceFactor(node->getRight()) <= 0) {
            leftRotate(node);
            return;
        }
        // LR 
        if (balance > 1 && getBalanceFactor(node->getLeft()) < 0) {
            leftRotate(node->getLeft());
            rightRotate(node);
            return;
        }
        // RL 
        if (balance < -1 && getBalanceFactor(node->getRight()) > 0) {
            rightRotate(node->getRight());
            leftRotate(node);
            return;
        }
    }
    T* find_min(T* node) {
        if (node == nullptr) return nullptr;
        else {
            T* current = node;
            while (current->getLeft() != nullptr) {
                current = current->getLeft();
            }
            return current;
        }
    }
    void destroyTree(T* node) {
        if (node != nullptr) {
            destroyTree(node->getLeft());
            destroyTree(node->getRight());
            delete node;
        }
    }
    void insert(T* c) { insert_citizen(c, root); }
    void insert_citizen(T* c, T*& currentNode) {
        if (currentNode == nullptr) {
            currentNode = c;
            return;
        }
        if (currentNode->getId() > c->getId()) {
            insert_citizen(c, currentNode->getLeft());
        }
        else if (currentNode->getId() < c->getId()) {
            insert_citizen(c, currentNode->getRight());
        }
        else {
            return;
        }
        currentNode->setHeight(1 + max(getHeight(currentNode->getLeft()), getHeight(currentNode->getRight())));
        int balance = getBalanceFactor(currentNode);
        //std::cout << "BF: " << balance << std::endl;
        // LL Case
        if (balance > 1 && c->getId() < currentNode->getLeft()->getId()) {
            rightRotate(currentNode);
            return;
        }
        // RR Case
        if (balance < -1 && c->getId() > currentNode->getRight()->getId()) {
            leftRotate(currentNode);
            return;
        }
        // LR Case
        if (balance > 1 && c->getId() > currentNode->getLeft()->getId()) {
            leftRotate(currentNode->getLeft());
            rightRotate(currentNode);
            return;
        }
        // RL Case
        if (balance < -1 && c->getId() < currentNode->getRight()->getId()) {
            rightRotate(currentNode->getRight());
            leftRotate(currentNode);
            return;
        }
    }
    void search(int id) {
        T* current = root;
        while (current) {
            if (id == current->getId()) {
                current->print();
                return;
            }
            else if (id < current->getId()) {
                current = current->getLeft();
            }
            else {
                current = current->getRight();
            }
        }
        std::cout << "The person you are searching for is not found\n";
    }
    void printTree() {
        printInOrder(root);
    }

};

template class AVL<Citizen>;
template class AVL<Employee>;