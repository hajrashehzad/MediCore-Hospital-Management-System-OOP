#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include <iostream>
using namespace std;

class Appointment {
private:
    int id;
    int patientId;
    int doctorId;
    char date[15];
    char timeSlot[10];
    char status[20];

public:
    Appointment();

    void setData(int aid, int pid, int did, const char adate[],
        const char atimeSlot[], const char astatus[]);

    int getId();
    int getPatientId();
    int getDoctorId();
    char* getDate();
    char* getTimeSlot();
    char* getStatus();

    void setStatus(const char newStatus[]);

    bool operator==(Appointment& other);

    void display();
};

#endif
