#include "mainwindow.h"

#include "appointment.h"
#include "doctor.h"
#include "patient.h"
#include "visit.h"

#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>

int main(int argc, char* argv[]) {
    QApplication application(argc, argv);
    application.setApplicationName("CarePoint Hospital Management");
    application.setOrganizationName("CarePoint");

    const QString executableDirectory = QCoreApplication::applicationDirPath();
    if (!QFileInfo::exists(QDir::current().filePath("patients.txt"))) {
        QDir dataDirectory(executableDirectory);
        bool foundData = false;
        for (int level = 0; level < 3; ++level) {
            if (QFileInfo::exists(dataDirectory.filePath("patients.txt"))) {
                QDir::setCurrent(dataDirectory.absolutePath());
                foundData = true;
                break;
            }
            if (!dataDirectory.cdUp()) {
                break;
            }
        }
        if (!foundData) {
            QDir::setCurrent(executableDirectory);
        }
    }

    loadPatients();
    loadVisits();
    loadDoctors();
    loadAppointments();

    MainWindow window;
    window.show();
    return application.exec();
}
