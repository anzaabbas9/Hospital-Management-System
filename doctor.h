#ifndef DOCTOR_H
#define DOCTOR_H

#include <iostream>
#include <string>
using namespace std;

#define MAX_DOCTORS 100

struct Doctor {
    int id;
    string name;
    string specialization;
    string contact;
    int experience;
};

extern Doctor doctors[MAX_DOCTORS];
extern int doctorCount;

int findDoctor(int id);

void addDoctor();
void displayDoctors();
void searchDoctor();
void updateDoctor();
void deleteDoctor();

void saveDoctors();
void loadDoctors();

#endif