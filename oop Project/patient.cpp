#include "Patient.h"
#include <iostream>
using namespace std;

void copytextpat(char dest[], const char src[], int maxSize)
{
    int i = 0;

    while (src[i] != '\0' && i < maxSize - 1) {
        dest[i] = src[i];
        i++;
    }

    dest[i] = '\0';
}

Patient::Patient() 
{
    age = 0;
    balance = 0;
    gender[0] = '\0';
}

void Patient::setData(int pid, const char pname[], int page, const char pgender[],
    const char pcontact[], const char ppassword[], float pbalance) {

    setBasicData(pid, pname, pcontact, ppassword);

    age = page;
    balance = pbalance;

    copytextpat(gender, pgender, 10);
}

int Patient::getAge()
{
    return age;
}


char* Patient::getGender() {
    return gender;
}

float Patient::getBalance()
{
    return balance;
}

void Patient::addBalance(float amount) {
    balance = balance + amount;
}



bool Patient::deductBalance(float amount) {
    if (balance >= amount) {
        balance = balance - amount;
        return true;
    }

    return false;
}

void Patient::display()
{
    cout << id << " , " << name << " , " << age << " , " << gender
        << " , " << contact << " , PKR " << balance << endl;
}

bool Patient::operator==(Patient& other) 
{
    return id == other.getId();
}