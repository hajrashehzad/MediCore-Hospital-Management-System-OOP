#include "FileHandler.h"
#include "HospitalException.h"
#include <fstream>
#include <iostream>
using namespace std;

int FileHandler::loadPatients(Patient patients[]) {
    ifstream file("patients.txt");

    if (!file) {
        throw FileNotFoundException("patients.txt not found.");
    }

    int count = 0;
    int id;

    char name[50];
    int age;
    char gender[10];
    char contact[20];
    char password[30];
    float balance;

    while (file >> id) {
        file.ignore();

        file.getline(name, 50, ',');
        file >> age;
        file.ignore();

        file.getline(gender, 10, ',');
        file.getline(contact, 20, ',');
        file.getline(password, 30, ',');

        file >> balance;
        file.ignore();

        patients[count].setData(id, name, age, gender, contact, password, balance);
        count++;
    }

    file.close();
    return count;
}

void FileHandler::savePatients(Patient patients[], int count) {
    ofstream file("patients.txt");

    if (!file) {
        throw FileNotFoundException("patients.txt could not be opened for saving.");
    }

    for (int i = 0; i < count; i++) {
        file << patients[i].getId() << ","
            << patients[i].getName() << ","
            << patients[i].getAge() << ","
            << patients[i].getGender() << ","
            << patients[i].getContact() << ","
            << patients[i].getPassword() << ","
            << patients[i].getBalance() << endl;
    }

    file.close();
}

///////////////////////////////////////////////////////////////

int FileHandler::loadDoctors(Doctor doctors[]) {
    ifstream file("doctors.txt");

    if (!file) {
        throw FileNotFoundException("doctors.txt not found.");
    }

    int count = 0;

    int id;
    char name[50];
    char specialization[50];
    char contact[20];
    char password[30];
    float fee;

    while (file >> id) {
        file.ignore();

        file.getline(name, 50, ',');
        file.getline(specialization, 50, ',');
        file.getline(contact, 20, ',');
        file.getline(password, 30, ',');

        file >> fee;
        file.ignore();

        doctors[count].setData(id, name, specialization, contact, password, fee);
        count++;
    }
    file.close();
    return count;
}

void FileHandler::saveDoctors(Doctor doctors[], int count) {
    ofstream file("doctors.txt");

    if (!file) {
        throw FileNotFoundException("doctors.txt could not be opened for saving.");
    }

    for (int i = 0; i < count; i++) {
        file << doctors[i].getId() << ","
            << doctors[i].getName() << ","
            << doctors[i].getSpecialization() << ","
            << doctors[i].getContact() << ","
            << doctors[i].getPassword() << ","
            << doctors[i].getFee() << endl;
    }

    file.close();
}

int FileHandler::loadAppointments(Appointment appointments[]) {
    ifstream file("appointment.txt");

    if (!file) {
        throw FileNotFoundException("appointment.txt not found.");
    }

    int count = 0;

    int id;
    int patientId;
    int doctorId;
    char date[15];
    char timeSlot[10];
    char status[20];

    while (file >> id) {
        file.ignore();

        file >> patientId;
        file.ignore();

        file >> doctorId;
        file.ignore();

        file.getline(date, 15, ',');
        file.getline(timeSlot, 10, ',');

        file.getline(status, 20);

        appointments[count].setData(id, patientId, doctorId, date, timeSlot, status);
        count++;
    }

    file.close();
    return count;
}

void FileHandler::saveAppointments(Appointment appointments[], int count) {
    ofstream file("appointment.txt");

    if (!file) {
        throw FileNotFoundException("appointment.txt could not be opened for saving.");
    }

    for (int i = 0; i < count; i++) {
        file << appointments[i].getId() << ","
            << appointments[i].getPatientId() << ","
            << appointments[i].getDoctorId() << ","
            << appointments[i].getDate() << ","

            << appointments[i].getTimeSlot() << ","
            << appointments[i].getStatus() << endl;
    }

    file.close();
}

int FileHandler::loadBills(Bill bills[]) {
    ifstream file("bills.txt");

    if (!file) {
        throw FileNotFoundException("bills.txt not found.");
    }

    int count = 0;

    int id;
    int patientId;
    int appointmentId;
    float amount;
    char status[20];
    char date[15];

    while (file >> id) {
        file.ignore();

        file >> patientId;
        file.ignore();

        file >> appointmentId;
        file.ignore();

        file >> amount;
        file.ignore();

        file.getline(status, 20, ',');
        file.getline(date, 15);

        bills[count].setData(id, patientId, appointmentId, amount, status, date);
        count++;
    }

    file.close();
    return count;
}

