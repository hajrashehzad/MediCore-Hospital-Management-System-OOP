#ifndef PATIENT_H
#define PATIENT_H
#include <iostream>
#include "Person.h"
using namespace std;

class Patient:public Person {
private:
    int age;
    char gender[10];
    float balance;

public:
    Patient();

    void setData(int pid, const char pname[], int page, const char pgender[],
        const char pcontact[], const char ppassword[], float pbalance);

    float getBalance();
    int getAge();
    char* getGender();
    

    void addBalance(float amount);
    bool deductBalance(float amount);

    bool operator==(Patient& other);

    void display();
};

#endif