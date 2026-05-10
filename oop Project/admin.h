#ifndef ADMIN_H
#define ADMIN_H

#include <iostream>
#include "Person.h"
using namespace std;

class Admin : public Person{
private:
    int id;
    char name[50];
    char password[30];

public:
    Admin();

    void setData(int aid, const char aname[], const char apassword[]);

    void display();
};

#endif
