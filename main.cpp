// CodeAlpha Task 2: Login and Registration System
// Author: Muhammad Pervaiz
#include <iostream>
#include <fstream>
#include <string>
#include <functional>
using namespace std;

const string FILE_NAME = "users.txt";

// Simple hash so plain passwords are not stored directly (demo purpose).
string hashPassword(const string& password) {
    size_t h = std::hash<string>{}(password + "codealpha_salt");
    return to_string(h);
}

bool userExists(const string& username) {
    ifstream in(FILE_NAME);
    string u, p;
    while (in >> u >> p) {
        if (u == username) return true;
    }
    return false;
}

bool validInput(const string& s) {
    if (s.size() < 4) return false;
    for (char c : s) if (c == ' ' || c == '\t') return false;
    return true;
}

void registerUser() {
    string username, password;
    cout << "\n--- Registration ---\n";
    cout << "Enter username (min 4 characters, no spaces): ";
    cin >> username;
    cout << "Enter password (min 4 characters, no spaces): ";
    cin >> password;
    if (!validInput(username) || !validInput(password)) {
        cout << "Error: Username and password must be at least 4 characters without spaces.\n";
        return;
    }
    if (userExists(username)) {
        cout << "Error: Username already exists. Please choose another.\n";
        return;
    }
    ofstream out(FILE_NAME, ios::app);
    if (!out) {
        cout << "Error: Could not open user database file.\n";
        return;
    }
    out << username << ' ' << hashPassword(password) << '\n';
    cout << "Registration successful. Welcome, " << username << "!\n";
}

void loginUser() {
    string username, password;
    cout << "\n--- Login ---\n";
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;
    ifstream in(FILE_NAME);
    string u, p;
    bool found = false;
    while (in >> u >> p) {
        if (u == username) {
            found = true;
            if (p == hashPassword(password))
                cout << "Login successful. Welcome back, " << username << "!\n";
            else
                cout << "Error: Incorrect password.\n";
            break;
        }
    }
    if (!found) cout << "Error: User not found. Please register first.\n";
}

int main() {
    int choice;
    do {
        cout << "\n===== Login and Registration System =====\n";
        cout << "1. Register\n2. Login\n3. Exit\nEnter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1: registerUser(); break;
            case 2: loginUser(); break;
            case 3: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 3);
    return 0;
}
