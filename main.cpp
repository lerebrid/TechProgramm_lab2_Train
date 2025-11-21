#include <iostream>
#include <sstream>
#include <fstream>
#include <string>

using namespace std;

class Train{ // еще надо перегруженные операции извлечения и вставки для объектов типа TRAIN
    string target;
    int number;
    string time;

    public:
    Train(){
        cout << "Train: Конструктор по умолчанию\n";
        target = "none";
        number = -1;
        time = "none";
    }
    Train(string t, int n, string time)
     : target(t), number(n), time(time){
        cout << "Train: Параметризированный конструктор\n";
     }
    
    Train(Train &n) : target(n.target), number(n.number), time(n.time) {
       cout << "Train: Конструктор копирования\n";

     }
    ~Train(){
        cout << "Объект поезда номер " << number << " удален\n";
    }

    int getNum(){
        return number;
    }
    void setInf(string g, string t) {
        target = g;
        time = t;
    } 
    friend istream& operator>>(istream& is, Train& train);
    friend ostream& operator<<(ostream& os, const Train& train);

    void print(){
        cout << "Поезд № " << number << "едет в ";
        cout << target << " " << time << "часов\n";
    }
};

istream& operator>>(istream& is, Train& train) {
    cout << "";
    is >> train.number; // для пользователю инфу все же сделай
    is >> train.target;
    is >> train.time;
    return is;
    } 

ostream& operator<<(ostream& os, const Train& train){
    os << "Поезд №";
    os << train.number;
    os << train.target;
    os << train.time;
    return os;
    }

struct Node {
    Node *next;
    Train train;

    Node(Train &train){
        this->train = train;
        next = nullptr;
    }
};

class Keeper{
    Node *header; // хедер не меняется
    
    void sort(Node *curr, Node *&head) {  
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

    public:
    Keeper() : header(nullptr){
        cout << "Keeper: конструктор по умолчанию\n";
    }
    
    void addElement(){ 
        string target, time, temp;
        int number;
        cout << "Введите номер поезда: ";
        getline(cin, temp);
        cout << " \nВведите пункт назначения: ";
        getline(cin, target);
        cout << "\nВведите время отправления: ";
        getline(cin, time);
        
        Train c(target, stoi(temp), time);
        sort(new Node (c), header);
    }

    void printAll(){
        for (Node *curr = header; curr != nullptr; curr = curr->next) {
        curr->train.print();
    }
}
    void pop(){
        string del;
        Node *prev = nullptr;
        cout << "Введите номер поезда для удаления: ";
        getline(cin, del);
        for (Node *curr = header; curr != nullptr; prev = curr, curr = curr->next)
        {
            if (curr->train.getNum() == stoi(del)){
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
};

int main(){
    Train n1;
    Train n2(n1);
    cout << "жаба";

    cin >> n1;
    cout << n2;
    return 0;
}