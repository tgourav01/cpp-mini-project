#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

struct Contact {
    string name;
    string phone;
    string email;
};

int main() {
    Contact contact;
    int choice;
    fstream file;

    do {
        cout << "\n===== Contact Management System =====\n";
        cout << "1. Add Contact\n";
        cout << "2. View Contacts\n";
        cout << "3. Search Contact\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                cin.ignore();
                cout << "Enter Name: ";
                getline(cin, contact.name);
                cout << "Enter Phone: ";
                getline(cin, contact.phone);
                cout << "Enter Email: ";
                getline(cin, contact.email);

                file.open("contacts.txt", ios::app);
                if (file.is_open()) {
                    file << contact.name << "," << contact.phone << "," << contact.email << "\n";
                    file.close();
                    cout << "Contact added successfully!\n";
                } else {
                    cout << "Error opening file!\n";
                }
                break;
            }

            case 2: {
                file.open("contacts.txt", ios::in);
                if (file.is_open()) {
                    string line;
                    bool empty = true;
                    cout << "\n--- All Contacts ---\n";
                    while (getline(file, line)) {
                        empty = false;
                        stringstream ss(line);
                        string name, phone, email;
                        getline(ss, name, ',');
                        getline(ss, phone, ',');
                        getline(ss, email, ',');
                        cout << "Name : " << name << "\n";
                        cout << "Phone: " << phone << "\n";
                        cout << "Email: " << email << "\n";
                        cout << "------------------------\n";
                    }
                    if (empty)
                        cout << "No contacts found.\n";
                    file.close();
                } else {
                    cout << "No contacts file found.\n";
                }
                break;
            }

            case 3: {
                cin.ignore();
                string searchName;
                cout << "Enter name to search: ";
                getline(cin, searchName);
                file.open("contacts.txt", ios::in);
                bool found = false;
                if (file.is_open()) {
                    string line;
                    cout << "\n--- Search Results ---\n";
                    while (getline(file, line)) {
                        if (line.find(searchName) != string::npos) {
                            stringstream ss(line);
                            string name, phone, email;
                            getline(ss, name, ',');
                            getline(ss, phone, ',');
                            getline(ss, email, ',');
                            cout << "Name : " << name << "\n";
                            cout << "Phone: " << phone << "\n";
                            cout << "Email: " << email << "\n";
                            cout << "------------------------\n";
                            found = true;
                        }
                    }
                    if (!found)
                        cout << "No contacts matched your search.\n";
                    file.close();
                } else {
                    cout << "No contacts file found.\n";
                }
                break;
            }

            case 4:
                cout << "Exiting program. Goodbye!\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 4);
    return 0;
}
