#include "Validator.h"

bool Validator::isDigit(char ch) {
    return ch >= '0' && ch <= '9';
}

int Validator::textLength(const char text[]) {
    int count = 0;

    while (text[count] != '\0') {
        count++;
    }

    return count;
}

bool Validator::isValidAge(int age) {
    return age > 0 && age <= 120;
}

bool Validator::isValidContact(const char contact[]) {
    if (textLength(contact) != 11) {
        return false;
    }

    for (int i = 0; contact[i] != '\0'; i++) {
        if (!isDigit(contact[i])) {
            return false;
        }
    }

    return true;
}

bool Validator::isValidPassword(const char password[]) {
    return textLength(password) >= 6;
}

bool Validator::isValidAmount(float amount) {
    return amount > 0;
}

bool Validator::isValidGender(const char gender[]) {
    if (textLength(gender) != 1) {
        return false;
    }

    return gender[0] == 'M' || gender[0] == 'F' ||
        gender[0] == 'm' || gender[0] == 'f';
}

bool Validator::isValidDate(const char date[]) {
    //  DD-MM-YYYY
    if (textLength(date) != 10) {
        return false;
    }

    if (date[2] != '-' || date[5] != '-') {
        return false;
    }

    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) {
            continue;
        }

        if (!isDigit(date[i])) {
            return false;
        }
    }

    int day = (date[0] - '0') * 10 + (date[1] - '0');
    int month = (date[3] - '0') * 10 + (date[4] - '0');
    int year = (date[6] - '0') * 1000 +
        (date[7] - '0') * 100 +
        (date[8] - '0') * 10 +
        (date[9] - '0');

    if (year < 2024 || year > 2100) {
        return false;
    }

    if (month < 1 || month > 12) {
        return false;
    }

    if (day < 1 || day > 31) {
        return false;
    }

    if ((month == 4 || month == 6 || month == 9 || month == 11) && day > 30) {
        return false;
    }

    if (month == 2 && day > 29) {
        return false;
    }

    return true;
}

bool Validator::isValidTime(const char time[]) {
    //  HH:MM
    if (textLength(time) != 5) {
        return false;
    }

    if (time[2] != ':') {
        return false;
    }

    if (!isDigit(time[0]) || !isDigit(time[1]) ||
        !isDigit(time[3]) || !isDigit(time[4])) {
        return false;
    }

    int hour = (time[0] - '0') * 10 + (time[1] - '0');
    int minute = (time[3] - '0') * 10 + (time[4] - '0');

    if (hour < 0 || hour > 23) {
        return false;
    }

    if (minute < 0 || minute > 59) {
        return false;
    }

    return true;
}