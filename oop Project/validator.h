#ifndef VALIDATOR_H
#define VALIDATOR_H

class Validator {
public:
    static bool isDigit(char ch);
    static int textLength(const char text[]);

    static bool isValidAge(int age);
    static bool isValidContact(const char contact[]);
    static bool isValidPassword(const char password[]);
    static bool isValidAmount(float amount);
    static bool isValidDate(const char date[]);
    static bool isValidTime(const char time[]);
    static bool isValidGender(const char gender[]);
};

#endif
