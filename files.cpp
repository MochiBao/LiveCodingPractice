#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Student {
    string name;
    string lastName;
    int group;
};

struct Node {
    Student data;
    Node* next;
    Node* prev;
    Node (Student studentData) : data(studentData), next(nullptr), prev(nullptr) {};
};

struct LinkedList  {
    Node* head;
    Node* tail;
    LinkedList () : head(nullptr), tail(nullptr) {};

    LinkedList push_back() {

    }
};

void createFile (LinkedList list) {
    ofstream file("text.txt", ios::out);
    
    Student studentData[5] ={
        {"Sofiia", "Marchynska", 14},
        {"Sergii", "Fedorchuk", 14},
        {"Sasha", "Iesyn", 14},
        {"Olga", "Tushapska", 14},
        {"Alina", "Fedak", 14},
    };

    for (int i = 0; i <5; i++) {
        Node* newNode = new Node(studentData[i]);
        if (list.head == nullptr) list.head = list.tail = newNode;
        else {
            list.tail->next = newNode;
            newNode->prev = list.tail;
            list.tail = newNode;
        }
    }

    Node* current = list.head;
    for (int i = 0; i < 5; i++) {
        file << current->data.name << " ";
        file << current->data.lastName << " ";
        file << current->data.group << " ";
        file << endl;
        current = current -> next;
    }
    file.close();
}

void readFromFile () {
    ifstream file("text.txt", ios::in);
    string name, lastName, group;
    while (file >> name >> lastName >> group) {
        cout << "Name: " << name << " ";
        cout << "LastName: " << lastName << " ";
        cout << "Group: " << group;
        cout << endl;
    }
}
int main () {
    LinkedList list;
    createFile(list);
    readFromFile();
    return 0;
}