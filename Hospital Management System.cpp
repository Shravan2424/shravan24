#include <iostream>
#include <string>
#include <limits>

using namespace std;

struct Patient {
    int id;
    string name;
    int age;
    string disease;
    Patient* next; // Linked List pointer
    Patient* hashNext; // Hash Table pointer
};

Patient* head = NULL;
const int SIZE = 10;
Patient* hashTable[SIZE] = {NULL};

int hashFunction(int id) {
    return id % SIZE;
}

void registerPatient() {
    Patient* p = new Patient;
    cout << "Enter Patient ID: ";
    cin >> p->id;
    // Check for duplicate ID
    int index = hashFunction(p->id);
    Patient* temp = hashTable[index];
    while (temp != NULL) {
        if (temp->id == p->id) {
            cout << "Patient ID already exists!\n";
            return;
        }
        temp = temp->hashNext;
    }
    cout << "Enter Name: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, p->name);
    cout << "Enter Age: ";
    cin >> p->age;
    cout << "Enter Disease: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, p->disease);
    
    p->next = NULL;
    p->hashNext = NULL;
    
    // Insert into Hash Table
    if (hashTable[index] == NULL) {
        hashTable[index] = p;
    } else {
        temp = hashTable[index];
        while (temp->hashNext != NULL) {
            temp = temp->hashNext;
        }
        temp->hashNext = p;
    }
    
    // Insert into Linked List
    if (head == NULL) {
        head = p;
    } else {
        temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = p;
    }
    cout << "Patient Registered Successfully!\n";
}

void searchPatient() {
    int id;
    cout << "Enter Patient ID to search: ";
    cin >> id;
    int index = hashFunction(id);
    Patient* temp = hashTable[index];
    while (temp != NULL) {
        if (temp->id == id) {
            cout << "\nPatient Found!\n";
            cout << "ID: " << temp->id << endl;
            cout << "Name: " << temp->name << endl;
            cout << "Age: " << temp->age << endl;
            cout << "Disease: " << temp->disease << endl;
            return;
        }
        temp = temp->hashNext;
    }
    cout << "Patient not found!\n";
}

void displayPatients() {
    Patient* temp = head;
    if (temp == NULL) {
        cout << "No patients registered yet.\n";
        return;
    }
    cout << "\n--- Patient Records ---\n";
    while (temp != NULL) {
        cout << "ID: " << temp->id << ", Name: " << temp->name << ", Age: " << temp->age << ", Disease: " << temp->disease << endl;
        temp = temp->next;
    }
}

int main() {
    int choice;
    do {
        cout << "\n--- Hospital Management System ---\n";
        cout << "1. Register Patient\n";
        cout << "2. Search Patient\n";
        cout << "3. Display All Patients\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1:
                registerPatient();
                break;
            case 2:
                searchPatient();
                break;
            case 3:
                displayPatients();
                break;
            case 4:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice! Please try again.\n";
        }
    } while (choice != 4);
    return 0;
}
