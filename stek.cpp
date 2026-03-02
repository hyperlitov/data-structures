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

struct stek{
    Node* first;
    stek(){
        first = nullptr;
    }

    void push(int x){
        Node* node = new Node(x);
        node->next = first;
        first = node;

    }
    int pop(){
        if(first == nullptr){
            std::cout << "error";
            return 0;
        }
        Node* node = first;
        int x = node->value;
        first = node->next;
        delete node;
        return x;

    }

    ~stek(){
        while(first != nullptr) std::cout << pop() << std::endl;
        
    }
};

struct queue
{
    Node* first;
    Node* last;
    queue(){
        first = nullptr;
        last = nullptr;
    }

    void push(int value){
        Node* node = new Node(value);
        node->next = nullptr;
        node->prev = last;
        if(last) {
            last->next = node;
        } else {
            first = node;
        }
        last = node;
    }

    int pop(){
        if(first == nullptr) return 0;
        Node* node = first;
        int x = node->value;
        first = node->next;
        if(first) {
            first->prev = nullptr;
        } else {
            last = nullptr;
        }
        delete node;
        return x;
    }
    ~queue(){
        while (first)
        {
            pop();
        }
    }
};

// second Node definition removed - unified above


struct deque
{
    Node* first;
    Node* last;
    deque(){
        first = nullptr;
        last = nullptr;
    }

    Node* push_front(int data) {
        Node* node = new Node(data);

        node->next = first;
        node->prev = nullptr;
        if (first != nullptr)
            first->prev = node;
        else
            last = node;
        first = node;

        return node;
    }


    Node* push_back(int data) {
        Node* node = new Node(data);

        node->prev = last;
        node->next = nullptr;
        if (last != nullptr)
            last->next = node;
        else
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

    ~deque(){
        while (last)
        {
            pop_back();
        }   
    }

};

struct element
{
    int value;
    int priority;
    element* next;
    element* prev;
    element(int x, int y){
        value = x;
        priority = y;
        next = nullptr;
        prev = nullptr;
    }
    
};

struct priority_queue
{
    element* first;
    element* last;
    priority_queue(int value, int priority){
        first = nullptr;
        last = nullptr;
    }

    element* getAt(int index) {
        element* node = first;
        int n = 0;

        while (n != index) {
            if (node == nullptr) return nullptr;
            node = node->next;
            n++;
        }

        return node;
    }

    void push(int value, int priority) {
        element* node = new element(value, priority);
        if(first == nullptr){
            first = node;
            last = node;
        }
        element* n = first;
        for(n; n->priority < node->priority; n->next);
        if(n == first){
            node->next = n;
            first = node;
            return;
        }
        node->next = n->next;
        n->next = node;
        
        if(last == n){
            last = node;
        }
    }
    int pop() {
        if (first == nullptr) return 0;
        if (first == last) {
                int a = last->value;
                delete last;
                first = last = nullptr;
                return a;
        }

        element* node = first;
        int x = node->value;
        first = node->next; 
        delete node;
        return x;
    }


    bool is_empty()
    {
        return first == nullptr;
    }


    ~priority_queue() {
        while (first != nullptr) {
            pop();
        }
        last = nullptr;
    }
};


int main(){

    queue q;
    q.push(1);
    q.push(2);
    q.push(3);
    std::cout << q.pop() << std::endl;
    std::cout << q.pop() << std::endl;  
    std::cout << q.pop() << std::endl;

    

    return 0;
}