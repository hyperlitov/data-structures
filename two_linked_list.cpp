#include <iostream>

struct Node{
    int value;
    Node* next;
    Node* prev;
    Node(int x){
        value = x;
        next = nullptr;
        prev = nullptr;
    }
};



struct TwoLinkedList {
    Node* first, * last;

    TwoLinkedList() {
        first = nullptr;
        last = nullptr;
    }

    Node* push_front(double data) {
        Node* node = new Node(data);

        node->next = first;
        if (first != nullptr)
            first->prev = node;
        if (last == nullptr)
            last = node;
            first = node;

        return node;
    }


    Node* push_back(double data) {
        Node* node = new Node(data);

        node->prev = last;
        if (last != nullptr)
        last->next = node;
        if (first == nullptr)
        first = node;
        last = node;

        return node;
    }

    void pop_front() {
        if (first == nullptr) return;

        Node* node = first->next;
        if (node != nullptr)
            node->prev = nullptr;
        else
            last = nullptr;

        delete first;
        first = node;
    }


    void pop_back() {
        if (last == nullptr) return;

        Node* node = last->prev;
        if (node != nullptr)
            node->next = nullptr;
        else
            first = nullptr;

        delete last;
        last = node;
    }

    Node* getAt(int index) {
        Node* node = first;
        int n = 0;

        while (n != index) {
            if (node == nullptr) return nullptr;
            node = node->next;
            n++;
        }

        return node;
    }

    Node* operator[](int index) {
        return getAt(index);
    }

    Node* insert(int index, double data) {
        Node* right = getAt(index);
        if (right == nullptr)
            return push_back(data);

        Node* left = right->prev;
        if (left == nullptr)
            return push_front(data);

        Node* node = new Node(data);

        node->prev = left;
        node->next = right;
        left->next = node;
        right->prev = node;
        return node;
    }

    void erase(int index) {
        Node* node = getAt(index); //node[index]
        if (node == nullptr)
            return;

        if (node->prev == nullptr) {
            pop_front();
            return;
        }

        if (node->next == nullptr) {
            pop_back();
        return;
    }

    Node* left = node->prev;
    Node* right = node->next;
    left->next = right;
    right->prev = left;

    delete node;
    }

    void print(bool reverse = false){
        if (!reverse){
            for (Node* node = first; node != nullptr; node = node->next)
            std::cout << node->value << " ";
            std::cout << std::endl;
        }
        else{
            for (Node* node = last; node != nullptr; node = node->prev)
            std::cout << node->value << " ";
            std::cout << std::endl;
        }
    }

    int len(){
        int i = 0;
        for(Node* node = first; node != nullptr; node->next){
            i++;
        }
        return i;
    }

    bool is_value(int value){
        for(Node* node = first; node!=nullptr; node->next){
            if(node->value == value){
                return 1;
            }
        }
        return 0;
    }

    Node* min(){
        Node* min_node = first;
        for(Node* node = first; node!=nullptr;node->next){
            if(node->value < min_node->value){
                min_node = node;
            }
        }
        return min_node;
    }

    void change_value(int k, int value){
        Node* node = getAt(k);
        node->value = value;
    }

    void delete_if_value(int value){
        int i = 0;
        for(Node* node = first; node!=nullptr; node->next){
            if(node->value == value){
                erase(i);
            }
            else{
                i++;
            }
        }
    }

    bool isempty(){
        return first == nullptr;
    }

    void swap(int n, int k){
        Node* node1 = getAt(n);
        Node* node2 = getAt(k);

        Node* left1 = node1->prev;
        Node* right1 = node1->next;

        Node* left2 = node2->prev;
        Node* right2 = node2->next;

        Node* tmp_left = left1;
        Node* tmp_right = right1;

        node2->prev = left1;
        node2->next = right1;

        node1->prev = left2;
        node1->next = right2;

        
        
    }


    ~TwoLinkedList() {
        while (first != nullptr)
        pop_front();
    }
};





int main(){
        TwoLinkedList list;
        list.push_back(1);
        list.push_back(2);
        list.push_back(3);
        list.push_back(4);
        list.push_back(5);
    
        list.print();
    
        list.erase(2);
    
        list.print();
    return 0;
}