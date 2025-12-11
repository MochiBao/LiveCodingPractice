#include <iostream>
#include <string.h>
using namespace std;

int main () {
    const string lastName = "Marchynska";
    const double yards = 130.0;
    const double meters = 130.0 * 0.9144;
    char vowels[6] = {'a', 'e', 'i', 'o', 'u', 'y'};
    int count = 0;
    for (char s : lastName) {
        for (char v : vowels) {
            if (tolower(s) == v) {
                count ++;
            } 
        }
    }
    double lenghtLetter  = count * 0.8;
    double lenght = lenghtLetter * lastName.length();
    cout << "Min.lenght: " << lenght << " m" << endl;

    double centerStart = meters / 2 - 1.5;
    double centerEnd = meters / 2 + 1.5;

    cout << "When writing the surname from the left edge of the field to the right: ";
    double startLeft = 0.0;
    for (int i = 0; i < lastName.size(); i++) {
        double L = startLeft + i * lenghtLetter;
        double R = L + lenghtLetter;
        if (R >= centerStart && L <= centerEnd) {
            cout << lastName[i] << " ";
        }
    }
    cout << "When writing the surname from the right edge of the field to the left: ";
    double startRight = meters - lenght;
    for (int i = 0; i < lastName.size(); i++) {
        double L = startRight + i * lenghtLetter;
        double R =  L + lenghtLetter;
        if (R >= centerStart && L <= centerEnd) {
            cout << lastName[i] << " ";
            
        }
    }
    
}