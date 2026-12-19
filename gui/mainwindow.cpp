#include "mainwindow.h"

#include "recordservice.h"

#include <QComboBox>
#include <QDateEdit>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QFrame>
#include <QColor>
#include <QDate>
#include <QGridLayout>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QStackedWidget>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QTime>
#include <QTimeEdit>
#include <QVBoxLayout>
#include <QWidget>
#include <QStyle>

#include <algorithm>
#include <string>

namespace {

QTableWidget* makeTable(const QStringList& headers) {
    auto* table = new QTableWidget(0, headers.size());
    table->setHorizontalHeaderLabels(headers);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setAlternatingRowColors(true);
    table->verticalHeader()->setVisible(false);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setShowGrid(false);
    table->setMinimumHeight(300);
    return table;
}

QWidget* pageHeading(const QString& title, const QString& subtitle) {
    auto* wrapper = new QWidget;
    auto* layout = new QVBoxLayout(wrapper);
    layout->setContentsMargins(0, 0, 0, 10);
    layout->setSpacing(5);
    auto* heading = new QLabel(title);
    heading->setObjectName("pageTitle");
    auto* supporting = new QLabel(subtitle);
    supporting->setObjectName("pageSubtitle");
    layout->addWidget(heading);
    layout->addWidget(supporting);
    return wrapper;
}

QPushButton* makeButton(const QString& text, bool primary = false) {
    auto* button = new QPushButton(text);
    button->setProperty("primary", primary);
    button->setMinimumHeight(40);
    return button;
}

void addCell(QTableWidget* table, int row, int column, const QString& text,
             const QVariant& value = QVariant()) {
    auto* item = new QTableWidgetItem(text);
    if (value.isValid()) {
        item->setData(Qt::UserRole, value);
    }
    table->setItem(row, column, item);
}

int selectedId(QTableWidget* table) {
    const int row = table->currentRow();
    if (row < 0 || table->item(row, 0) == nullptr) {
        return -1;
    }
    return table->item(row, 0)->data(Qt::UserRole).toInt();
}

QLabel* addStatistic(QGridLayout* layout, int column, const QString& title,
                     const QString& objectName, const QString& accent) {
    auto* card = new QFrame;
    card->setObjectName("statCard");
    card->setStyleSheet(QString("#statCard { border-top: 3px solid %1; }").arg(accent));
    auto* cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(20, 17, 20, 17);
    auto* value = new QLabel("0");
    value->setObjectName(objectName);
    value->setStyleSheet(QString("color:%1; font-size:30px; font-weight:700;").arg(accent));
    auto* caption = new QLabel(title);
    caption->setObjectName("statCaption");
    cardLayout->addWidget(value);
    cardLayout->addWidget(caption);
    layout->addWidget(card, 0, column);
    return value;
}

QString patientName(int id) {
    Patient* patient = findPatient(id);
    return patient == nullptr
        ? QString("Patient #%1").arg(id)
        : QString::fromStdString(patient->name);
}

QString doctorName(int id) {
    const int index = findDoctor(id);
    return index < 0
        ? QString("Doctor #%1").arg(id)
        : QString::fromStdString(doctors[index].name);
}

bool runForm(QDialog& dialog, QFormLayout& form, const QString& title) {
    dialog.setWindowTitle(title);
    dialog.setMinimumWidth(420);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Save |
                                         QDialogButtonBox::Cancel);
    QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    form.addRow(buttons);
    return dialog.exec() == QDialog::Accepted;
}

