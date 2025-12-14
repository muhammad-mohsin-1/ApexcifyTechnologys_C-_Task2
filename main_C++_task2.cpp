#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <windows.h>
#include <ctime>

using namespace std;

const int COLOR_RED = 12;
const int COLOR_WHITE = 7;

void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void showErrorMessage(string message) {
    setColor(COLOR_RED);
    cout << "  [!] Error: " << message << endl;
    Beep(500, 300);
    setColor(COLOR_WHITE);
}

string getFileName(string username) {
    return "user_" + username + ".txt";
}

string getCurrentDate() {
    time_t now = time(0);
    struct tm tstruct;
    char buf[80];
    tstruct = *localtime(&now);
    strftime(buf, sizeof(buf), "%Y-%m-%d", &tstruct);
    return string(buf);
}

bool isUserExists(string username) {
    string filename = getFileName(username);
    ifstream file(filename.c_str());
    if (file.good()) {
        file.close();
        return true;
    }
    return false;
}

void registerUser() {
    string username, password;

    cout << "\n--- REGISTRATION ---\n";

    while (true) {
        cout << "Enter Username: ";
        cin >> username;

        if (isUserExists(username)) {
            showErrorMessage("Username already exists! Please enter a different one.");
        } else {
            break;
        }
    }

    while (true) {
        cout << "Enter Password: ";
        cin >> password;
        if(password.length() < 1) {
            showErrorMessage("Password cannot be empty.");
        } else {
            break;
        }
    }

    string filename = getFileName(username);
    ofstream file(filename.c_str());

    if (!file.is_open()) {
        showErrorMessage("System Error: Could not create file.");
        return;
    }

    file << "========================================" << endl;
    file << "       SCHOOL MANAGEMENT SYSTEM         " << endl;
    file << "        USER CREDENTIALS FILE           " << endl;
    file << "========================================" << endl;
    file << "Generated Date: " << getCurrentDate() << endl;
    file << "----------------------------------------" << endl;
    file << "USERNAME : " << username << endl;
    file << "PASSWORD : " << password << endl;
    file << "========================================" << endl;

    file.close();
    cout << "\n  [OK] User Registered & File Created: " << filename << "\n";
}

void loginUser() {
    string username, password;
    string fileWord, storedPass;

    cout << "\n--- LOGIN ---\n";

    while (true) {
        cout << "Enter Username: ";
        cin >> username;

        if (!isUserExists(username)) {
            showErrorMessage("User not found in record.");
            
            cout << "  Do you want to try again? (y/n): ";
            char retry;
            cin >> retry;
            if (retry == 'n' || retry == 'N') {
                return;
            }
        } else {
            break;
        }
    }

    string filename = getFileName(username);
    ifstream file(filename.c_str());
    bool passFoundInFile = false;

    if (file.is_open()) {
        while (file >> fileWord) {
            if (fileWord == "PASSWORD") {
                string separator;
                file >> separator;
                file >> storedPass;
                passFoundInFile = true;
                break;
            }
        }
        file.close();
    }

    if (!passFoundInFile) {
        showErrorMessage("Corrupt file data. Cannot verify.");
        return;
    }

    while (true) {
        cout << "Enter Password: ";
        cin >> password;

        if (password == storedPass) {
            cout << "\n  [OK] Login Successful! Welcome " << username << ".\n";
            break;
        } else {
            showErrorMessage("Wrong Password. Please try again.");
            cout << "  Do you want to try again? (y/n): ";
            char retry;
            cin >> retry;
            if (retry == 'n' || retry == 'N') {
                return;
            }
        }
    }
}

int main() {
    int choice;

    while (true) {
        cout << "\n========================================\n";
        cout << "   SCHOOL OR ACADEMY MANAGEMENT SYSTEM  \n";
        cout << "========================================\n";
        cout << "1. Register User\n";
        cout << "2. Login User\n";
        cout << "3. Exit\n";
        cout << "Select Option: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            showErrorMessage("Invalid input! Please enter a number.");
            continue;
        }

        if (choice == 1) {
            registerUser();
        } 
        else if (choice == 2) {
            loginUser();
        } 
        else if (choice == 3) {
            cout << "Exiting...\n";
            break;
        } 
        else {
            showErrorMessage("Invalid Option! Enter 1, 2, or 3.");
        }
    }

    return 0;
}
