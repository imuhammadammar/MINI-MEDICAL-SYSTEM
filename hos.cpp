#include <iostream>
#include <fstream>
#include <string>

using namespace std;


void add_patient() {
    int age, num;
    string name, disease, number;

    cout << "Welcome to Online Hospital Management System" << endl;
    cout << "__________________________________________________________" << endl;
    cout << "How many patient's data has to be entered: ";
    cin >> num;
    cin.ignore(); 

    ofstream file("patients.txt", ios::app);
    if (!file) {
        cout << "File could not be opened" << endl;
        return;
    }

    for (int i = 0; i < num; i++) {
        cout << "\nPlease enter Patient's name: ";
        getline(cin, name);

        cout << "Please enter Patient's age: ";
        cin >> age;
        cin.ignore();

        cout << "Please enter Patient's disease: ";
        getline(cin, disease);

        cout << "Please enter contact number: ";
        getline(cin, number);

        
        file << name << "," << age << "," << disease << "," << number << endl;
    }

    file.close();
    cout << "\nPatient(s) added successfully!" << endl;
}


void display() {
    cout << "\nWELCOME TO VIEW ALL PATIENTS SECTION" << endl;
    cout << "__________________________________________________________" << endl;

    ifstream file("patients.txt");
    if (!file) {
        cout << "FILE NOT FOUND" << endl;
        return;
    }

    string line;
    while (getline(file, line)) {
        
        size_t pos = 0;
        string token;
        int field = 0;
        cout << "--------------------------" << endl;
        while ((pos = line.find(',')) != string::npos) {
            token = line.substr(0, pos);
            switch (field) {
                case 0: cout << "Name: " << token << endl; break;
                case 1: cout << "Age: " << token << endl; break;
                case 2: cout << "Disease: " << token << endl; break;
            }
            line.erase(0, pos + 1);
            field++;
        }
        cout << "Contact: " << line << endl;
    }
    file.close();
    cout << "--------------------------" << endl;
}

void search() {
    cout << "\nWelcome to Search by Name Section" << endl;
    cout << "__________________________________________________________" << endl;

    cin.ignore();
    string name, line;
    cout << "PLEASE ENTER PATIENT'S NAME: ";
    getline(cin, name);

    ifstream file("patients.txt");
    if (!file) {
        cout << "Sorry, file couldn't be found" << endl;
        return;
    }

    bool found = false;
    while (getline(file, line)) {
        if (line.find(name) != string::npos) {
            cout << "\nRECORD FOUND:" << endl;
            size_t pos = 0;
            string token;
            int field = 0;
            while ((pos = line.find(',')) != string::npos) {
                token = line.substr(0, pos);
                switch (field) {
                    case 0: cout << "Name: " << token << endl; break;
                    case 1: cout << "Age: " << token << endl; break;
                    case 2: cout << "Disease: " << token << endl; break;
                }
                line.erase(0, pos + 1);
                field++;
            }
            cout << "Contact: " << line << endl;
            cout << "--------------------------" << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "Patient not found!" << endl;
    }

    file.close();
}

int main() {
    int choice;
    do {
        cout << "\nWELCOME TO ONLINE MINI HOSPITAL MANAGEMENT SYSTEM" << endl;
        cout << "__________________________________________________________" << endl;
        cout << "1. ADD RECORD" << endl;
        cout << "2. VIEW ALL RECORDS" << endl;
        cout << "3. SEARCH RECORD" << endl;
        cout << "4. EXIT" << endl;
        cout << "Please enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: add_patient(); break;
            case 2: display(); break;
            case 3: search(); break;
            case 4: cout << "EXITING..." << endl; break;
            default: cout << "Please enter a valid number!" << endl;
        }
    } while (choice != 4);

    return 0;
}
