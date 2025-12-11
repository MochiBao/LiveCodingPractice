#include <iostream>
#include <cstdlib>
#include <fstream>
#include <string.h>
using namespace std;

const int var = 11;
const int rows = 5;
const int col = 5;
const string nameFile = "students.txt";

struct Student {
    string name;
    string lastName;
    double money;
};

struct Node {
    Student data;
    Node* prev;
    Node* next;
    Node (Student studentData) {
        this -> data = studentData;
        this -> prev = this -> next = nullptr;
    }
};

struct LinkedList {
    Node* head;
    Node* tail;
    LinkedList () {
        head = tail = nullptr;
    }

};

double function_1 () {
    float a, b;
    cin >> a >> b;
    int c, d, e;
    cin >> c >> d >> e;
    double f;
    cin >> f;
    double arr[6] = {(double)a,(double)b,(double)c,(double)d,(double)e,f};

    for (int i = 0; i < 5; i++) {
        bool swapped = false;
            for (int j = 0; j < 5; j++) {
                if (arr[j] > arr[j+1]) {
                    swap(arr[j], arr[j+1]);
                    swapped = true;
                }
            }
            if (!swapped) break;
    }

     double max[3] = {arr[3], arr[4], arr[5]};
     double min[3] = {arr[0], arr[1], arr[2]};

     double sumamax = 0;
    double sumamin = 0;
    double result = 0;

     for (int i = 0; i < 3; i++) {
        sumamax += max[i];
     }
        for (int i = 0; i < 3; i++) {
        sumamin+= min[i];
     }
     if (sumamax > sumamin * 4) result = sumamax + sumamin;
    else if(sumamax > sumamin * 3) result = sumamax / sumamin; 
     else if (sumamax > sumamin * 2) result = sumamax * sumamin;
     

     double x = result / var;

    return x;
}

double** function_2 (double &x) {
    double** array = new double*[rows];
    for (int i = 0; i < rows; i++) {
        array[i] = new double[col];
            for (int j = 0; j < col; j++) {
                array[i][j] = x;
            }
    }

      for (int i = 0; i < rows; i++) {
        for (int j = 0; j < col; j++) {
            array[i][j] = (x + var + j+1) * (rand() % 100 + 1);
        }
    }

    return array;
}

void deleteArray (double **matrix) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < col; j++) {
            delete matrix[i];
        }
        delete[] matrix;
    }
}

double* function_3 (double **tower) {
    double* arrMinEl1 = new double[col];
    for (int j = 0; j < col; j++) {
        double min = tower[0][j];
        for (int i = 1; i < rows; i++) {
            if (tower[i][j] < min) min = tower[i][j];
        }
        arrMinEl1[j] = min;
    }

    return arrMinEl1;
}

LinkedList* function_4 (double* y, LinkedList* list) {
    double minEl = y[0];
    for(int i = 0; i < rows; i++) {
        if (y[i] < minEl) minEl = y[i];
    }

     double maxEl = y[0];
    for(int i = 0; i < rows; i++) {
        if (y[i] > maxEl) maxEl = y[i];
    }
    
    double sum1 = y[0] + y[1];
    double sum2 = y[1] + y[2];
    double sum3 = y[2] + y[3];
    double sum4 = y[3] + y[4];
    double sum5 = y[4] + y[0];

    Student student[7] = {
        {"Anna", "Koval", maxEl},
        {"Bogdan", "Melnyk", sum1},
        {"Viktoria", "Shevchenko", sum2},
        {"Dmytro", "Tkachenko", sum3},
        {"Olena", "Petrenko", sum4},
        {"Fedir", "Ivanov", sum5},
        {"Galyna", "Kravchenko", minEl}
    };
    
    for (int i = 0; i < 7; i++) {
         Node* newNode = new Node(student[i]);
         if (list ->  head == nullptr) list -> head = list -> tail = newNode;
         else {
             list-> tail -> next = newNode;
            newNode ->prev = list -> tail;
            list -> tail = newNode;
         }
       
    }
   Node* current = list -> head;
    for (int i = 0; i < 7; i++) {
        cout << "Name: " << current ->data.name << " ";
        cout << "LastName: " << current ->data.lastName << " ";
        cout << "Money: " << current ->data.money << " ";
        cout << endl;
        current = current -> next;
    }
    return list;
}

 
void help_for_function_5 (ofstream& file,LinkedList* newList) {
    if(newList -> head == nullptr) cout << "The list is empty";
    Node* current = newList -> head;
    while (current != nullptr) {
        file << "Name: " << current ->data.name << " ";
        file << "LastName: " <<current ->data.lastName << " ";
        file << "Money: " << current ->data.money << " ";
        file << endl;
        current = current -> next;
    }
}

 void function_5 (LinkedList* newList) {
    ofstream file(nameFile, ios::out);
    if(!file.is_open()) {
        cout << "Error while opening file ";
    } 
    help_for_function_5(file,newList);
    file.close();
 }

 void function_6 () {
    ifstream file(nameFile, ios:: in);
    string line;
    if(!file.is_open()) cout << "File don`t open";
    else {
        while (getline(file, line)) {
            cout << line << endl;
        }
    }
    file.close();
}

int main () {
    LinkedList list;
    double x = function_1();
    cout << x << endl;

    double** tower= function_2(x);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < col; j++) {
            cout << tower[i][j] << " ";
        }
        cout << endl;
    } 
    cout << endl;

    double* y = function_3(tower);
     for (int i = 0; i < rows; i++) {
       cout << y[i] << " ";
    } 
    cout << endl;

    LinkedList* newList = function_4(y,&list);
     cout << endl;

    function_5(newList);
     cout << endl;
    function_6();

    delete[] y;
    deleteArray(tower);
    
    return 0;
}