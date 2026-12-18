
#include "patient.h"
#include "visit.h"
#include <fstream>
#include <limits>

Patient* head = nullptr;
HashNode* hashTable[TABLE_SIZE] = {nullptr};

int hashFunction(int id) {
    return id % TABLE_SIZE;
}

Patient* findPatient(int id) {

    int index = hashFunction(id);

    HashNode* temp = hashTable[index];

    while (temp != nullptr) {

        if (temp->key == id)
            return temp->patient;

        temp = temp->next;
    }

    return nullptr;
}

void insertIntoHashTable(Patient* patient) {

    int index = hashFunction(patient->id);

    HashNode* newNode = new HashNode;

    newNode->key = patient->id;
    newNode->patient = patient;
    newNode->next = hashTable[index];

    hashTable[index] = newNode;
}

void removeFromHashTable(int id) {

    int index = hashFunction(id);

    HashNode* temp = hashTable[index];
    HashNode* previous = nullptr;

    while (temp != nullptr) {

        if (temp->key == id) {

            if (previous == nullptr)
                hashTable[index] = temp->next;
            else
                previous->next = temp->next;

            delete temp;
            return;
        }

        previous = temp;
        temp = temp->next;
    }
}

void addPatient() {

    Patient* newPatient = new Patient;

    cout << "\nEnter Patient ID: ";
    cin >> newPatient->id;

    if (newPatient->id <= 0 || findPatient(newPatient->id) != nullptr) {

        cout << "\nInvalid or duplicate Patient ID!\n";
        delete newPatient;
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Name: ";
    getline(cin, newPatient->name);

    cout << "Enter Age: ";
    cin >> newPatient->age;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Gender: ";
    getline(cin, newPatient->gender);

    cout << "Enter Disease: ";
    getline(cin, newPatient->disease);

    cout << "Enter Contact: ";
    getline(cin, newPatient->contact);

    newPatient->next = nullptr;

    if (head == nullptr) {
        head = newPatient;
    }
    else {

        Patient* temp = head;

        while (temp->next != nullptr)
            temp = temp->next;

        temp->next = newPatient;
    }

    insertIntoHashTable(newPatient);

    savePatients();

    cout << "\nPatient Registered Successfully!\n";
}

void displayPatients() {

    if (head == nullptr) {
        cout << "\nNo patient records found!\n";
        return;
    }

    Patient* temp = head;

    cout << "\n===== PATIENT RECORDS =====\n";

    while (temp != nullptr) {

        cout << "\nID: " << temp->id;
        cout << "\nName: " << temp->name;
        cout << "\nAge: " << temp->age;
        cout << "\nGender: " << temp->gender;
        cout << "\nDisease: " << temp->disease;
        cout << "\nContact: " << temp->contact;

        cout << "\n--------------------------\n";

        temp = temp->next;
    }
}

void searchPatient() {

    int id;

    cout << "\nEnter Patient ID: ";
    cin >> id;

    Patient* temp = findPatient(id);

    if (temp == nullptr) {
        cout << "\nPatient Not Found!\n";
        return;
    }

    cout << "\nPatient Found!\n";
    cout << "ID: " << temp->id << endl;
    cout << "Name: " << temp->name << endl;
    cout << "Age: " << temp->age << endl;
    cout << "Gender: " << temp->gender << endl;
    cout << "Disease: " << temp->disease << endl;
    cout << "Contact: " << temp->contact << endl;
}

void updatePatient() {

    int id;

    cout << "\nEnter Patient ID to Update: ";
    cin >> id;

    Patient* temp = findPatient(id);

    if (temp == nullptr) {
        cout << "\nPatient Not Found!\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter New Name: ";
    getline(cin, temp->name);

    cout << "Enter New Age: ";
    cin >> temp->age;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter New Gender: ";
    getline(cin, temp->gender);

    cout << "Enter New Disease: ";
    getline(cin, temp->disease);

    cout << "Enter New Contact: ";
    getline(cin, temp->contact);

    savePatients();

    cout << "\nPatient Updated Successfully!\n";
}

void deletePatient() {

    int id;

    cout << "\nEnter Patient ID to Delete: ";
    cin >> id;

    Patient* temp = head;
    Patient* previous = nullptr;

    while (temp != nullptr && temp->id != id) {

        previous = temp;
        temp = temp->next;
    }

    if (temp == nullptr) {
        cout << "\nPatient Not Found!\n";
        return;
    }

    if (previous == nullptr)
        head = temp->next;
    else
        previous->next = temp->next;

    removeFromHashTable(id);

    deletePatientVisits(id);

    delete temp;

    savePatients();
    saveVisits();

    cout << "\nPatient Deleted Successfully!\n";
}

void savePatients() {

    ofstream file("patients.txt");

    Patient* temp = head;

    while (temp != nullptr) {

        file << temp->id << "|"
             << temp->name << "|"
             << temp->age << "|"
             << temp->gender << "|"
             << temp->disease << "|"
             << temp->contact << "\n";

        temp = temp->next;
    }

    file.close();
}

void loadPatients() {

    ifstream file("patients.txt");

    if (!file.is_open())
        return;

    string line;

    while (getline(file, line)) {

        Patient* p = new Patient;

        size_t pos = 0;

        try {

            pos = line.find('|');
            p->id = stoi(line.substr(0, pos));
            line.erase(0, pos + 1);

            pos = line.find('|');
            p->name = line.substr(0, pos);
            line.erase(0, pos + 1);

            pos = line.find('|');
            p->age = stoi(line.substr(0, pos));
            line.erase(0, pos + 1);

            pos = line.find('|');
            p->gender = line.substr(0, pos);
            line.erase(0, pos + 1);

            pos = line.find('|');
            p->disease = line.substr(0, pos);
            line.erase(0, pos + 1);

            p->contact = line;

            if (p->id <= 0 || findPatient(p->id) != nullptr) {
                delete p;
                continue;
            }

            p->next = nullptr;

            if (head == nullptr)
                head = p;
            else {

                Patient* temp = head;

                while (temp->next != nullptr)
                    temp = temp->next;

                temp->next = p;
            }

            insertIntoHashTable(p);

        }
        catch (...) {
            delete p;
        }
    }

    file.close();
}
