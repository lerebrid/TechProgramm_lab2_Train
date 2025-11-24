#ifndef TRAIN_H
#define TRAIN_H

#include <iostream>
#include <sstream>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;

class Train{ 
    string target;
    int number;
    string time;

    public:
    Train();
    Train(string t, int n, string time);
    Train(Train &n);
    ~Train();

    void setNum(int n);
    int getNum();
    void setInf();
    void print();

    friend istream& operator>>(istream& is, Train& train);
    friend ostream& operator<<(ostream& os, const Train& train);
};

#endif