
#include "patient.h"

// Head pointer definition
Patient* head = nullptr;
HashNode* hashTable[TABLE_SIZE] = {nullptr};

void addPatient() {
    Patient* newPatient = new Patient;

    cout << "\nEnter Patient ID: ";
    cin >> newPatient->id;

    cin.ignore();

    cout << "Enter Patient Name: ";
    getline(cin, newPatient->name);

    cout << "Enter Age: ";
    cin >> newPatient->age;

    cin.ignore();

    cout << "Enter Gender: ";
    getline(cin, newPatient->gender);

    cout << "Enter Disease: ";
    getline(cin, newPatient->disease);

    cout << "Enter Contact Number: ";
    getline(cin, newPatient->contact);

    newPatient->next = nullptr;

    if (head == nullptr) {
        head = newPatient;
    }
    else {
        Patient* temp = head;

        while (temp->next != nullptr) {
            temp = temp->next;
        }

        temp->next = newPatient;
    }

    cout << "\nPatient registered successfully!\n";
}

void displayPatients() {

    if (head == nullptr) {
        cout << "\nNo patient records found!\n";
        return;
    }

    Patient* temp = head;

    cout << "\n========== PATIENT RECORDS ==========\n";

    while (temp != nullptr) {

        cout << "\nPatient ID: " << temp->id;
        cout << "\nName: " << temp->name;
        cout << "\nAge: " << temp->age;
        cout << "\nGender: " << temp->gender;
        cout << "\nDisease: " << temp->disease;
        cout << "\nContact: " << temp->contact;

        cout << "\n------------------------------------\n";

        temp = temp->next;
    }
}

void searchPatient() {

    if (head == nullptr) {
        cout << "\nNo patient records available!\n";
        return;
    }

    int searchID;

    cout << "\nEnter Patient ID to search: ";
    cin >> searchID;

    Patient* temp = head;

    while (temp != nullptr) {

        if (temp->id == searchID) {

            cout << "\nPatient Found!\n";
            cout << "ID: " << temp->id << endl;
            cout << "Name: " << temp->name << endl;
            cout << "Age: " << temp->age << endl;
            cout << "Gender: " << temp->gender << endl;
            cout << "Disease: " << temp->disease << endl;
            cout << "Contact: " << temp->contact << endl;

            return;
        }

        temp = temp->next;
    }

    cout << "\nPatient not found!\n";
}

void updatePatient() {

    if (head == nullptr) {
        cout << "\nNo patient records available!\n";
        return;
    }

    int searchID;

    cout << "\nEnter Patient ID to update: ";
    cin >> searchID;

    Patient* temp = head;

    while (temp != nullptr) {

        if (temp->id == searchID) {

            cout << "\nPatient Found! Enter New Details.\n";

            cin.ignore();

            cout << "Enter New Name: ";
            getline(cin, temp->name);

            cout << "Enter New Age: ";
            cin >> temp->age;

            cin.ignore();

            cout << "Enter New Gender: ";
            getline(cin, temp->gender);

            cout << "Enter New Disease: ";
            getline(cin, temp->disease);

            cout << "Enter New Contact: ";
            getline(cin, temp->contact);

            cout << "\nPatient Updated Successfully!\n";
            return;
        }

        temp = temp->next;
    }

    cout << "\nPatient not found!\n";
}

void deletePatient() {

    if (head == nullptr) {
        cout << "\nNo patient records available!\n";
        return;
    }

    int searchID;

    cout << "\nEnter Patient ID to delete: ";
    cin >> searchID;

    Patient* temp = head;
    Patient* previous = nullptr;

    while (temp != nullptr && temp->id != searchID) {
        previous = temp;
        temp = temp->next;
    }

    if (temp == nullptr) {
        cout << "\nPatient not found!\n";
        return;
    }

    if (previous == nullptr) {
        head = head->next;
    }
    else {
        previous->next = temp->next;
    }

    delete temp;

    cout << "\nPatient Deleted Successfully!\n";
}

int hashFunction(int id) {
    return id % TABLE_SIZE;
}
