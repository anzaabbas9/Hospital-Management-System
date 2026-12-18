#include "doctor.h"
#include <fstream>
#include <limits>

Doctor doctors[MAX_DOCTORS];
int doctorCount = 0;

// Search doctor by ID using array
int findDoctor(int id) {

    for (int i = 0; i < doctorCount; i++) {

        if (doctors[i].id == id) {
            return i;
        }
    }

    return -1;
}

// Add Doctor
void addDoctor() {

    if (doctorCount >= MAX_DOCTORS) {
        cout << "\nDoctor List is Full!\n";
        return;
    }

    Doctor d;

    cout << "\nEnter Doctor ID: ";
    cin >> d.id;

    if (d.id <= 0 || findDoctor(d.id) != -1) {
        cout << "\nInvalid or Duplicate Doctor ID!\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Doctor Name: ";
    getline(cin, d.name);

    cout << "Enter Specialization: ";
    getline(cin, d.specialization);

    cout << "Enter Contact: ";
    getline(cin, d.contact);

    cout << "Enter Years of Experience: ";
    cin >> d.experience;

    if (d.experience < 0) {
        cout << "\nExperience cannot be negative!\n";
        return;
    }

    doctors[doctorCount] = d;
    doctorCount++;

    saveDoctors();

    cout << "\nDoctor Added Successfully!\n";
}

// Display Doctors
void displayDoctors() {

    if (doctorCount == 0) {
        cout << "\nNo Doctors Available!\n";
        return;
    }

    cout << "\n===== DOCTOR RECORDS =====\n";

    for (int i = 0; i < doctorCount; i++) {

        cout << "\nDoctor ID: " << doctors[i].id;
        cout << "\nName: " << doctors[i].name;
        cout << "\nSpecialization: " << doctors[i].specialization;
        cout << "\nContact: " << doctors[i].contact;
        cout << "\nExperience: " << doctors[i].experience << " years\n";
    }
}

// Search Doctor
void searchDoctor() {

    int id;

    cout << "\nEnter Doctor ID to Search: ";
    cin >> id;

    int index = findDoctor(id);

    if (index == -1) {
        cout << "\nDoctor Not Found!\n";
        return;
    }

    cout << "\n===== DOCTOR FOUND =====\n";

    cout << "Doctor ID: " << doctors[index].id << endl;
    cout << "Name: " << doctors[index].name << endl;
    cout << "Specialization: " << doctors[index].specialization << endl;
    cout << "Contact: " << doctors[index].contact << endl;
    cout << "Experience: " << doctors[index].experience << " years\n";
}

// Update Doctor
void updateDoctor() {

    int id;

    cout << "\nEnter Doctor ID to Update: ";
    cin >> id;

    int index = findDoctor(id);

    if (index == -1) {
        cout << "\nDoctor Not Found!\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\nEnter New Name: ";
    getline(cin, doctors[index].name);

    cout << "Enter New Specialization: ";
    getline(cin, doctors[index].specialization);

    cout << "Enter New Contact: ";
    getline(cin, doctors[index].contact);

    cout << "Enter New Experience: ";
    cin >> doctors[index].experience;

    if (doctors[index].experience < 0) {
        cout << "\nExperience cannot be negative!\n";
        doctors[index].experience = 0;
    }

    saveDoctors();

    cout << "\nDoctor Updated Successfully!\n";
}

// Delete Doctor
void deleteDoctor() {

    int id;

    cout << "\nEnter Doctor ID to Delete: ";
    cin >> id;

    int index = findDoctor(id);

    if (index == -1) {
        cout << "\nDoctor Not Found!\n";
        return;
    }

    // Shift array elements to the left
    for (int i = index; i < doctorCount - 1; i++) {
        doctors[i] = doctors[i + 1];
    }

    doctorCount--;

    saveDoctors();

    cout << "\nDoctor Deleted Successfully!\n";
}

// Save Doctors to File
void saveDoctors() {

    ofstream file("doctors.txt");

    if (!file) {
        cout << "\nError Saving Doctor Records!\n";
        return;
    }

    for (int i = 0; i < doctorCount; i++) {

        file << doctors[i].id << "|"
             << doctors[i].name << "|"
             << doctors[i].specialization << "|"
             << doctors[i].contact << "|"
             << doctors[i].experience << "\n";
    }

    file.close();
}

// Load Doctors from File
void loadDoctors() {

    ifstream file("doctors.txt");

    if (!file) {
        return;
    }

    doctorCount = 0;

    string line;

    while (getline(file, line) && doctorCount < MAX_DOCTORS) {

        Doctor d;

        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        size_t p3 = line.find('|', p2 + 1);
        size_t p4 = line.find('|', p3 + 1);

        if (p1 == string::npos ||
            p2 == string::npos ||
            p3 == string::npos ||
            p4 == string::npos) {
            continue;
        }

        try {
            d.id = stoi(line.substr(0, p1));
            d.name = line.substr(p1 + 1, p2 - p1 - 1);
            d.specialization = line.substr(p2 + 1, p3 - p2 - 1);
            d.contact = line.substr(p3 + 1, p4 - p3 - 1);
            d.experience = stoi(line.substr(p4 + 1));
        }
        catch (...) {
            continue;
        }

        if (d.id <= 0 || d.experience < 0 || findDoctor(d.id) != -1) {
            continue;
        }

        doctors[doctorCount] = d;
        doctorCount++;
    }

    file.close();
}