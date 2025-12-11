#include <iostream>
#include <filesystem>
#include <fstream>
#include <math.h>
#include <string.h>
using namespace std;
const string fileName = "text";
double** matrix () {
    double func = sin(68) * tan(37) * pow(2, 8);
    double** matrix = new double*[10];
    for (int i = 0; i < 10; i++) {
        matrix[i] = new double[10];
        for (int j = 0; j < 10; j++) {
            matrix[i][j] = func;
        }
    }
    return matrix;
}

double** bulbashkaSort(double **matrix) {
    for (int j = 0; j < 10; j++) {
        for (int i = 0; i < 9; i++) {
                bool swapped = false;
                for (int k = 0; k < 9 - i; k++) {
                    if (matrix[k][j] < matrix[k+1][j]) {
                        swap(matrix[k][j], matrix[k+1][j]);
                        swapped = true;
                    }

                }
            if (!swapped) break;
        }
    }
    return matrix;
}   
int *sum (double **matrix) {
    int* sums = new int[10];
    for (int j = 0; j < 10; j++) {
        int sum = 0;
        for (int i = 0; i < 10; i++) {
                sum += matrix[i][j];
        }
        sums[j] = sum;
    } 

    for (int i = 0; i < 10; i++) {
        cout << sums[i] << " ";
    }

    return sums;
}

void writeToFile (int* sum) {
    ofstream file(fileName, ios:: out);
    if (!file.is_open()) {
        cout << "Error";
    } else {
        for (int i = 0; i < 10; i++) {
            file << sum[i] << endl;
        }
    }
    file.close();
}

int dobutokInFile(int *sum) {
    ifstream file(fileName, ios::in);
    int dobutok = 1;
    int value;
    while (file >> value) {
        dobutok *= value;
    }
    cout << "Dobutok all elements: " << dobutok;
    file.close();
    return dobutok;
}

void deleteFile (const string fileName) {
    if (filesystem::remove(fileName)) {
        cout << "Yspishno delete";
    } else cout << "Ne vdalos delete";
}

int main () {
    const int a = 732;
    char choice;
    
    if (a % 2 == 0) {
        double** matrixx = matrix();
        cout << "Matrix: " << endl;
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                cout << matrixx[i][j] << " ";
            }
        cout << endl; }

        cout << "Sorted matrix: ";
        double** bulbashka = bulbashkaSort(matrixx);
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                   cout << bulbashka[i][j] << " "; 
            }
        } cout << endl;

        cout << "\n Matrix sums: ";
        int *suma = sum(matrixx); 
        for (int i = 0; i < 10; i++) {
            cout << suma[i] << " ";
        }  cout << endl;
    writeToFile(suma);
    cout << "Dobutok: " << dobutokInFile(suma) << endl;
    cout << "Do you want delete file?:(y,n) ";
    cin >> choice;
    if (choice == 'y') {
        deleteFile(fileName);
    } else if (choice == 'n') {
        cout << "^-^";
    } else cout << "Not correct choice";
    } else {
        cout << "The number not parne";
    }
    
    
    return 0;
}