void FileHandler::saveBills(Bill bills[], int count) {
    ofstream file("bills.txt");

    if (!file) {
        throw FileNotFoundException("bills.txt could not be opened for saving.");
    }

    for (int i = 0; i < count; i++) {
        file << bills[i].getId() << ","
            << bills[i].getPatientId() << ","
            << bills[i].getAppointmentId() << ","
            << bills[i].getAmount() << ","
            << bills[i].getStatus() << ","
            << bills[i].getDate() << endl;
    }

    file.close();
}

int FileHandler::loadPrescriptions(Prescription prescriptions[]) {
    ifstream file("prescriptions.txt");
    if (!file) {
        throw FileNotFoundException("prescriptions.txt not found.");
    }

    int count = 0;

    int id;
    int appointmentId;
    int patientId;
    int doctorId;
    char date[15];
    char medicines[500];
    char notes[300];

    while (file >> id) {
        file.ignore();

        file >> appointmentId;
        file.ignore();

        file >> patientId;
        file.ignore();

        file >> doctorId;
        file.ignore();

        file.getline(date, 15, ',');
        file.getline(medicines, 500, ',');
        file.getline(notes, 300);

        prescriptions[count].setData(id, appointmentId, patientId, doctorId,
            date, medicines, notes);
        count++;
    }

    file.close();
    return count;
}

void FileHandler::savePrescriptions(Prescription prescriptions[], int count) {
    ofstream file("prescriptions.txt");

    if (!file) {
        throw FileNotFoundException("prescriptions.txt could not be opened for saving.");
    }

    for (int i = 0; i < count; i++) {
        file << prescriptions[i].getId() << ","
            << prescriptions[i].getAppointmentId() << ","
            << prescriptions[i].getPatientId() << ","
            << prescriptions[i].getDoctorId() << ","
            << prescriptions[i].getDate() << ","
            << prescriptions[i].getMedicines() << ","
            << prescriptions[i].getNotes() << endl;
    }

    file.close();
}

int FileHandler::loadAdmins(Admin admins[]) {
    ifstream file("admin.txt");

   

    if (!file) {
        throw FileNotFoundException("admin.txt not found.");
    }

    int count = 0;

    int id;
    char name[50];
    char password[30];

    while (file >> id) {
        file.ignore();

        file.getline(name, 50, ',');
        file.getline(password, 30);

        admins[count].setData(id, name, password);
        count++;
    }

    file.close();
    return count;
}

void FileHandler::saveAdmins(Admin admins[], int count) {
    ofstream file("admin.txt");

    if (!file) {
        throw FileNotFoundException("admin.txt could not be opened for saving.");
    }

    for (int i = 0; i < count; i++) {
        file << admins[i].getId() << ","
            << admins[i].getName() << ","
            << admins[i].getPassword() << endl;
    }

    file.close();
}

void FileHandler::appendDischargedPatient(Patient p) {
    ofstream file("discharged.txt", ios::app);

    if (!file) {
        cout << "Error opening discharged.txt." << endl;
        return;
    }

    file << p.getId() << ","
        << p.getName() << ","
        << p.getAge() << ","
        << p.getGender() << ","
        << p.getContact() << ","
        << p.getPassword() << ","
        << p.getBalance() << endl;

    file.close();
}

int FileHandler::loadDischargedPatients(Patient patients[]) {
    ifstream file("discharged.txt");

    if (!file) {
        throw FileNotFoundException("discharged.txt not found.");
    }

    int count = 0;

    int id;
    char name[50];
    int age;
    char gender[10];
    char contact[20];
    char password[30];
    float balance;

    while (file >> id) {
        file.ignore();

        file.getline(name, 50, ',');
        file >> age;
        file.ignore();

        file.getline(gender, 10, ',');
        file.getline(contact, 20, ',');
        file.getline(password, 30, ',');

        file >> balance;
        file.ignore();

        patients[count].setData(id, name, age, gender, contact, password, balance);
        count++;
    }

    file.close();
    return count;
}

void FileHandler::writeSecurityLog(const char role[], int enteredId, const char result[]) {
    ofstream file("securitylog.txt", ios::app);

    if (!file) {
        cout << "Error opening securitylog.txt." << endl;
        return;
    }

    file << role << ","
        << enteredId << ","
        << result << endl;

    file.close();
}