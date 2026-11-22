
#include "patient.h"

int main()
{

    int choice;

    do
    {
        cout << "\n===== HOSPITAL MANAGEMENT SYSTEM =====\n";
        cout << "1. Register Patient\n";
        cout << "2. Display Patients\n";
        cout << "3. Search Patient\n";
        cout << "5. Delete Patient\n";
        cout << "6. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {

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
            cout << "\nExiting program...\n";
            break;
        default:
            cout << "\nInvalid choice!\n";
        }

    } while (choice != 6);

    return 0;
}
