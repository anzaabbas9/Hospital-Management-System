#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QLineEdit;
class QStackedWidget;
class QTableWidget;

class MainWindow : public QMainWindow {
public:
    explicit MainWindow(QWidget* parent = nullptr);

private:
    QStackedWidget* pages = nullptr;
    QTableWidget* patientTable = nullptr;
    QTableWidget* doctorTable = nullptr;
    QTableWidget* dashboardAppointmentTable = nullptr;
    QTableWidget* appointmentTable = nullptr;
    QTableWidget* visitTable = nullptr;
    QLineEdit* patientSearch = nullptr;
    QLineEdit* doctorSearch = nullptr;
    QLineEdit* visitSearch = nullptr;

    QWidget* createDashboard();
    QWidget* createPatientsPage();
    QWidget* createDoctorsPage();
    QWidget* createAppointmentsPage();
    QWidget* createVisitsPage();

    void navigateTo(int page);
    void refreshAll();
    void refreshDashboard();
    void refreshPatients();
    void refreshDoctors();
    void refreshAppointments();
    void refreshVisits();
    void showVisitHistory(int patientId);
    void addPatient();
    void editPatient();
    void deletePatient();
    void showPatientDetails();
    void addDoctor();
    void editDoctor();
    void deleteDoctor();
    void scheduleAppointment();
    void processNextAppointment();
    void addVisit();
};

#endif
