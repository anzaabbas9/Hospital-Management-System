
#ifndef PATIENT_H
#define PATIENT_H

#include <iostream>
#include <string>
using namespace std;

struct Patient {
    int id;
    string name;
    int age;
    string gender;
    string disease;
    string contact;
    Patient* next;
};

extern Patient* head;

// Patient management functions
void addPatient();
void displayPatients();
void searchPatient();
void updatePatient();
void deletePatient();

#endif
#define TABLE_SIZE 100

struct HashNode {
    int key;
    Patient* patient;
    HashNode* next;
};

extern HashNode* hashTable[TABLE_SIZE];
int hashFunction(int id);