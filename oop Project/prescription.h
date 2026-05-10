#ifndef PRESCRIPTION_H
#define PRESCRIPTION_H

#include <iostream>
using namespace std;

class Prescription {
private:
    int id;
    int appointmentId;
    int patientId;
    int doctorId;
    char date[15];
    char medicines[500];
    char notes[300];

public:
    Prescription();

    void setData(int prid, int aid, int pid, int did, const char pdate[],
        const char pmedicines[], const char pnotes[]);

    int getId();
    int getAppointmentId();
    int getPatientId();
    int getDoctorId();
    char* getDate();
    char* getMedicines();
    char* getNotes();

    void display();
};

#endif
