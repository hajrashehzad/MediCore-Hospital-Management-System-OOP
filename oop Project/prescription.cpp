#include "prescription.h"
#include <iostream>
using namespace std;

void copytextPr(char dest[], const char src[], int maxSize) {
    int i = 0;

    while (src[i] != '\0' && i < maxSize - 1) {
        dest[i] = src[i];
        i++;
    }

    dest[i] = '\0';
}

Prescription::Prescription() {
    id = 0;
    appointmentId = 0;
    patientId = 0;
    doctorId = 0;

    date[0] = '\0';
    medicines[0] = '\0';
    notes[0] = '\0';
}

void Prescription::setData(int prid, int aid, int pid, int did, const char pdate[],
    const char pmedicines[], const char pnotes[]) {
    id = prid;
    appointmentId = aid;
    patientId = pid;
    doctorId = did;

    copytextPr(date, pdate, 15);
    copytextPr(medicines, pmedicines, 500);
    copytextPr(notes, pnotes, 300);
}

int Prescription::getId() {
    return id;
}

int Prescription::getAppointmentId() {
    return appointmentId;
}

int Prescription::getPatientId() {
    return patientId;
}

int Prescription::getDoctorId() {
    return doctorId;
}

char* Prescription::getDate() {
    return date;
}

char* Prescription::getMedicines() {
    return medicines;
}

char* Prescription::getNotes() {
    return notes;
}

void Prescription::display() {
    cout << id << " , Appointment ID: " << appointmentId
        << " , Patient ID: " << patientId
        << " , Doctor ID: " << doctorId
        << " , " << date
        << " , Medicines: " << medicines
        << " , Notes: " << notes << endl;
}