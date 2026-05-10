#ifndef DOCTOR_H
#define DOCTOR_H
#include <iostream>
#include "Person.h"
using namespace std;

class Doctor:public Person {
private:
  
    char specialization[50];
    float fee;

public:
    Doctor();

    void setData(int did, const char dname[], const char dspec[],
        const char dcontact[], const char dpassword[], float dfee);
    bool operator==(Doctor& other);
   
    char* getSpecialization();
 
    float getFee();

    void display();
};

#endif