#ifndef PERSON_H
#define PERSON_H

#include <iostream>
using namespace std;

class Person {
protected:
    int id;
    char name[50];
    char contact[20];
    char password[30];

public:
    Person();

    void setBasicData(int pid, const char pname[], const char pcontact[], const char ppassword[]);

    int getId();
    char* getName();
    char* getContact();
    char* getPassword();

    virtual void display() = 0;   
};

#endif