QString priorityLabel(int priority) {
    if (priority == 1) {
        return "Emergency";
    }
    if (priority == 2) {
        return "Urgent";
    }
    return "Normal";
}

}

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("CarePoint | Hospital Management");
    resize(1400, 880);
    setMinimumSize(1080, 700);
    setStyleSheet(R"(
        QWidget { font-family: "Segoe UI"; font-size: 13px; color: #23344d; }
        QMainWindow, QWidget#contentArea { background: #f3f7fb; }
        QWidget#sidebar { background: #102a43; }
        QLabel#brand { color: white; font-size: 21px; font-weight: 700; }
        QLabel#brandSub { color: #9fb3c8; font-size: 11px; }
        QPushButton#navButton {
            color: #c9d8e8; text-align: left; padding: 11px 15px;
            border: 0; border-radius: 8px; background: transparent;
        }
        QPushButton#navButton:hover { background: #1c3d5a; color: white; }
        QPushButton#navButton[active="true"] { background: #2a6f97; color: white; }
        QLabel#pageTitle { color: #102a43; font-size: 26px; font-weight: 700; }
        QLabel#pageSubtitle { color: #627d98; font-size: 13px; }
        QFrame#statCard, QFrame#surface {
            background: white; border: 1px solid #e2eaf2; border-radius: 12px;
        }
        QLabel#statCaption { color: #627d98; font-size: 12px; }
        QLineEdit, QSpinBox, QComboBox, QDateEdit, QTimeEdit {
            background: white; border: 1px solid #ccd8e3; border-radius: 7px;
            padding: 8px 10px; min-height: 20px;
        }
        QPushButton {
            color: #334e68; background: white; border: 1px solid #ccd8e3;
            border-radius: 8px; padding: 8px 15px; font-weight: 600;
        }
        QPushButton:hover { background: #edf5fa; }
        QPushButton[primary="true"] {
            color: white; background: #147d92; border-color: #147d92;
        }
        QPushButton[primary="true"]:hover { background: #0e6678; }
        QTableWidget {
            background: white; alternate-background-color: #f7fafc;
            border: 1px solid #e2eaf2; border-radius: 10px;
            selection-background-color: #d7eef4; selection-color: #102a43;
        }
        QHeaderView::section {
            background: #f3f7fb; color: #486581; border: 0;
            border-bottom: 1px solid #d9e2ec; padding: 10px;
            font-weight: 700;
        }
        QDialog { background: #f8fbfd; }
    )");

    auto* central = new QWidget;
    central->setObjectName("contentArea");
    auto* root = new QHBoxLayout(central);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    auto* sidebar = new QFrame;
    sidebar->setObjectName("sidebar");
    sidebar->setFixedWidth(235);
    auto* sidebarLayout = new QVBoxLayout(sidebar);
    sidebarLayout->setContentsMargins(16, 24, 16, 20);
    sidebarLayout->setSpacing(7);
    auto* brand = new QLabel("CarePoint");
    brand->setObjectName("brand");
    auto* brandSub = new QLabel("HOSPITAL MANAGEMENT");
    brandSub->setObjectName("brandSub");
    sidebarLayout->addWidget(brand);
    sidebarLayout->addWidget(brandSub);
    sidebarLayout->addSpacing(25);

    const QStringList navLabels = {
        "  ◈   Dashboard", "  ♙   Patients", "  ✚   Doctors",
        "  ▦   Appointments", "  ▤   Visit History"
    };
    for (int i = 0; i < navLabels.size(); ++i) {
        auto* button = new QPushButton(navLabels[i]);
        button->setObjectName("navButton");
        button->setProperty("active", i == 0);
        button->setMinimumHeight(46);
        sidebarLayout->addWidget(button);
        connect(button, &QPushButton::clicked, this, [this, i]() {
            navigateTo(i);
        });
    }
    sidebarLayout->addStretch();
    auto* footer = new QLabel("Patient-first care,\none record at a time.");
    footer->setStyleSheet("color:#9fb3c8; padding:8px; line-height:1.5;");
    sidebarLayout->addWidget(footer);

    pages = new QStackedWidget;
    pages->addWidget(createDashboard());
    pages->addWidget(createPatientsPage());
    pages->addWidget(createDoctorsPage());
    pages->addWidget(createAppointmentsPage());
    pages->addWidget(createVisitsPage());
    root->addWidget(sidebar);
    root->addWidget(pages, 1);
    setCentralWidget(central);
    refreshAll();
}

QWidget* MainWindow::createDashboard() {
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(32, 27, 32, 28);
    layout->setSpacing(18);
    layout->addWidget(pageHeading("Dashboard", "A live overview of your hospital records."));

    auto* stats = new QGridLayout;
    stats->setSpacing(14);
    addStatistic(stats, 0, "Total patients", "statPatientsValue", "#147d92");
    addStatistic(stats, 1, "Total doctors", "statDoctorsValue", "#3b6ea8");
    addStatistic(stats, 2, "Pending appointments", "statAppointmentsValue", "#7c5aa6");
    addStatistic(stats, 3, "Emergency appointments", "statEmergencyValue", "#c64f54");
    layout->addLayout(stats);

    auto* actions = new QHBoxLayout;
    auto* patientAction = makeButton("＋  Register patient", true);
    auto* appointmentAction = makeButton("＋  Schedule appointment");
    auto* visitAction = makeButton("＋  Record visit");
    actions->addWidget(patientAction);
    actions->addWidget(appointmentAction);
    actions->addWidget(visitAction);
    actions->addStretch();
    layout->addLayout(actions);
    connect(patientAction, &QPushButton::clicked, this, [this]() {
        navigateTo(1);
        addPatient();
    });
    connect(appointmentAction, &QPushButton::clicked, this, [this]() {
        navigateTo(3);
        scheduleAppointment();
    });
    connect(visitAction, &QPushButton::clicked, this, [this]() {
        navigateTo(4);
        addVisit();
    });

    auto* recentTitle = new QLabel("Recent appointments");
    recentTitle->setStyleSheet("font-size:17px;font-weight:700;color:#102a43;");
    layout->addWidget(recentTitle);
    auto* recentPanel = new QFrame;
    recentPanel->setObjectName("surface");
    auto* panelLayout = new QVBoxLayout(recentPanel);
    panelLayout->setContentsMargins(16, 14, 16, 14);
    dashboardAppointmentTable = makeTable({"ID", "Patient", "Doctor", "Date", "Time", "Priority"});
    dashboardAppointmentTable->setMinimumHeight(310);
    panelLayout->addWidget(dashboardAppointmentTable);
    layout->addWidget(recentPanel, 1);
    return page;
}

QWidget* MainWindow::createPatientsPage() {
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(32, 27, 32, 28);
    layout->setSpacing(15);
    layout->addWidget(pageHeading("Patients", "Register, search, update, and review patient records."));

    auto* toolbar = new QHBoxLayout;
    patientSearch = new QLineEdit;
    patientSearch->setPlaceholderText("Search by patient ID or name");
    patientSearch->setMaximumWidth(360);
    auto* search = makeButton("Search");
    auto* clear = makeButton("Clear");
    auto* add = makeButton("＋  Add patient", true);
    toolbar->addWidget(patientSearch);
    toolbar->addWidget(search);
    toolbar->addWidget(clear);
    toolbar->addStretch();
    toolbar->addWidget(add);
    layout->addLayout(toolbar);
    patientTable = makeTable({"Patient ID", "Name", "Age", "Gender", "Condition", "Contact"});
    layout->addWidget(patientTable, 1);

    auto* actions = new QHBoxLayout;
    auto* details = makeButton("View details");
    auto* history = makeButton("Visit history");
    auto* edit = makeButton("Edit patient");
    auto* remove = makeButton("Delete patient");
    actions->addWidget(details);
    actions->addWidget(history);
    actions->addWidget(edit);
    actions->addWidget(remove);
    actions->addStretch();
    layout->addLayout(actions);
    connect(search, &QPushButton::clicked, this, &MainWindow::refreshPatients);
    connect(patientSearch, &QLineEdit::returnPressed, this, &MainWindow::refreshPatients);
    connect(clear, &QPushButton::clicked, this, [this]() {
        patientSearch->clear();
        refreshPatients();
    });
    connect(add, &QPushButton::clicked, this, &MainWindow::addPatient);
    connect(details, &QPushButton::clicked, this, &MainWindow::showPatientDetails);
    connect(history, &QPushButton::clicked, this, [this]() {
        showVisitHistory(selectedId(patientTable));
    });
    connect(edit, &QPushButton::clicked, this, &MainWindow::editPatient);
    connect(remove, &QPushButton::clicked, this, &MainWindow::deletePatient);
    connect(patientTable, &QTableWidget::cellDoubleClicked, this, [this]() {
        showPatientDetails();
    });
    return page;
}

QWidget* MainWindow::createDoctorsPage() {
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(32, 27, 32, 28);
    layout->setSpacing(15);
    layout->addWidget(pageHeading("Doctors", "Manage the hospital's doctor directory."));

    auto* toolbar = new QHBoxLayout;
    doctorSearch = new QLineEdit;
    doctorSearch->setPlaceholderText("Search by doctor ID, name, or specialty");
    doctorSearch->setMaximumWidth(410);
    auto* search = makeButton("Search");
    auto* clear = makeButton("Clear");
    auto* add = makeButton("＋  Add doctor", true);
    toolbar->addWidget(doctorSearch);
    toolbar->addWidget(search);
    toolbar->addWidget(clear);
    toolbar->addStretch();
    toolbar->addWidget(add);
    layout->addLayout(toolbar);
    doctorTable = makeTable({"Doctor ID", "Name", "Specialization", "Contact", "Experience"});
    layout->addWidget(doctorTable, 1);

    auto* actions = new QHBoxLayout;
    auto* edit = makeButton("Edit doctor");
    auto* remove = makeButton("Delete doctor");
    actions->addWidget(edit);
    actions->addWidget(remove);
    actions->addStretch();
    layout->addLayout(actions);
    connect(search, &QPushButton::clicked, this, &MainWindow::refreshDoctors);
    connect(doctorSearch, &QLineEdit::returnPressed, this, &MainWindow::refreshDoctors);
    connect(clear, &QPushButton::clicked, this, [this]() {
        doctorSearch->clear();
        refreshDoctors();
    });
    connect(add, &QPushButton::clicked, this, &MainWindow::addDoctor);
    connect(edit, &QPushButton::clicked, this, &MainWindow::editDoctor);
    connect(remove, &QPushButton::clicked, this, &MainWindow::deleteDoctor);
    return page;
}

QWidget* MainWindow::createAppointmentsPage() {
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(32, 27, 32, 28);
    layout->setSpacing(15);
    layout->addWidget(pageHeading("Appointments", "Emergency and urgent cases are served before the normal FIFO queue."));

    auto* toolbar = new QHBoxLayout;
    auto* schedule = makeButton("＋  Schedule appointment", true);
    auto* process = makeButton("Process next appointment");
    toolbar->addWidget(schedule);
    toolbar->addWidget(process);
    toolbar->addStretch();
    layout->addLayout(toolbar);
    appointmentTable = makeTable({"ID", "Patient", "Doctor", "Date", "Time", "Reason", "Priority"});
    layout->addWidget(appointmentTable, 1);
    connect(schedule, &QPushButton::clicked, this, &MainWindow::scheduleAppointment);
    connect(process, &QPushButton::clicked, this, &MainWindow::processNextAppointment);
    return page;
}

QWidget* MainWindow::createVisitsPage() {
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(32, 27, 32, 28);
    layout->setSpacing(15);
    layout->addWidget(pageHeading("Visit history", "Review and record clinical visits linked to a patient."));

    auto* toolbar = new QHBoxLayout;
    visitSearch = new QLineEdit;
    visitSearch->setPlaceholderText("Filter by patient ID or name");
    visitSearch->setMaximumWidth(360);
    auto* search = makeButton("Search");
    auto* clear = makeButton("Clear");
    auto* add = makeButton("＋  Record visit", true);
    toolbar->addWidget(visitSearch);
    toolbar->addWidget(search);
    toolbar->addWidget(clear);
    toolbar->addStretch();
    toolbar->addWidget(add);
    layout->addLayout(toolbar);
    visitTable = makeTable({"Patient ID", "Patient", "Visit date", "Description"});
    layout->addWidget(visitTable, 1);
    connect(search, &QPushButton::clicked, this, &MainWindow::refreshVisits);
    connect(visitSearch, &QLineEdit::returnPressed, this, &MainWindow::refreshVisits);
    connect(clear, &QPushButton::clicked, this, [this]() {
        visitSearch->clear();
        refreshVisits();
    });
    connect(add, &QPushButton::clicked, this, &MainWindow::addVisit);
    return page;
}

void MainWindow::navigateTo(int page) {
    pages->setCurrentIndex(page);
    for (QPushButton* button : findChildren<QPushButton*>("navButton")) {
        const int index = findChildren<QPushButton*>("navButton").indexOf(button);
        button->setProperty("active", index == page);
        button->style()->unpolish(button);
        button->style()->polish(button);
    }
    refreshAll();
}

void MainWindow::refreshAll() {
    refreshDashboard();
    refreshPatients();
    refreshDoctors();
    refreshAppointments();
    refreshVisits();
}

void MainWindow::refreshDashboard() {
    const std::vector<Patient> patientRecords = RecordService::patients();
    const std::vector<Doctor> doctorRecords = RecordService::doctorsList();
    const std::vector<Appointment> pending = RecordService::appointments();
    const int emergencies = static_cast<int>(std::count_if(
        pending.begin(), pending.end(),
        [](const Appointment& appointment) { return appointment.priority == 1; }));
    findChild<QLabel*>("statPatientsValue")->setText(QString::number(patientRecords.size()));
    findChild<QLabel*>("statDoctorsValue")->setText(QString::number(doctorRecords.size()));
    findChild<QLabel*>("statAppointmentsValue")->setText(QString::number(pending.size()));
    findChild<QLabel*>("statEmergencyValue")->setText(QString::number(emergencies));

    dashboardAppointmentTable->setRowCount(0);
    std::vector<Appointment> recent = pending;
    std::reverse(recent.begin(), recent.end());
    if (recent.size() > 8) {
        recent.resize(8);
    }
    for (const Appointment& appointment : recent) {
        const int row = dashboardAppointmentTable->rowCount();
        dashboardAppointmentTable->insertRow(row);
        addCell(dashboardAppointmentTable, row, 0,
                QString::number(appointment.id), appointment.id);
        addCell(dashboardAppointmentTable, row, 1, patientName(appointment.patientId));
        addCell(dashboardAppointmentTable, row, 2, doctorName(appointment.doctorId));
        addCell(dashboardAppointmentTable, row, 3,
                QString::fromStdString(appointment.date));
        addCell(dashboardAppointmentTable, row, 4,
                QString::fromStdString(appointment.time));
        addCell(dashboardAppointmentTable, row, 5,
                priorityLabel(appointment.priority));
    }
}

void MainWindow::refreshPatients() {
    if (patientTable == nullptr) {
        return;
    }
    patientTable->setRowCount(0);
    const QString filter = patientSearch == nullptr
        ? QString() : patientSearch->text().trimmed().toCaseFolded();
    for (const Patient& patient : RecordService::patients()) {
        const QString id = QString::number(patient.id);
        const QString name = QString::fromStdString(patient.name);
        if (!filter.isEmpty() && !id.contains(filter) &&
            !name.toCaseFolded().contains(filter)) {
            continue;
        }
        const int row = patientTable->rowCount();
        patientTable->insertRow(row);
        addCell(patientTable, row, 0, id, patient.id);
        addCell(patientTable, row, 1, name);
        addCell(patientTable, row, 2, QString::number(patient.age));
        addCell(patientTable, row, 3, QString::fromStdString(patient.gender));
        addCell(patientTable, row, 4, QString::fromStdString(patient.disease));
        addCell(patientTable, row, 5, QString::fromStdString(patient.contact));
    }
}

void MainWindow::refreshDoctors() {
    if (doctorTable == nullptr) {
        return;
    }
    doctorTable->setRowCount(0);
    const QString filter = doctorSearch == nullptr
        ? QString() : doctorSearch->text().trimmed().toCaseFolded();
    for (const Doctor& doctor : RecordService::doctorsList()) {
        const QString id = QString::number(doctor.id);
        const QString name = QString::fromStdString(doctor.name);
        const QString specialization = QString::fromStdString(doctor.specialization);
        if (!filter.isEmpty() && !id.contains(filter) &&
            !name.toCaseFolded().contains(filter) &&
            !specialization.toCaseFolded().contains(filter)) {
            continue;
        }
        const int row = doctorTable->rowCount();
        doctorTable->insertRow(row);
        addCell(doctorTable, row, 0, id, doctor.id);
        addCell(doctorTable, row, 1, name);
        addCell(doctorTable, row, 2, specialization);
        addCell(doctorTable, row, 3, QString::fromStdString(doctor.contact));
        addCell(doctorTable, row, 4, QString("%1 years").arg(doctor.experience));
    }
}

void MainWindow::refreshAppointments() {
    if (appointmentTable == nullptr) {
        return;
    }
    appointmentTable->setRowCount(0);
    const std::vector<Appointment> pending = RecordService::appointments();
    for (const Appointment& appointment : pending) {
        const int row = appointmentTable->rowCount();
        appointmentTable->insertRow(row);
        addCell(appointmentTable, row, 0, QString::number(appointment.id), appointment.id);
        addCell(appointmentTable, row, 1, patientName(appointment.patientId));
        addCell(appointmentTable, row, 2, doctorName(appointment.doctorId));
        addCell(appointmentTable, row, 3, QString::fromStdString(appointment.date));
        addCell(appointmentTable, row, 4, QString::fromStdString(appointment.time));
        addCell(appointmentTable, row, 5, QString::fromStdString(appointment.reason));
        addCell(appointmentTable, row, 6, priorityLabel(appointment.priority));
        const QColor tone = appointment.priority == 1
            ? QColor("#fff0f0")
            : appointment.priority == 2 ? QColor("#fff7e6") : QColor("#edf7f5");
        appointmentTable->item(row, 6)->setBackground(tone);
    }
}

void MainWindow::refreshVisits() {
    if (visitTable == nullptr) {
        return;
    }
    visitTable->setRowCount(0);
    const QString filter = visitSearch == nullptr
        ? QString() : visitSearch->text().trimmed().toCaseFolded();
    for (const Visit& visit : RecordService::visits()) {
        const QString id = QString::number(visit.patientID);
        const QString name = patientName(visit.patientID);
        if (!filter.isEmpty() && !id.contains(filter) &&
            !name.toCaseFolded().contains(filter)) {
            continue;
        }
        const int row = visitTable->rowCount();
        visitTable->insertRow(row);
        addCell(visitTable, row, 0, id, visit.patientID);
        addCell(visitTable, row, 1, name);
        addCell(visitTable, row, 2, QString::fromStdString(visit.visitDate));
        addCell(visitTable, row, 3, QString::fromStdString(visit.description));
    }
}

void MainWindow::addPatient() {
    QDialog dialog(this);
    QFormLayout form(&dialog);
    QSpinBox id;
    id.setRange(1, 2147483647);
    QLineEdit name, gender, disease, contact;
    QSpinBox age;
    age.setRange(1, 130);
    form.addRow("Patient ID", &id);
    form.addRow("Full name", &name);
    form.addRow("Age", &age);
    form.addRow("Gender", &gender);
    form.addRow("Condition", &disease);
    form.addRow("Contact", &contact);
    if (!runForm(dialog, form, "Register patient")) {
        return;
    }
    Patient patient{id.value(), name.text().trimmed().toStdString(), age.value(),
                    gender.text().trimmed().toStdString(),
                    disease.text().trimmed().toStdString(),
                    contact.text().trimmed().toStdString(), nullptr};
    std::string error;
    if (!RecordService::addPatient(patient, error)) {
        QMessageBox::warning(this, "Unable to register patient",
                             QString::fromStdString(error));
        return;
    }
    refreshAll();
    QMessageBox::information(this, "Patient registered",
                             "The patient record was saved successfully.");
}

void MainWindow::editPatient() {
    const int id = selectedId(patientTable);
    Patient* existing = findPatient(id);
    if (existing == nullptr) {
        QMessageBox::information(this, "Select a patient", "Choose a patient record first.");
        return;
    }
    QDialog dialog(this);
    QFormLayout form(&dialog);
    QLineEdit name(QString::fromStdString(existing->name));
    QSpinBox age;
    age.setRange(1, 130);
    age.setValue(existing->age);
    QLineEdit gender(QString::fromStdString(existing->gender));
    QLineEdit disease(QString::fromStdString(existing->disease));
    QLineEdit contact(QString::fromStdString(existing->contact));
    form.addRow("Patient ID", new QLabel(QString::number(id)));
    form.addRow("Full name", &name);
    form.addRow("Age", &age);
    form.addRow("Gender", &gender);
    form.addRow("Condition", &disease);
    form.addRow("Contact", &contact);
    if (!runForm(dialog, form, "Edit patient")) {
        return;
    }
    Patient updated{id, name.text().trimmed().toStdString(), age.value(),
                    gender.text().trimmed().toStdString(),
                    disease.text().trimmed().toStdString(),
                    contact.text().trimmed().toStdString(), nullptr};
    std::string error;
    if (!RecordService::updatePatient(id, updated, error)) {
        QMessageBox::warning(this, "Unable to update patient",
                             QString::fromStdString(error));
        return;
    }
    refreshAll();
    QMessageBox::information(this, "Patient updated", "The patient record was updated.");
}

void MainWindow::deletePatient() {
    const int id = selectedId(patientTable);
    if (id < 0) {
        QMessageBox::information(this, "Select a patient", "Choose a patient record first.");
        return;
    }
    const auto answer = QMessageBox::question(
        this, "Delete patient",
        QString("Delete patient #%1 and all of their visit history?").arg(id),
        QMessageBox::Yes | QMessageBox::Cancel, QMessageBox::Cancel);
    if (answer != QMessageBox::Yes) {
        return;
    }
    std::string error;
    if (!RecordService::deletePatient(id, error)) {
        QMessageBox::warning(this, "Unable to delete patient",
                             QString::fromStdString(error));
        return;
    }
    refreshAll();
    QMessageBox::information(this, "Patient deleted", "The patient record was deleted.");
}

void MainWindow::showPatientDetails() {
    const int id = selectedId(patientTable);
    Patient* patient = findPatient(id);
    if (patient == nullptr) {
        QMessageBox::information(this, "Select a patient", "Choose a patient record first.");
        return;
    }
    QString details = QString(
        "<h2>%1</h2><p><b>Patient ID:</b> %2</p><p><b>Age:</b> %3</p>"
        "<p><b>Gender:</b> %4</p><p><b>Condition:</b> %5</p>"
        "<p><b>Contact:</b> %6</p>")
        .arg(QString::fromStdString(patient->name))
        .arg(patient->id)
        .arg(patient->age)
        .arg(QString::fromStdString(patient->gender).toHtmlEscaped())
        .arg(QString::fromStdString(patient->disease).toHtmlEscaped())
        .arg(QString::fromStdString(patient->contact).toHtmlEscaped());
    QMessageBox::information(this, "Patient details", details);
}

void MainWindow::showVisitHistory(int patientId) {
    if (patientId < 0 || findPatient(patientId) == nullptr) {
        QMessageBox::information(this, "Select a patient", "Choose a patient record first.");
        return;
    }
    navigateTo(4);
    visitSearch->setText(QString::number(patientId));
    refreshVisits();
}

void MainWindow::addDoctor() {
    QDialog dialog(this);
    QFormLayout form(&dialog);
    QSpinBox id, experience;
    id.setRange(1, 2147483647);
    experience.setRange(0, 100);
    QLineEdit name, specialty, contact;
    form.addRow("Doctor ID", &id);
    form.addRow("Full name", &name);
    form.addRow("Specialization", &specialty);
    form.addRow("Contact", &contact);
    form.addRow("Experience (years)", &experience);
    if (!runForm(dialog, form, "Add doctor")) {
        return;
    }
    Doctor doctor{id.value(), name.text().trimmed().toStdString(),
                  specialty.text().trimmed().toStdString(),
                  contact.text().trimmed().toStdString(), experience.value()};
    std::string error;
    if (!RecordService::addDoctor(doctor, error)) {
        QMessageBox::warning(this, "Unable to add doctor",
                             QString::fromStdString(error));
        return;
    }
    refreshAll();
    QMessageBox::information(this, "Doctor added", "The doctor record was saved successfully.");
}

void MainWindow::editDoctor() {
    const int id = selectedId(doctorTable);
    const int index = findDoctor(id);
    if (index < 0) {
        QMessageBox::information(this, "Select a doctor", "Choose a doctor record first.");
        return;
    }
    const Doctor existing = doctors[index];
    QDialog dialog(this);
    QFormLayout form(&dialog);
    QLineEdit name(QString::fromStdString(existing.name));
    QLineEdit specialty(QString::fromStdString(existing.specialization));
    QLineEdit contact(QString::fromStdString(existing.contact));
    QSpinBox experience;
    experience.setRange(0, 100);
    experience.setValue(existing.experience);
    form.addRow("Doctor ID", new QLabel(QString::number(id)));
    form.addRow("Full name", &name);
    form.addRow("Specialization", &specialty);
    form.addRow("Contact", &contact);
    form.addRow("Experience (years)", &experience);
    if (!runForm(dialog, form, "Edit doctor")) {
        return;
    }
    Doctor updated{id, name.text().trimmed().toStdString(),
                   specialty.text().trimmed().toStdString(),
                   contact.text().trimmed().toStdString(), experience.value()};
    std::string error;
    if (!RecordService::updateDoctor(id, updated, error)) {
        QMessageBox::warning(this, "Unable to update doctor",
                             QString::fromStdString(error));
        return;
    }
    refreshAll();
    QMessageBox::information(this, "Doctor updated", "The doctor record was updated.");
}

void MainWindow::deleteDoctor() {
    const int id = selectedId(doctorTable);
    if (id < 0) {
        QMessageBox::information(this, "Select a doctor", "Choose a doctor record first.");
        return;
    }
    if (QMessageBox::question(
            this, "Delete doctor",
            QString("Delete doctor #%1 from the directory?").arg(id),
            QMessageBox::Yes | QMessageBox::Cancel, QMessageBox::Cancel) != QMessageBox::Yes) {
        return;
    }
    std::string error;
    if (!RecordService::deleteDoctor(id, error)) {
        QMessageBox::warning(this, "Unable to delete doctor",
                             QString::fromStdString(error));
        return;
    }
    refreshAll();
    QMessageBox::information(this, "Doctor deleted", "The doctor record was deleted.");
}

void MainWindow::scheduleAppointment() {
    const std::vector<Patient> patientRecords = RecordService::patients();
    const std::vector<Doctor> doctorRecords = RecordService::doctorsList();
    if (patientRecords.empty() || doctorRecords.empty()) {
        QMessageBox::warning(this, "Records required",
                             "Add at least one patient and one doctor before scheduling.");
        return;
    }

    QDialog dialog(this);
    QFormLayout form(&dialog);
    QComboBox patient, doctor, priority;
    for (const Patient& item : patientRecords) {
        patient.addItem(QString("%1  —  %2").arg(item.id).arg(
            QString::fromStdString(item.name)), item.id);
    }
    for (const Doctor& item : doctorRecords) {
        doctor.addItem(QString("%1  —  %2 · %3").arg(item.id).arg(
            QString::fromStdString(item.name),
            QString::fromStdString(item.specialization)), item.id);
    }
    QDateEdit date;
    date.setCalendarPopup(true);
    date.setDate(QDate::currentDate());
    QTimeEdit time;
    time.setTime(QTime::currentTime());
    QLineEdit reason;
    priority.addItem("Emergency", 1);
    priority.addItem("Urgent", 2);
    priority.addItem("Normal", 3);
    form.addRow("Patient", &patient);
    form.addRow("Doctor", &doctor);
    form.addRow("Date", &date);
    form.addRow("Time", &time);
    form.addRow("Reason", &reason);
    form.addRow("Priority", &priority);
    if (!runForm(dialog, form, "Schedule appointment")) {
        return;
    }
    Appointment draft{};
    draft.patientId = patient.currentData().toInt();
    draft.doctorId = doctor.currentData().toInt();
    draft.date = date.date().toString("yyyy-MM-dd").toStdString();
    draft.time = time.time().toString("HH:mm").toStdString();
    draft.reason = reason.text().trimmed().toStdString();
    draft.priority = priority.currentData().toInt();
    if (draft.reason.empty()) {
        QMessageBox::warning(this, "Reason required", "Enter a reason for the appointment.");
        return;
    }

    Appointment created{};
    std::string error;
    if (!RecordService::scheduleAppointment(draft, created, error)) {
        QMessageBox::warning(this, "Unable to schedule appointment",
                             QString::fromStdString(error));
        return;
    }
    refreshAll();
    QMessageBox::information(
        this, "Appointment scheduled",
        QString("Appointment #%1 was added to the %2 queue.")
            .arg(created.id).arg(priorityLabel(created.priority).toLower()));
}

void MainWindow::processNextAppointment() {
    if (RecordService::appointments().empty()) {
        QMessageBox::information(this, "No pending appointments",
                                 "There are no appointments waiting to be processed.");
        return;
    }
    if (QMessageBox::question(
            this, "Process next appointment",
            "Process the highest-priority waiting appointment?",
            QMessageBox::Yes | QMessageBox::Cancel, QMessageBox::Yes) != QMessageBox::Yes) {
        return;
    }
    Appointment processed{};
    if (!RecordService::processNextAppointment(processed)) {
        QMessageBox::warning(this, "Unable to process appointment",
                             "The appointment queue is empty.");
        return;
    }
    refreshAll();
    QMessageBox::information(
        this, "Appointment processed",
        QString("Appointment #%1 for %2 has been processed.")
            .arg(processed.id).arg(patientName(processed.patientId)));
}

void MainWindow::addVisit() {
    const std::vector<Patient> patientRecords = RecordService::patients();
    if (patientRecords.empty()) {
        QMessageBox::warning(this, "Patient required",
                             "Register a patient before recording a visit.");
        return;
    }
    QDialog dialog(this);
    QFormLayout form(&dialog);
    QComboBox patient;
    for (const Patient& item : patientRecords) {
        patient.addItem(QString("%1  —  %2").arg(item.id).arg(
            QString::fromStdString(item.name)), item.id);
    }
    QDateEdit date;
    date.setCalendarPopup(true);
    date.setDate(QDate::currentDate());
    QLineEdit description;
    form.addRow("Patient", &patient);
    form.addRow("Visit date", &date);
    form.addRow("Description", &description);
    if (!runForm(dialog, form, "Record visit")) {
        return;
    }
    std::string error;
    if (!RecordService::addVisit(
            patient.currentData().toInt(),
            date.date().toString("yyyy-MM-dd").toStdString(),
            description.text().trimmed().toStdString(), error)) {
        QMessageBox::warning(this, "Unable to record visit",
                             QString::fromStdString(error));
        return;
    }
    refreshAll();
    QMessageBox::information(this, "Visit recorded",
                             "The visit has been added to the patient's history.");
}
