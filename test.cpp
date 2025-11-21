struct Node{
    Node *next;
    int value;
    Node( int &value) : value(value){
        next = nullptr;
    }

};

class Keeper{
    Node header;

    public:
    void sort(Node *curr, Node *&head){
        if (curr->value < head->value or head == nullptr) {
            curr->next = head;
            head = curr;
            return ;
        }
        sort(curr, head->next);
        
    }
};