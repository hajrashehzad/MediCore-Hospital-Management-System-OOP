#include "Person.h"
#include <iostream>
using namespace std;

void copytextpersn(char dest[], const char src[], int maxSize) {
    int i = 0;

    while (src[i] != '\0' && i < maxSize - 1) {
        dest[i] = src[i];
        i++;
    }

    dest[i] = '\0';
}

Person::Person() {
    id = 0;
    name[0] = '\0';
    contact[0] = '\0';
    password[0] = '\0';
}

void Person::setBasicData(int pid, const char pname[], const char pcontact[], const char ppassword[]) {
    id = pid;

    copytextpersn(name, pname, 50);
    copytextpersn(contact, pcontact, 20);
    copytextpersn(password, ppassword, 30);
}

int Person::getId() {
    return id;
}

char* Person::getName() {
    return name;
}

char* Person::getContact() {
    return contact;
}

char* Person::getPassword() {
    return password;
}