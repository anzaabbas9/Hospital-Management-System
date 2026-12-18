
#ifndef PATIENT_H
#define PATIENT_H

#include <iostream>
#include <string>
using namespace std;

#define TABLE_SIZE 100

struct Patient {
    int id;
    string name;
    int age;
    string gender;
    string disease;
    string contact;
    Patient* next;
};

struct HashNode {
    int key;
    Patient* patient;
    HashNode* next;
};

extern Patient* head;
extern HashNode* hashTable[TABLE_SIZE];

int hashFunction(int id);
Patient* findPatient(int id);
void insertIntoHashTable(Patient* patient);
void removeFromHashTable(int id);

void addPatient();
void displayPatients();
void searchPatient();
void updatePatient();
void deletePatient();

void savePatients();
void loadPatients();

#endif
