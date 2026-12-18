
#include "patient.h"
#include "visit.h"
#include "doctor.h"
#include "appointment.h"

int main() {

    // Load saved records
    loadPatients();
    loadVisits();
    loadDoctors();
    loadAppointments();

    int choice;

    do {

        cout << "\n===== HOSPITAL MANAGEMENT SYSTEM =====\n";

        cout << "\n--- PATIENT MANAGEMENT ---\n";
        cout << "1. Register Patient\n";
        cout << "2. Display Patients\n";
        cout << "3. Search Patient\n";
        cout << "4. Update Patient\n";
        cout << "5. Delete Patient\n";
        cout << "6. Add Patient Visit\n";
        cout << "7. Display Visit History\n";

        cout << "\n--- DOCTOR MANAGEMENT ---\n";
        cout << "8. Add Doctor\n";
        cout << "9. Display Doctors\n";
        cout << "10. Search Doctor\n";
        cout << "11. Update Doctor\n";
        cout << "12. Delete Doctor\n";

        cout << "\n--- APPOINTMENT MANAGEMENT ---\n";
        cout << "13. Schedule Appointment\n";
        cout << "14. Display Appointments\n";
        cout << "15. Process Next Appointment\n";

        cout << "\n16. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            addPatient();
            break;

        case 2:
            displayPatients();
            break;

        case 3:
            searchPatient();
            break;

        case 4:
            updatePatient();
            break;

        case 5:
            deletePatient();
            break;

        case 6:
            addVisit();
            break;

        case 7:
            displayVisitHistory();
            break;

        case 8:
            addDoctor();
            break;

        case 9:
            displayDoctors();
            break;

        case 10:
            searchDoctor();
            break;

        case 11:
            updateDoctor();
            break;

        case 12:
            deleteDoctor();
            break;

        case 13:
            scheduleAppointment();
            break;

        case 14:
            displayAppointments();
            break;

        case 15:
            processNextAppointment();
            break;

        case 16:
            savePatients();
            saveVisits();
            saveDoctors();
            saveAppointments();

            cout << "\nData Saved. Exiting Program...\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 16);

    return 0;
}
