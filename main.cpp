#include <iostream>
#include <string>
#include <fstream>
#include <algorithm>
#include <iomanip>
using namespace std;
using ll = long long;

class User {
    public:
    string name;
    int* key = NULL;
    int accumulatedDistance = 0;
    int discount = 0;
    public:

    int createId (string name) {
    int size = name.length();
    int* Id = new int[size];
    sort(name.begin(), name.end());
    for (int i = 0; i < size; i++) {
        Id[i] = name[i] * 0.4;
    }

    for (int i = 0; i < size; i++) {
        cout << Id[i] << " ";
    }
     return *Id;
    }

    bool isPalindrome (long long distance) {
    long long original = distance;
    long long reversed = 0;
    while (distance > 0) {
        reversed = reversed * 10 + distance % 10;
        distance /= 10;
    }
    return original == reversed;
    }

    int countDiscount (int accumulatedDistance) {
        discount = accumulatedDistance / 100;
        accumulatedDistance -= discount * 100;
        return discount;
    }
    
       
};

void writeToFile () {
    ofstream file("pricing", ios::out);
    if(!file.is_open()) {
        cout << "Error";
        return;
    }

    file << "mi 1609.344" << " ";
    file << "mi_US 1609.347" << " ";
    file << "m 1";
    file.close();
}

double conversation (double distance, string type) {
    ifstream file("pricing", ios::in);
     if(!file.is_open()) {
        cout << "Error";
        return 0;
    }
    double kilometr;
    string name;
    double value = distance;
    double coef_mi, coef_mi_US,coef_m;
    while (file >> name >> value) {
        if(name == "mi") coef_mi = value;
        if(name == "mi_US") coef_mi_US = value;
        if(name == "m") coef_m = value;
    }

    if (type == "mi") kilometr = coef_mi * distance / 1000.0;
    else if (type == "mi_US") kilometr = coef_mi_US * distance / 1000.0;
    else if (type == "m") kilometr = coef_m * distance / 1000.0;

    file.close();
    return kilometr;
}
int main () {
    cout << "Logistics company | Menu" << endl;
    int choice;
    ll distance;
    string type;
    string name;
    double totalCost = 0;
    string c;
    User user;
    cout << "1. Enter a name to create an ID\n2. Enter the distance\n3. Calculate the cost\n";
    do {
        cout << "Enter your choice: ";
        if (!(cin >> choice)) {
            cout << "You entered not a number\n";
            cin.clear();
            cin.ignore();
            choice = -1;
        }
        switch (choice) {
            case 1: {
                cin.ignore();
                cout << "Name: " << endl;
                getline(cin,name);
                user.name = name;
                int id = user.createId(name);
                user.key = &id;
                cout << "User successfully created" << endl;
                writeToFile();
                break;
            }
            case 2: 
                cin >> distance;
                user.accumulatedDistance += distance;
                user.isPalindrome(distance) ? user.accumulatedDistance += 200 : user.accumulatedDistance += 0;
                cout << "Enter type(mi, mi_US, m): " << endl;
                cin >> type;
                cout << "Your distance in kilometers: " << fixed << setprecision(3) << conversation(distance, type) << " km\n";
                break; 
            case 3: 
                cout << "Do you want to use your accumulated bonuses? ";
                if (!(cin >> c)) {
                    cin.clear();
                    cin.ignore();
                    c = "";
                }
                    
               if (c == "yes")
                totalCost = distance * 10 - user.countDiscount(user.accumulatedDistance);
                else
                totalCost = distance * 10;
                cout << "Cost of transportation: " << totalCost << endl;
                break;
            case 0: cout << "Tnanks for choosing our company, goodbye!" << endl;
            break;
        }

    } while (choice != 0);
    return 0;
}