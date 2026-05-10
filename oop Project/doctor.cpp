#include "Doctor.h"
#include <iostream>
using namespace std;

void copytextd(char dest[], const char src[], int maxSize) {
    int i = 0;

    while (src[i] != '\0' && i < maxSize - 1) {
        dest[i] = src[i];
        i++;
    }

    dest[i] = '\0';
}

Doctor::Doctor() {
    fee = 0;
    specialization[0] = '\0';
}

void Doctor::setData(int did, const char dname[], const char dspec[],
    const char dcontact[], const char dpassword[], float dfee) {

    setBasicData(did, dname, dcontact, dpassword);

    fee = dfee;
    copytextd(specialization, dspec, 50);
}

char* Doctor::getSpecialization() {
    return specialization;
}

float Doctor::getFee() {
    return fee;
}

void Doctor::display() {
    cout << id << " , " << name << " , " << specialization
        << " , " << contact << " , Fee: PKR " << fee << endl;
}

bool Doctor::operator==(Doctor& other) 
{
    return id == other.getId();
}