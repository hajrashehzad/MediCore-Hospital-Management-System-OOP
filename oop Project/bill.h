#ifndef BILL_H
#define BILL_H

#include <iostream>
using namespace std;

class Bill {
private:
    int id;
    int patientId;
    int appointmentId;
    float amount;
    char status[20];
    char date[15];

public:
    Bill();

    void setData(int bid, int pid, int aid, float bamount,
        const char bstatus[], const char bdate[]);

    int getId();
    int getPatientId();
    int getAppointmentId();

    float getAmount();
    char* getStatus();
    char* getDate();

    void setStatus(const char newStatus[]);

    void display();
};

#endif