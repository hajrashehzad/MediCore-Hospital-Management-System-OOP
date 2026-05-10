#include "Bill.h"
#include <iostream>
using namespace std;

void copytextB(char dest[], const char src[], int maxSize) {
    int i = 0;

    while (src[i] != '\0' && i < maxSize - 1) {
        dest[i] = src[i];
        i++;
    }

    dest[i] = '\0';
}

Bill::Bill() {
    id = 0;
    patientId = 0;
    appointmentId = 0;
    amount = 0;

    status[0] = '\0';
    date[0] = '\0';
}

void Bill::setData(int bid, int pid, int aid, float bamount,
    const char bstatus[], const char bdate[]) {
    id = bid;
    patientId = pid;
    appointmentId = aid;
    amount = bamount;

    copytextB(status, bstatus, 20);
    copytextB(date, bdate, 15);
}

int Bill::getId() {
    return id;
}

int Bill::getPatientId() {
    return patientId;
}

int Bill::getAppointmentId() {
    return appointmentId;
}

float Bill::getAmount() {
    return amount;
}

char* Bill::getStatus() {
    return status;
}

char* Bill::getDate() {
    return date;
}

void Bill::setStatus(const char newStatus[]) {
    copytextB(status, newStatus, 20);
}

void Bill::display() {
    cout << id << " , Patient ID: " << patientId
        << " , Appointment ID: " << appointmentId

        << " , Amount: PKR " << amount
        << " , " << status
        << " , " << date << endl;
}