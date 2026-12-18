
#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include <iostream>
#include <string>
#include <queue>
#include <vector>
using namespace std;

#define MAX_APPOINTMENTS 200

struct Appointment {
    int id;
    int patientId;
    int doctorId;
    string date;
    string time;
    string reason;
    int priority;
};

// Priority 1 = Emergency
// Priority 2 = Urgent
// Priority 3 = Normal

struct EmergencyCompare {
    bool operator()(const Appointment& a,
                    const Appointment& b) const {
        if (a.priority != b.priority)
            return a.priority > b.priority;

        return a.id > b.id;
    }
};

extern queue<Appointment> normalQueue;

extern priority_queue<
    Appointment,
    vector<Appointment>,
    EmergencyCompare
> emergencyQueue;

void scheduleAppointment();
void displayAppointments();
void processNextAppointment();

void saveAppointments();
void loadAppointments();

#endif
