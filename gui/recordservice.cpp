#include "recordservice.h"

#include <algorithm>

namespace RecordService {
namespace {

bool hasFileDelimiter(const std::string& value) {
    return value.find_first_of("|\r\n") != std::string::npos;
}

}

std::vector<Patient> patients() {
    std::vector<Patient> result;
    for (Patient* current = head; current != nullptr; current = current->next) {
        Patient copy = *current;
        copy.next = nullptr;
        result.push_back(copy);
    }
    return result;
}

bool addPatient(const Patient& patient, std::string& error) {
    if (patient.id <= 0 || patient.name.empty() || patient.age <= 0 ||
        hasFileDelimiter(patient.name) || hasFileDelimiter(patient.gender) ||
        hasFileDelimiter(patient.disease) || hasFileDelimiter(patient.contact)) {
        error = "Enter a valid ID, name, and age; fields cannot contain | or line breaks.";
        return false;
    }
    if (findPatient(patient.id) != nullptr) {
        error = "That patient ID is already in use.";
        return false;
    }

    Patient* added = new Patient{patient.id, patient.name, patient.age,
                                 patient.gender, patient.disease,
                                 patient.contact, nullptr};
    if (head == nullptr) {
        head = added;
    } else {
        Patient* current = head;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = added;
    }
    insertIntoHashTable(added);
    savePatients();
    return true;
}

bool updatePatient(int id, const Patient& patient, std::string& error) {
    Patient* current = findPatient(id);
    if (current == nullptr) {
        error = "Patient not found.";
        return false;
    }
    if (patient.name.empty() || patient.age <= 0 ||
        hasFileDelimiter(patient.name) || hasFileDelimiter(patient.gender) ||
        hasFileDelimiter(patient.disease) || hasFileDelimiter(patient.contact)) {
        error = "Enter a valid name and age; fields cannot contain | or line breaks.";
        return false;
    }

    current->name = patient.name;
    current->age = patient.age;
    current->gender = patient.gender;
    current->disease = patient.disease;
    current->contact = patient.contact;
    savePatients();
    return true;
}

bool deletePatient(int id, std::string& error) {
    Patient* current = head;
    Patient* previous = nullptr;
    while (current != nullptr && current->id != id) {
        previous = current;
        current = current->next;
    }
    if (current == nullptr) {
        error = "Patient not found.";
        return false;
    }

    if (previous == nullptr) {
        head = current->next;
    } else {
        previous->next = current->next;
    }
    removeFromHashTable(id);
    deletePatientVisits(id);
    delete current;
    savePatients();
    saveVisits();
    return true;
}

std::vector<Doctor> doctorsList() {
    return std::vector<Doctor>(doctors, doctors + doctorCount);
}

bool addDoctor(const Doctor& doctor, std::string& error) {
    if (doctor.id <= 0 || doctor.name.empty() || doctor.experience < 0 ||
        hasFileDelimiter(doctor.name) ||
        hasFileDelimiter(doctor.specialization) ||
        hasFileDelimiter(doctor.contact)) {
        error = "Enter a valid ID, name, and experience; fields cannot contain | or line breaks.";
        return false;
    }
    if (doctorCount >= MAX_DOCTORS) {
        error = "The doctor directory is full.";
        return false;
    }
    if (findDoctor(doctor.id) != -1) {
        error = "That doctor ID is already in use.";
        return false;
    }

    doctors[doctorCount++] = doctor;
    saveDoctors();
    return true;
}

bool updateDoctor(int id, const Doctor& doctor, std::string& error) {
    const int index = findDoctor(id);
    if (index == -1) {
        error = "Doctor not found.";
        return false;
    }
    if (doctor.name.empty() || doctor.experience < 0 ||
        hasFileDelimiter(doctor.name) ||
        hasFileDelimiter(doctor.specialization) ||
        hasFileDelimiter(doctor.contact)) {
        error = "Enter a valid name and experience; fields cannot contain | or line breaks.";
        return false;
    }

    doctors[index] = doctor;
    saveDoctors();
    return true;
}

bool deleteDoctor(int id, std::string& error) {
    const int index = findDoctor(id);
    if (index == -1) {
        error = "Doctor not found.";
        return false;
    }
    for (int i = index; i < doctorCount - 1; ++i) {
        doctors[i] = doctors[i + 1];
    }
    --doctorCount;
    saveDoctors();
    return true;
}

std::vector<Appointment> appointments() {
    std::vector<Appointment> result;

    auto urgent = emergencyQueue;
    while (!urgent.empty()) {
        result.push_back(urgent.top());
        urgent.pop();
    }

    auto normal = normalQueue;
    while (!normal.empty()) {
        result.push_back(normal.front());
        normal.pop();
    }

    std::sort(result.begin(), result.end(),
              [](const Appointment& left, const Appointment& right) {
                  return left.id < right.id;
              });
    return result;
}

bool scheduleAppointment(const Appointment& appointment,
                         Appointment& created,
                         std::string& error) {
    static int nextAppointmentId = 1;
    static bool idInitialized = false;
    const std::vector<Appointment> pending = appointments();
    if (pending.size() >= MAX_APPOINTMENTS) {
        error = "The appointment queue is full.";
        return false;
    }
    if (appointment.patientId <= 0 ||
        findPatient(appointment.patientId) == nullptr) {
        error = "Select an existing patient.";
        return false;
    }
    if (appointment.doctorId <= 0 ||
        findDoctor(appointment.doctorId) == -1) {
        error = "Select an existing doctor.";
        return false;
    }
    if (appointment.priority < 1 || appointment.priority > 3) {
        error = "Select a valid appointment priority.";
        return false;
    }
    if (appointment.date.empty() || appointment.time.empty() ||
        appointment.reason.empty() ||
        hasFileDelimiter(appointment.date) ||
        hasFileDelimiter(appointment.time) ||
        hasFileDelimiter(appointment.reason)) {
        error = "Enter a date, time, and reason without file delimiters.";
        return false;
    }

    if (!idInitialized) {
        for (const Appointment& item : pending) {
            nextAppointmentId = std::max(nextAppointmentId, item.id + 1);
        }
        idInitialized = true;
    }
    created = appointment;
    created.id = nextAppointmentId++;

    if (created.priority == 1 || created.priority == 2) {
        emergencyQueue.push(created);
    } else {
        normalQueue.push(created);
    }
    saveAppointments();
    return true;
}

bool processNextAppointment(Appointment& processed) {
    if (!emergencyQueue.empty()) {
        processed = emergencyQueue.top();
        emergencyQueue.pop();
    } else if (!normalQueue.empty()) {
        processed = normalQueue.front();
        normalQueue.pop();
    } else {
        return false;
    }
    saveAppointments();
    return true;
}

std::vector<Visit> visits() {
    std::vector<Visit> result;
    for (Visit* current = visitHead; current != nullptr; current = current->next) {
        Visit copy = *current;
        copy.next = nullptr;
        result.push_back(copy);
    }
    return result;
}

bool addVisit(int patientId,
              const std::string& date,
              const std::string& description,
              std::string& error) {
    if (findPatient(patientId) == nullptr) {
        error = "Select an existing patient.";
        return false;
    }
    if (date.empty() || description.empty() ||
        hasFileDelimiter(date) || hasFileDelimiter(description)) {
        error = "Enter a visit date and description without | or line breaks.";
        return false;
    }

    Visit* added = new Visit{patientId, date, description, nullptr};
    if (visitHead == nullptr) {
        visitHead = added;
    } else {
        Visit* current = visitHead;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = added;
    }
    saveVisits();
    return true;
}

}
