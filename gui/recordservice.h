#ifndef RECORDSERVICE_H
#define RECORDSERVICE_H

#include "appointment.h"
#include "doctor.h"
#include "patient.h"
#include "visit.h"

#include <string>
#include <vector>

namespace RecordService {

std::vector<Patient> patients();
bool addPatient(const Patient& patient, std::string& error);
bool updatePatient(int id, const Patient& patient, std::string& error);
bool deletePatient(int id, std::string& error);

std::vector<Doctor> doctorsList();
bool addDoctor(const Doctor& doctor, std::string& error);
bool updateDoctor(int id, const Doctor& doctor, std::string& error);
bool deleteDoctor(int id, std::string& error);

std::vector<Appointment> appointments();
bool scheduleAppointment(const Appointment& appointment,
                         Appointment& created,
                         std::string& error);
bool processNextAppointment(Appointment& processed);

std::vector<Visit> visits();
bool addVisit(int patientId,
              const std::string& date,
              const std::string& description,
              std::string& error);

}

#endif
