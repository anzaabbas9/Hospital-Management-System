#include "appointment.h"
#include <fstream>
#include <limits>

// Global queues
queue<Appointment> normalQueue;

priority_queue<
    Appointment,
    vector<Appointment>,
    EmergencyCompare
> emergencyQueue;

int appointmentCount = 0;
int nextAppointmentId = 1;

// Schedule Appointment
void scheduleAppointment() {

    if (appointmentCount >= MAX_APPOINTMENTS) {
        cout << "\nAppointment Limit Reached!\n";
        return;
    }

    Appointment a;

    a.id = nextAppointmentId++;

    cout << "\n===== SCHEDULE APPOINTMENT =====\n";

    cout << "Appointment ID: " << a.id << endl;

    cout << "Enter Patient ID: ";
    cin >> a.patientId;

    if (a.patientId <= 0) {
        cout << "\nInvalid Patient ID!\n";
        nextAppointmentId--;
        return;
    }

    cout << "Enter Doctor ID: ";
    cin >> a.doctorId;

    if (a.doctorId <= 0) {
        cout << "\nInvalid Doctor ID!\n";
        nextAppointmentId--;
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Appointment Date: ";
    getline(cin, a.date);

    cout << "Enter Appointment Time: ";
    getline(cin, a.time);

    cout << "Enter Reason: ";
    getline(cin, a.reason);

    cout << "\nSelect Appointment Priority:\n";
    cout << "1. Emergency\n";
    cout << "2. Urgent\n";
    cout << "3. Normal\n";

    cout << "Enter Priority: ";
    cin >> a.priority;

    if (a.priority < 1 || a.priority > 3) {
        cout << "\nInvalid Priority!\n";
        nextAppointmentId--;
        return;
    }

    // Emergency and urgent appointments
    // enter the Priority Queue.
    if (a.priority == 1 || a.priority == 2) {
        emergencyQueue.push(a);

        cout << "\nAppointment Added to Emergency Priority Queue!\n";
    }
    else {
        // Normal appointments enter FIFO Queue.
        normalQueue.push(a);

        cout << "\nAppointment Added to Normal Queue!\n";
    }

    appointmentCount++;

    saveAppointments();
}

// Display Appointments
void displayAppointments() {

    if (appointmentCount == 0) {
        cout << "\nNo Appointments Available!\n";
        return;
    }

    cout << "\n===== EMERGENCY / URGENT APPOINTMENTS =====\n";

    // Copy priority queue to display without removing records
    priority_queue<
        Appointment,
        vector<Appointment>,
        EmergencyCompare
    > tempEmergency = emergencyQueue;

    while (!tempEmergency.empty()) {

        Appointment a = tempEmergency.top();
        tempEmergency.pop();

        cout << "\nAppointment ID: " << a.id;
        cout << "\nPatient ID: " << a.patientId;
        cout << "\nDoctor ID: " << a.doctorId;
        cout << "\nDate: " << a.date;
        cout << "\nTime: " << a.time;
        cout << "\nReason: " << a.reason;

        if (a.priority == 1)
            cout << "\nPriority: Emergency\n";
        else
            cout << "\nPriority: Urgent\n";
    }

    cout << "\n===== NORMAL APPOINTMENTS =====\n";

    // Copy normal queue to display without removing records
    queue<Appointment> tempNormal = normalQueue;

    while (!tempNormal.empty()) {

        Appointment a = tempNormal.front();
        tempNormal.pop();

        cout << "\nAppointment ID: " << a.id;
        cout << "\nPatient ID: " << a.patientId;
        cout << "\nDoctor ID: " << a.doctorId;
        cout << "\nDate: " << a.date;
        cout << "\nTime: " << a.time;
        cout << "\nReason: " << a.reason;
        cout << "\nPriority: Normal\n";
    }
}

// Process Next Appointment
void processNextAppointment() {

    if (appointmentCount == 0) {
        cout << "\nNo Appointments to Process!\n";
        return;
    }

    Appointment a;

    // Emergency queue gets priority over normal queue
    if (!emergencyQueue.empty()) {

        a = emergencyQueue.top();
        emergencyQueue.pop();

        cout << "\nProcessing Emergency/Urgent Appointment!\n";
    }
    else {

        a = normalQueue.front();
        normalQueue.pop();

        cout << "\nProcessing Normal Appointment!\n";
    }

    cout << "\n===== APPOINTMENT DETAILS =====\n";

    cout << "Appointment ID: " << a.id << endl;
    cout << "Patient ID: " << a.patientId << endl;
    cout << "Doctor ID: " << a.doctorId << endl;
    cout << "Date: " << a.date << endl;
    cout << "Time: " << a.time << endl;
    cout << "Reason: " << a.reason << endl;

    appointmentCount--;

    saveAppointments();

    cout << "\nAppointment Processed Successfully!\n";
}

// Save Appointments to File
void saveAppointments() {

    ofstream file("appointments.txt");

    if (!file) {
        cout << "\nError Saving Appointments!\n";
        return;
    }

    // Save emergency and urgent appointments
    priority_queue<
        Appointment,
        vector<Appointment>,
        EmergencyCompare
    > tempEmergency = emergencyQueue;

    while (!tempEmergency.empty()) {

        Appointment a = tempEmergency.top();
        tempEmergency.pop();

        file << a.id << "|"
             << a.patientId << "|"
             << a.doctorId << "|"
             << a.date << "|"
             << a.time << "|"
             << a.reason << "|"
             << a.priority << "\n";
    }

    // Save normal appointments
    queue<Appointment> tempNormal = normalQueue;

    while (!tempNormal.empty()) {

        Appointment a = tempNormal.front();
        tempNormal.pop();

        file << a.id << "|"
             << a.patientId << "|"
             << a.doctorId << "|"
             << a.date << "|"
             << a.time << "|"
             << a.reason << "|"
             << a.priority << "\n";
    }

    file.close();
}

// Load Appointments from File
void loadAppointments() {

    ifstream file("appointments.txt");

    if (!file) {
        return;
    }

    normalQueue = queue<Appointment>();
    emergencyQueue = decltype(emergencyQueue)();

    appointmentCount = 0;
    nextAppointmentId = 1;

    string line;

    while (getline(file, line) &&
           appointmentCount < MAX_APPOINTMENTS) {

        Appointment a;

        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        size_t p3 = line.find('|', p2 + 1);
        size_t p4 = line.find('|', p3 + 1);
        size_t p5 = line.find('|', p4 + 1);
        size_t p6 = line.find('|', p5 + 1);

        if (p1 == string::npos ||
            p2 == string::npos ||
            p3 == string::npos ||
            p4 == string::npos ||
            p5 == string::npos ||
            p6 == string::npos) {
            continue;
        }

        try {

            a.id = stoi(line.substr(0, p1));

            a.patientId = stoi(
                line.substr(p1 + 1, p2 - p1 - 1)
            );

            a.doctorId = stoi(
                line.substr(p2 + 1, p3 - p2 - 1)
            );

            a.date = line.substr(
                p3 + 1, p4 - p3 - 1
            );

            a.time = line.substr(
                p4 + 1, p5 - p4 - 1
            );

            a.reason = line.substr(
                p5 + 1, p6 - p5 - 1
            );

            a.priority = stoi(line.substr(p6 + 1));

        }
        catch (...) {
            continue;
        }

        if (a.id <= 0 ||
            a.patientId <= 0 ||
            a.doctorId <= 0 ||
            a.priority < 1 ||
            a.priority > 3) {
            continue;
        }

        if (a.priority == 1 || a.priority == 2) {
            emergencyQueue.push(a);
        }
        else {
            normalQueue.push(a);
        }

        appointmentCount++;

        if (a.id >= nextAppointmentId) {
            nextAppointmentId = a.id + 1;
        }
    }

    file.close();
}