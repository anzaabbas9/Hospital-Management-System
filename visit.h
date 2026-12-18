
#ifndef VISIT_H
#define VISIT_H

#include <iostream>
#include <string>
using namespace std;

struct Visit {
    int patientID;
    string visitDate;
    string description;
    Visit* next;
};

extern Visit* visitHead;

void addVisit();
void displayVisitHistory();

void saveVisits();
void loadVisits();
void deletePatientVisits(int patientID);

#endif
