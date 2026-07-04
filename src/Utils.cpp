#include "Utils.h"
#include <iostream>
#include <limits>
#include <cctype>

using namespace std;

const string SUBJECTS[6]    = { "", "Science", "Maths", "English", "Life Studies", "French" };
const string DEPARTMENTS[5] = { "", "Cleaning", "Management", "Administration", "Support" };

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void waitForEnter() {
    cout << "\nPress Enter to continue...";
    cin.get();
}

string toUpperCase(string str) {
    for (char& c : str) c = static_cast<char>(toupper(c));
    return str;
}

string toLowerCase(string str) {
    for (char& c : str) c = static_cast<char>(tolower(c));
    return str;
}

// DJB2 Hash Function
string hashPassword(const string& password) {
    unsigned long hash = 5381;
    for (char c : password) {
        hash = ((hash << 5) + hash) + c;
    }
    return to_string(hash);
}
