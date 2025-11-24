#include "keeper.h"

void Keeper::sort(Node *curr, Node *&head) {
    if (head == nullptr || curr->train.getNum() < head->train.getNum()) {
        if (head != nullptr && curr->train.getNum() == head->train.getNum()) {
            cout << "Поезд с таким номером уже существует!\n";
            delete curr;
            return;
        }
        curr->next = head;
        head = curr;
        return;
    }
    
    Node* prev = head;
    while (prev->next != nullptr && prev->next->train.getNum() < curr->train.getNum()) {
        prev = prev->next;
    }
    
    if (prev->next != nullptr && prev->next->train.getNum() == curr->train.getNum()) {
        cout << "Поезд с таким номером уже существует!\n";
        delete curr;
        return;
    }
    
    curr->next = prev->next;
    prev->next = curr;
}

Keeper::Keeper() : header(nullptr)
{
    cout << "Keeper: конструктор по умолчанию\n";
}

Keeper::~Keeper() {
    cout << "Keeper: деструктор по умолчанию\n";
}

void Keeper::addElement(){ 
    string target, time, temp;
    int number;
    cout << "Введите номер поезда: ";
    getline(cin, temp);
    cout << " \nВведите пункт назначения: ";
    getline(cin, target);
    cout << "\nВведите время отправления: ";
    getline(cin, time);
    
    Train c(target, stoi(temp), time);
    sort(new Node(c), header);
}

void Keeper::printAll(){
    if (header->next == nullptr){
        cout << "Нет хранимых поездов\n";
        return;
    }
    for (Node *curr = header; curr != nullptr; curr = curr->next) {
    curr->train.print();
    }
}

void Keeper::pop(int del){
    Node *prev = nullptr;

    for (Node *curr = header; curr != nullptr; prev = curr, curr = curr->next) {
        if (curr->train.getNum() == del){
            if (prev == nullptr){
                header = curr->next;
            } else{
                prev->next = curr->next;
            }
            delete curr;
            cout << "Поезд удален\n";
            return ;
        }
    }
    cout << "Поезда с таким номером не существует\n";
}

Train *Keeper::search(){
    string s;
    Node *prev = nullptr;
    cout << "Введите номер поезда: ";
    getline(cin, s);
    try{
        for (Node *curr = header; curr != nullptr; prev = curr, curr = curr->next) {
            if (curr->train.getNum() == stoi(s)){
                //curr->train.print();
                return &(curr->train);
            }  
        }
    } catch(const std::exception& e){
        cout << "Введите корректный номер\n";
    }
    cout << "Поезда с таким номером не существует\n";
    return nullptr;
}

void Keeper::editElement() {
    Train* found = search(); 
    if (found == nullptr) {
        cout << "поезда с таким номером нет\n";
        return;
    }
    
    int oldNumber = found->getNum(); 
    
    found->setInf();
    
    if (oldNumber != found->getNum()) {
        int newNumber = found->getNum();
        found->setNum(oldNumber); 
        
        pop(oldNumber); 
        
        found->setNum(newNumber);
        sort(new Node(*found), header);
    }
}