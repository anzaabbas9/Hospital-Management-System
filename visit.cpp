
#include "visit.h"
#include "patient.h"
#include <fstream>
#include <limits>

Visit* visitHead = nullptr;

void addVisit() {

    int id;

    cout << "\nEnter Patient ID: ";
    cin >> id;

    if (findPatient(id) == nullptr) {
        cout << "\nPatient Not Found!\n";
        return;
    }

    Visit* newVisit = new Visit;

    newVisit->patientID = id;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Visit Date: ";
    getline(cin, newVisit->visitDate);

    cout << "Enter Description: ";
    getline(cin, newVisit->description);

    newVisit->next = nullptr;

    if (visitHead == nullptr)
        visitHead = newVisit;
    else {

        Visit* temp = visitHead;

        while (temp->next != nullptr)
            temp = temp->next;

        temp->next = newVisit;
    }

    saveVisits();

    cout << "\nVisit Added Successfully!\n";
}

void displayVisitHistory() {

    int id;

    cout << "\nEnter Patient ID: ";
    cin >> id;

    if (findPatient(id) == nullptr) {
        cout << "\nPatient Not Found!\n";
        return;
    }

    Visit* temp = visitHead;
    bool found = false;

    cout << "\n===== VISIT HISTORY =====\n";

    while (temp != nullptr) {

        if (temp->patientID == id) {

            found = true;

            cout << "\nDate: " << temp->visitDate;
            cout << "\nDescription: " << temp->description;
            cout << "\n----------------------\n";
        }

        temp = temp->next;
    }

    if (!found)
        cout << "\nNo Visit History Found!\n";
}

void saveVisits() {

    ofstream file("visits.txt");

    Visit* temp = visitHead;

    while (temp != nullptr) {

        file << temp->patientID << "|"
             << temp->visitDate << "|"
             << temp->description << "\n";

        temp = temp->next;
    }

    file.close();
}

void loadVisits() {

    ifstream file("visits.txt");

    if (!file.is_open())
        return;

    string line;

    while (getline(file, line)) {

        Visit* v = new Visit;

        size_t pos;

        try {

            pos = line.find('|');
            v->patientID = stoi(line.substr(0, pos));
            line.erase(0, pos + 1);

            pos = line.find('|');
            v->visitDate = line.substr(0, pos);
            v->description = line.substr(pos + 1);

            if (findPatient(v->patientID) == nullptr) {
                delete v;
                continue;
            }

            v->next = nullptr;

            if (visitHead == nullptr)
                visitHead = v;
            else {

                Visit* temp = visitHead;

                while (temp->next != nullptr)
                    temp = temp->next;

                temp->next = v;
            }
        }
        catch (...) {
            delete v;
        }
    }

    file.close();
}

void deletePatientVisits(int patientID) {

    Visit* temp = visitHead;
    Visit* previous = nullptr;

    while (temp != nullptr) {

        if (temp->patientID == patientID) {

            Visit* toDelete = temp;

            if (previous == nullptr)
                visitHead = temp->next;
            else
                previous->next = temp->next;

            temp = temp->next;

            delete toDelete;
        }
        else {

            previous = temp;
            temp = temp->next;
        }
    }
}
