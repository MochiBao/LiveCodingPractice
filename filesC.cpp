#include <iostream>
#include <cstdlib>
using namespace std;

struct Node {
    int data; 
    Node* next; Node* prev;
    Node (int value) : data(value), next(nullptr), prev(nullptr) {};
};

struct LinkedList {
    Node* head;
    Node* tail;
    LinkedList () : head(nullptr), tail(nullptr) {};

    void push_back(int value) {
        Node* newNode = new Node(value);
        if (head == nullptr) {
            head = newNode;
            tail = newNode;
        }
        else {
            tail ->next = newNode;
            newNode -> prev = tail;
            tail = newNode;
        }
    }

    void print () {
        Node* current = head;
        while (current != nullptr) {
            cout << current -> data << " ";
            current = current -> next;
        }
    }

    Node* at (int index) {
        int n = 0;
        Node* ptr = head;
        while (n != index && ptr != nullptr) {
            ptr = ptr -> next;
            n++;
        }
        return ptr;
    }
};

void addElements (LinkedList &list) {
    int n, number;
    cout << "Enter how elements you want to add: ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        cout << i + 1 << ". ";
        cin >> number;
        list.push_back(number);
    }
}

void openFile (LinkedList &list) {
    FILE* file = fopen("text.txt", "w");
    if (!file) cout << "Error while opening file";
    Node* current = list.head;
    while (current != nullptr) {
        fscanf(file, "%d", current -> data);
        current = current -> next;
    }
    fclose(file);
}

// Node findElement (LinkedList &list) {
//     int index;
//     cout << "Enter id elementa yakogo by hochete znayty: " ;
//     cin >> index;
//     list.at(index);
// }
int main () {
    LinkedList list;
    addElements(list);
    list.print();
    int index;
    cout << "\n Enter index: ";
    cin >> index;
    Node* foundNode = list.at(index);
    cout << foundNode -> data;
    cout << "\n Writing to file";
    openFile (list);
    return 0;
}