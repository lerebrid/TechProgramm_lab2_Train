#include <iostream>
#include <sstream>
#include <fstream>
#include <string>

using namespace std;

class Train{
    string target;
    int number;
    string time;

    public:
    Train(){
        target = "none";
        number = -1;
        time = "none";
    }
    Train(std::string t, int n, std::string time)
     : target(t), number(n), time(time){}
    
     Train(Train &n) : target(n.target), number(n.number), time(n.time) {
       cout << "Конструктор копирования\n";

     }
    ~Train(){
        std::cout << "Объект поезда номер " << number << " удален\n";
    }

    int getNum(){
        return number;
    }
    // сетеры и гетеры минимум гетер для намбера
    void print(){
        
    }
    // удаление в кипере, редактирование и добавление
    //3 сетера, которые вызывются в кипере.
};

struct Node
{
    Node *next;
    Train train;

    Node(Train &train){
        this->train = train;
        next = nullptr;
        
    }

};

class Keeper{
    Node *header;

    void sortKeeper(Node *curr, Node *&head){ 
        if (curr->train.getNum() < head->train.getNum() or head == nullptr)
        {
            curr->next = head;
            head = curr;
            return ;
        }
        sortKeeper(curr, head->next);
        
    }

    public:
    Keeper() : header(nullptr){}
    

    void push(){ // запрос данных с консоли
        string target;
        int number;
        string time;
        Train c(target, number, time);
        
        //sortKeeper(new Node (c), );
    }

    void printAll(){

    }
    void pop(){
        
    }
};

int main(){
    Train n1;
    Train n2(n1);
    return 0;
}
