#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node* prev;
    Node (int val): data(val), next(nullptr), prev(nullptr) {};
};

struct linkedList {
    Node* head;
    Node* tail;
    linkedList () : head(nullptr), tail(nullptr) {};
     ~ linkedList() {
           Node* current = head;
           while (current != nullptr) {
                Node* next = current -> next;
                delete current;
                current = next;
           }
           head = nullptr;
           tail = nullptr;
     }

    void push_back(int data) {
        Node* newNode = new Node(data);
        if (head == nullptr) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            newNode ->prev = tail;
            tail = newNode;
        }
    }

    void pop_back () {
        if (head == nullptr) {
            cout << "Nothing to delete";
            return;
        }
        if (head == tail) {
            head = nullptr;
            tail = nullptr;
            cout << "Deleted last element";
            return;
        }
        Node* needToDelete = tail;
        Node* newTail = tail->prev;
        newTail->next = nullptr;
        tail = newTail;
        delete needToDelete;
    };

    void print () {
        Node* current = head;
        while (current != nullptr) {
            cout << current->data;
            current = current ->next;
        }
    }

    Node* at (int n) {
        Node* ptr = head;
        int index = 0;
        while (n != index) {
            ptr = ptr -> next;
            index++;
        }
        return ptr;
    }

};

void addElements (linkedList& list) {
    int n = 0;
    cout << "Enter how much elements you want to add: ";
    cin >> n;
    int num;
    for (int i = 0; i < n; i++) {
        cin >> num;
        list.push_back(num);
    }
}

void deleteElements (linkedList &list) {
    cout << "\nEnter how much elements you wand to delete: ";
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        list.pop_back();
    }
}

int main () {
    linkedList list;
    addElements(list);
    list.print();
    deleteElements(list);
    list.print();
    return 0;
}