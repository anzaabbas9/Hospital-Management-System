#include "gui/recordservice.h"

#include <iostream>
#include <stdexcept>
#include <string>

namespace {

void require(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

}

int main() {
    try {
        std::string error;
        Patient first{10, "Alex Morgan", 36, "Female", "Asthma",
                      "555-0101", nullptr};
        Patient second{20, "Sam Lee", 52, "Male", "Hypertension",
                       "555-0102", nullptr};
        require(RecordService::addPatient(first, error), error);
        require(RecordService::addPatient(second, error), error);
        require(findPatient(10) != nullptr && findPatient(20) != nullptr,
                "Patients were not inserted into the search hash.");
        require(!RecordService::addPatient(first, error),
                "Duplicate patient IDs should be rejected.");

        Patient updated = second;
        updated.name = "Samuel Lee";
        updated.age = 53;
        require(RecordService::updatePatient(20, updated, error), error);
        require(findPatient(20)->name == "Samuel Lee",
                "Patient updates should preserve the hash lookup.");
        updated.name = "Bad|Record";
        require(!RecordService::updatePatient(20, updated, error),
                "Text delimiters must not corrupt persisted records.");

        Doctor doctorOne{7, "Taylor Chen", "Cardiology", "555-0201", 14};
        Doctor doctorTwo{8, "Jordan Patel", "Pediatrics", "555-0202", 9};
        require(RecordService::addDoctor(doctorOne, error), error);
        require(RecordService::addDoctor(doctorTwo, error), error);
        require(findDoctor(7) >= 0 && findDoctor(8) >= 0,
                "Doctors were not added to the existing array.");

        require(RecordService::addVisit(10, "2026-12-19", "Initial assessment", error),
                error);
        require(RecordService::addVisit(20, "2026-12-20", "Follow-up", error),
                error);
        require(RecordService::visits().size() == 2,
                "Visits should be appended to the visit linked list.");

        Appointment draft{};
        draft.patientId = 10;
        draft.doctorId = 7;
        draft.date = "2026-12-21";
        draft.time = "09:30";
        draft.reason = "Routine check";
        draft.priority = 3;
        Appointment firstNormal{};
        require(RecordService::scheduleAppointment(draft, firstNormal, error), error);
        draft.reason = "Second routine check";
        Appointment secondNormal{};
        require(RecordService::scheduleAppointment(draft, secondNormal, error), error);
        draft.reason = "Urgent review";
        draft.priority = 2;
        Appointment urgent{};
        require(RecordService::scheduleAppointment(draft, urgent, error), error);
        draft.reason = "Emergency assessment";
        draft.priority = 1;
        Appointment emergency{};
        require(RecordService::scheduleAppointment(draft, emergency, error), error);
        require(firstNormal.id < secondNormal.id && secondNormal.id < urgent.id &&
                    urgent.id < emergency.id,
                "Appointment IDs should increase as appointments are scheduled.");
        require(RecordService::appointments().size() == 4,
                "Pending appointment count should reflect both queues.");

        Appointment processed{};
        require(RecordService::processNextAppointment(processed) &&
                    processed.id == emergency.id,
                "Emergency appointments must be processed before other priorities.");
        require(RecordService::processNextAppointment(processed) &&
                    processed.id == urgent.id,
                "Urgent appointments must follow emergency appointments.");
        require(RecordService::processNextAppointment(processed) &&
                    processed.id == firstNormal.id,
                "Normal appointments must preserve FIFO order.");
        require(RecordService::processNextAppointment(processed) &&
                    processed.id == secondNormal.id,
                "The second normal appointment should remain second in FIFO order.");
        require(!RecordService::processNextAppointment(processed),
                "Processing an empty appointment queue should report no result.");

        draft.reason = "After queue drained";
        draft.priority = 3;
        Appointment afterDrain{};
        require(RecordService::scheduleAppointment(draft, afterDrain, error), error);
        require(afterDrain.id > emergency.id,
                "Appointment IDs must not be reused after processing a queue.");

        require(RecordService::deletePatient(20, error), error);
        require(findPatient(20) == nullptr,
                "Deleted patients must be removed from the patient hash.");
        require(RecordService::visits().size() == 1,
                "Deleting a patient must remove only their visit history.");
        require(RecordService::deleteDoctor(8, error), error);
        require(findDoctor(8) == -1,
                "Deleted doctors must be removed from the doctor array.");

        std::cout << "Record service tests passed.\n";
        return 0;
    } catch (const std::exception& exception) {
        std::cerr << "Record service test failure: " << exception.what() << '\n';
        return 1;
    }
}
