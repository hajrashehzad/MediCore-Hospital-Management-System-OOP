#include"appointment.h"
#include<iostream>
using namespace std;

void copytextAp(char dest[], const char src[], int maxSize) {
    int i = 0;

    while (src[i] != '\0' && i < maxSize - 1) {
        dest[i] = src[i];
        i++;
    }

    dest[i] = '\0';
}

Appointment::Appointment()
{
    id = 0;
    patientId = 0;
    doctorId = 0;
    date[0] = '/0';
    timeSlot[0]='/0';
    status[0]='/0';
}

void Appointment::setData(int aid, int pid, int did, const char adate[],
    const char atimeSlot[], const char astatus[])
{
    id = aid;
    patientId = pid;
    doctorId = did;

    copytextAp(date, adate, 15);
    copytextAp(timeSlot, atimeSlot, 10);
    copytextAp(status, astatus, 20);

}

int Appointment::getId() 
{
    return id;
}

int Appointment::getPatientId() {
    return patientId;
}

int Appointment:: getDoctorId() {
    return doctorId;
}

char* Appointment::getDate() {
    return date;
}

char* Appointment::getTimeSlot()
{
    return timeSlot;
}

char* Appointment::getStatus() {
    return status;
}

void Appointment::setStatus(const char newStatus[]) {
    copytextAp(status, newStatus, 20);
}

void Appointment::display() {
    cout << id << " , patient ID: " << patientId
        << " , Doctor id : " << doctorId
        << " ," << date
        << " , " << timeSlot

        << " , " << status << endl;
}

bool Appointment::operator==(Appointment& other) {
    return id == other.getId();
}