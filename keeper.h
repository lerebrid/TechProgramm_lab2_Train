#ifndef KEEPER_H
#define KEEPER_H
#include "train.h"

struct Node {
    Node *next;
    Train train;

    Node(Train &train) : train(train){
        next = nullptr;
    }
};

class Keeper{
    Node *header; 
    void sort(Node *curr, Node *&head);

    public:
    Keeper();
    ~Keeper();

    void addElement();
    void printAll();
    void pop(int del);
    Train *search();
    void editElement();
};

#endif