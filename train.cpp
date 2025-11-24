#include "train.h"

Train::Train(){
    cout << "Train: Конструктор по умолчанию\n";
    target = "none";
    number = -1;
    time = "none";
}

Train::Train(string t, int n, string time)
    : target(t), number(n), time(time){
    cout << "Train: Параметризированный конструктор\n";
}

Train::Train(Train &n) : target(n.target), number(n.number), time(n.time) {
    cout << "Train: Конструктор копирования\n";
}

Train::~Train(){
    cout << "Объект поезда номер " << number << " удален\n";
}

void Train::setNum(int n){
    number = n; 
} 

int Train::getNum(){
    return number;
}

void Train::setInf() {
    string n, g, t;
    cout << "Введите новый номер: ";
    getline(cin, n);
    try{
        number = stoi(n);
    }
    catch(const std::exception& e){
        cout << "Введите корректный номер\n";
        return;
    }
    cout << "Введите новый пункт назначения: ";
    getline(cin, g);
    target = g;
    cout << "Введите новое время пути: ";
    getline(cin, t);
    time = t;
}

void Train::print(){
    cout << "Поезд № " << number << " едет в ";
    cout << target << " в " << time << " часов\n";
}

istream& operator>>(istream& is, Train& train) {
    string temp;
    
    while (true) {
        cout << "Введите номер поезда: ";
        getline(is, temp);
        try {
            train.number = stoi(temp);
            break;
        } catch (const exception& e) {
            cout << "Ошибка! Введите целое число: ";
        }
    }
    
    cout << "Введите пункт назначения: ";
    getline(is, train.target);
    
    cout << "Введите время пути: ";
    getline(is, train.time);
    
    return is;
}

ostream& operator<<(ostream& os, const Train& train){
    os << "Поезд №" << train.number;
    os << " едет в " << train.target;
    os << " " << train.time << " часов\n";
    return os;
}