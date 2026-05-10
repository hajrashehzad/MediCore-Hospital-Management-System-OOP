#include <iostream>
#include <SFML/Graphics.hpp>
#include"patient.h"
#include"doctor.h"
#include "appointment.h"
#include"FileHandler.h"
#include "bill.h"
#include "prescription.h"
#include "admin.h"
#include "validator.h"
#include "hospitalexception.h"
#include "storage.h"

void showWelcomeScreen() {
    sf::RenderWindow window(sf::VideoMode({ 900u, 550u }), "MediCore Hospital Management System");

    sf::Font font;

    bool fontLoaded = false;

    if (font.openFromFile("ARIAL.TTF")) {
        fontLoaded = true;
    }
    else if (font.openFromFile("arial.ttf")) {
        fontLoaded = true;
    }
    else if (font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        fontLoaded = true;
    }
    else if (font.openFromFile("C:/Windows/Fonts/ARIAL.TTF")) {
        fontLoaded = true;
    }

    if (!fontLoaded) {
        cout << "Font could not be loaded. SFML screen cannot load text." << endl;
        return;
    }

    sf::Color backgroundColor(255, 220, 232);
    sf::Color panelColor(255, 250, 252);
    sf::Color darkPink(214, 70, 120);
    sf::Color buttonPink(240, 110, 155);
    sf::Color grayText(90, 90, 90);

    sf::RectangleShape panel({ 700.f, 360.f });
    panel.setPosition({ 100.f, 85.f });
    panel.setFillColor(panelColor);
    panel.setOutlineThickness(4.f);
    panel.setOutlineColor(sf::Color(245, 150, 180));

    sf::Text title(font);
    title.setString("MediCore Hospital\nManagement System");
    title.setCharacterSize(46);
    title.setFillColor(darkPink);
    title.setStyle(sf::Text::Bold);
    title.setPosition({ 190.f, 145.f });

    sf::RectangleShape button({ 370.f, 65.f });
    button.setPosition({ 265.f, 340.f });
    button.setFillColor(buttonPink);
    button.setOutlineThickness(3.f);
    button.setOutlineColor(sf::Color::White);

    sf::Text buttonText(font);
    buttonText.setString("Press Enter to Continue");
    buttonText.setCharacterSize(24);
    buttonText.setFillColor(sf::Color::White);
    buttonText.setStyle(sf::Text::Bold);
    buttonText.setPosition({ 315.f, 358.f });

    sf::RectangleShape crossVertical({ 35.f, 95.f });
    crossVertical.setPosition({ 433.f, 40.f });
    crossVertical.setFillColor(darkPink);

    sf::RectangleShape crossHorizontal({ 95.f, 35.f });
    crossHorizontal.setPosition({ 403.f, 70.f });
    crossHorizontal.setFillColor(darkPink);

    sf::CircleShape heart1(12.f);
    heart1.setFillColor(sf::Color(245, 120, 165));
    heart1.setPosition({ 150.f, 65.f });

    sf::CircleShape heart2(9.f);
    heart2.setFillColor(sf::Color(245, 120, 165));
    heart2.setPosition({ 735.f, 105.f });

    sf::CircleShape heart3(7.f);
    heart3.setFillColor(sf::Color(245, 120, 165));
    heart3.setPosition({ 720.f, 430.f });

    while (window.isOpen()) {
        while (const optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->code == sf::Keyboard::Key::Enter) {
                    window.close();
                }
            }
        }

        window.clear(backgroundColor);

        window.draw(panel);
        window.draw(crossVertical);
        window.draw(crossHorizontal);
        window.draw(heart1);
        window.draw(heart2);
        window.draw(heart3);
        window.draw(title);
        window.draw(button);
        window.draw(buttonText);
       

        window.display();
    }
}

bool isMouseOnButton(sf::RectangleShape& button, sf::Vector2f mousePos) {
    sf::Vector2f pos = button.getPosition();
    sf::Vector2f size = button.getSize();

    if (mousePos.x >= pos.x && mousePos.x <= pos.x + size.x &&
        mousePos.y >= pos.y && mousePos.y <= pos.y + size.y) {
        return true;
    }

    return false;
}

int showRoleSelectionScreen() {
    sf::RenderWindow window(sf::VideoMode({ 900u, 550u }), "Select Login Role");

    sf::Font font;

    bool fontLoaded = false;

    if (font.openFromFile("ARIAL.TTF")) {
        fontLoaded = true;
    }
    else if (font.openFromFile("arial.ttf")) {
        fontLoaded = true;
    }
    else if (font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        fontLoaded = true;
    }
    else if (font.openFromFile("C:/Windows/Fonts/ARIAL.TTF")) {
        fontLoaded = true;
    }

    if (!fontLoaded) {
        cout << "Font could not be loaded. Returning to console menu." << endl;
        return 0;
    }

    sf::Color backgroundColor(255, 220, 232);
    sf::Color panelColor(255, 250, 252);
    sf::Color darkPink(214, 70, 120);
    sf::Color buttonPink(240, 110, 155);
    sf::Color buttonHover(220, 80, 130);
    sf::Color grayText(90, 90, 90);

    sf::RectangleShape panel({ 650.f, 420.f });
    panel.setPosition({ 125.f, 65.f });
    panel.setFillColor(panelColor);
    panel.setOutlineThickness(4.f);
    panel.setOutlineColor(sf::Color(245, 150, 180));

    sf::Text title(font);
    title.setString("Select Login Role");
    title.setCharacterSize(42);
    title.setFillColor(darkPink);
    title.setStyle(sf::Text::Bold);
    title.setPosition({ 280.f, 105.f });

    sf::Text subtitle(font);
    subtitle.setString("Choose how you want to enter the system");
    subtitle.setCharacterSize(20);
    subtitle.setFillColor(grayText);
    subtitle.setPosition({ 275.f, 165.f });

    sf::RectangleShape patientButton({ 360.f, 55.f });
    patientButton.setPosition({ 270.f, 220.f });

    sf::RectangleShape doctorButton({ 360.f, 55.f });
    doctorButton.setPosition({ 270.f, 290.f });

    sf::RectangleShape adminButton({ 360.f, 55.f });
    adminButton.setPosition({ 270.f, 360.f });

    sf::RectangleShape exitButton({ 360.f, 55.f });
    exitButton.setPosition({ 270.f, 430.f });

    patientButton.setFillColor(buttonPink);
    doctorButton.setFillColor(buttonPink);
    adminButton.setFillColor(buttonPink);
    exitButton.setFillColor(buttonPink);

    patientButton.setOutlineThickness(2.f);
    doctorButton.setOutlineThickness(2.f);
    adminButton.setOutlineThickness(2.f);
    exitButton.setOutlineThickness(2.f);

    patientButton.setOutlineColor(sf::Color::White);
    doctorButton.setOutlineColor(sf::Color::White);
    adminButton.setOutlineColor(sf::Color::White);
    exitButton.setOutlineColor(sf::Color::White);

    sf::Text patientText(font);
    patientText.setString("Patient Login");
    patientText.setCharacterSize(24);
    patientText.setFillColor(sf::Color::White);
    patientText.setStyle(sf::Text::Bold);
    patientText.setPosition({ 370.f, 233.f });

    sf::Text doctorText(font);
    doctorText.setString("Doctor Login");
    doctorText.setCharacterSize(24);
    doctorText.setFillColor(sf::Color::White);
    doctorText.setStyle(sf::Text::Bold);
    doctorText.setPosition({ 375.f, 303.f });

    sf::Text adminText(font);
    adminText.setString("Admin Login");
    adminText.setCharacterSize(24);
    adminText.setFillColor(sf::Color::White);
    adminText.setStyle(sf::Text::Bold);
    adminText.setPosition({ 382.f, 373.f });

    sf::Text exitText(font);
    exitText.setString("Exit");
    exitText.setCharacterSize(24);
    exitText.setFillColor(sf::Color::White);
    exitText.setStyle(sf::Text::Bold);
    exitText.setPosition({ 425.f, 443.f });

    sf::Text hint(font);
    hint.setString("You can also press 1, 2, 3 or 4");
    hint.setCharacterSize(16);
    hint.setFillColor(grayText);
    hint.setPosition({ 340.f, 500.f });

    int selectedRole = 0;

    while (window.isOpen()) {
        sf::Vector2i mousePixel = sf::Mouse::getPosition(window);
        sf::Vector2f mousePos((float)mousePixel.x, (float)mousePixel.y);

        patientButton.setFillColor(buttonPink);
        doctorButton.setFillColor(buttonPink);
        adminButton.setFillColor(buttonPink);
        exitButton.setFillColor(buttonPink);

        if (isMouseOnButton(patientButton, mousePos)) {
            patientButton.setFillColor(buttonHover);
        }
        else if (isMouseOnButton(doctorButton, mousePos)) {
            doctorButton.setFillColor(buttonHover);
        }
        else if (isMouseOnButton(adminButton, mousePos)) {
            adminButton.setFillColor(buttonHover);
        }
        else if (isMouseOnButton(exitButton, mousePos)) {
            exitButton.setFillColor(buttonHover);
        }

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                selectedRole = 4;
                window.close();
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->code == sf::Keyboard::Key::Num1) {
                    selectedRole = 1;
                    window.close();
                }
                else if (keyPressed->code == sf::Keyboard::Key::Num2) {
                    selectedRole = 2;
                    window.close();
                }
                else if (keyPressed->code == sf::Keyboard::Key::Num3) {
                    selectedRole = 3;
                    window.close();
                }
                else if (keyPressed->code == sf::Keyboard::Key::Num4 ||
                    keyPressed->code == sf::Keyboard::Key::Escape) {
                    selectedRole = 4;
                    window.close();
                }
            }

            if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mousePressed->button == sf::Mouse::Button::Left) {
                    sf::Vector2f clickPos((float)mousePressed->position.x, (float)mousePressed->position.y);

                    if (isMouseOnButton(patientButton, clickPos)) {
                        selectedRole = 1;
                        window.close();
                    }
                    else if (isMouseOnButton(doctorButton, clickPos)) {
                        selectedRole = 2;
                        window.close();
                    }
                    else if (isMouseOnButton(adminButton, clickPos)) {
                        selectedRole = 3;
                        window.close();
                    }
                    else if (isMouseOnButton(exitButton, clickPos)) {
                        selectedRole = 4;
                        window.close();
                    }
                }
            }
        }

        window.clear(backgroundColor);

        window.draw(panel);
        window.draw(title);
        window.draw(subtitle);

        window.draw(patientButton);
        window.draw(doctorButton);
        window.draw(adminButton);
        window.draw(exitButton);

        window.draw(patientText);
        window.draw(doctorText);
        window.draw(adminText);
        window.draw(exitText);

        window.draw(hint);

        window.display();
    }

    return selectedRole;
}

void copyCharArray(char dest[], const char src[], int maxSize) {
    int i = 0;

    while (src[i] != '\0' && i < maxSize - 1) {
        dest[i] = src[i];
        i++;
    }

    dest[i] = '\0';
}

int charArrayToInt(const char text[]) {
    int number = 0;
    int i = 0;

    while (text[i] != '\0') {
        if (text[i] >= '0' && text[i] <= '9') {
            number = number * 10 + (text[i] - '0');
        }
        i++;
    }

    return number;
}

void appendChar(char text[], int maxSize, char ch) {
    int length = 0;

    while (text[length] != '\0') {
        length++;
    }

    if (length < maxSize - 1) {
        text[length] = ch;
        text[length + 1] = '\0';
    }
}

void removeLastChar(char text[]) {
    int length = 0;

    while (text[length] != '\0') {
        length++;
    }

    if (length > 0) {
        text[length - 1] = '\0';
    }
}

void makePasswordStars(const char password[], char stars[], int maxSize) {
    int i = 0;

    while (password[i] != '\0' && i < maxSize - 1) {
        stars[i] = '*';
        i++;
    }

    stars[i] = '\0';
}

bool showLoginScreen(const char role[], int& enteredId, char enteredPassword[]) {
    sf::RenderWindow window(sf::VideoMode({ 900u, 550u }), "Login");

    sf::Font font;

    bool fontLoaded = false;

    if (font.openFromFile("ARIAL.TTF")) {
        fontLoaded = true;
    }
    else if (font.openFromFile("arial.ttf")) {
        fontLoaded = true;
    }
    else if (font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        fontLoaded = true;
    }
    else if (font.openFromFile("C:/Windows/Fonts/ARIAL.TTF")) {
        fontLoaded = true;
    }

    if (!fontLoaded) {
        cout << "Font could not be loaded. Using console login." << endl;
        return false;
    }

    sf::Color backgroundColor(255, 220, 232);
    sf::Color panelColor(255, 250, 252);
    sf::Color darkPink(214, 70, 120);
    sf::Color buttonPink(240, 110, 155);
    sf::Color buttonHover(220, 80, 130);
    sf::Color grayText(90, 90, 90);

    char idText[15];
    char passwordText[30];
    char passwordStars[30];

    idText[0] = '\0';
    passwordText[0] = '\0';
    passwordStars[0] = '\0';

    int activeBox = 1; // 1 = ID, 2 = Password
    bool loginPressed = false;

    sf::RectangleShape panel({ 650.f, 420.f });
    panel.setPosition({ 125.f, 65.f });
    panel.setFillColor(panelColor);
    panel.setOutlineThickness(4.f);
    panel.setOutlineColor(sf::Color(245, 150, 180));

    sf::Text title(font);
    char titleText[80];
    titleText[0] = '\0';
    copyCharArray(titleText, role, 80);
    appendChar(titleText, 80, ' ');
    appendChar(titleText, 80, 'L');
    appendChar(titleText, 80, 'o');
    appendChar(titleText, 80, 'g');
    appendChar(titleText, 80, 'i');
    appendChar(titleText, 80, 'n');

    title.setString(titleText);
    title.setCharacterSize(42);
    title.setFillColor(darkPink);
    title.setStyle(sf::Text::Bold);
    title.setPosition({ 320.f, 105.f });

    sf::Text idLabel(font);
    idLabel.setString("ID:");
    idLabel.setCharacterSize(24);
    idLabel.setFillColor(grayText);
    idLabel.setPosition({ 250.f, 190.f });

    sf::Text passLabel(font);
    passLabel.setString("Password:");
    passLabel.setCharacterSize(24);
    passLabel.setFillColor(grayText);
    passLabel.setPosition({ 250.f, 265.f });

    sf::RectangleShape idBox({ 330.f, 48.f });
    idBox.setPosition({ 380.f, 185.f });
    idBox.setFillColor(sf::Color::White);
    idBox.setOutlineThickness(3.f);

    sf::RectangleShape passBox({ 330.f, 48.f });
    passBox.setPosition({ 380.f, 260.f });
    passBox.setFillColor(sf::Color::White);
    passBox.setOutlineThickness(3.f);

    sf::Text idValue(font);
    idValue.setCharacterSize(22);
    idValue.setFillColor(sf::Color::Black);
    idValue.setPosition({ 395.f, 195.f });

    sf::Text passValue(font);
    passValue.setCharacterSize(22);
    passValue.setFillColor(sf::Color::Black);
    passValue.setPosition({ 395.f, 270.f });

    sf::RectangleShape loginButton({ 180.f, 55.f });
    loginButton.setPosition({ 270.f, 360.f });
    loginButton.setFillColor(buttonPink);
    loginButton.setOutlineThickness(2.f);
    loginButton.setOutlineColor(sf::Color::White);

    sf::RectangleShape backButton({ 180.f, 55.f });
    backButton.setPosition({ 470.f, 360.f });
    backButton.setFillColor(buttonPink);
    backButton.setOutlineThickness(2.f);
    backButton.setOutlineColor(sf::Color::White);

    sf::Text loginText(font);
    loginText.setString("Login");
    loginText.setCharacterSize(24);
    loginText.setFillColor(sf::Color::White);
    loginText.setStyle(sf::Text::Bold);
    loginText.setPosition({ 330.f, 373.f });

    sf::Text backText(font);
    backText.setString("Back");
    backText.setCharacterSize(24);
    backText.setFillColor(sf::Color::White);
    backText.setStyle(sf::Text::Bold);
    backText.setPosition({ 535.f, 373.f });

    sf::Text hint(font);
    hint.setString("Click a box to type. Press Enter to login.");
    hint.setCharacterSize(16);
    hint.setFillColor(grayText);
    hint.setPosition({ 295.f, 460.f });

    while (window.isOpen()) {
        sf::Vector2i mousePixel = sf::Mouse::getPosition(window);
        sf::Vector2f mousePos((float)mousePixel.x, (float)mousePixel.y);

        loginButton.setFillColor(buttonPink);
        backButton.setFillColor(buttonPink);

        if (isMouseOnButton(loginButton, mousePos)) {
            loginButton.setFillColor(buttonHover);
        }

        if (isMouseOnButton(backButton, mousePos)) {
            backButton.setFillColor(buttonHover);
        }

        if (activeBox == 1) {
            idBox.setOutlineColor(darkPink);
            passBox.setOutlineColor(sf::Color(220, 220, 220));
        }
        else {
            idBox.setOutlineColor(sf::Color(220, 220, 220));
            passBox.setOutlineColor(darkPink);
        }

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
                return false;
            }

            if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mousePressed->button == sf::Mouse::Button::Left) {
                    sf::Vector2f clickPos((float)mousePressed->position.x, (float)mousePressed->position.y);

                    if (isMouseOnButton(idBox, clickPos)) {
                        activeBox = 1;
                    }
                    else if (isMouseOnButton(passBox, clickPos)) {
                        activeBox = 2;
                    }
                    else if (isMouseOnButton(loginButton, clickPos)) {
                        loginPressed = true;
                        window.close();
                    }
                    else if (isMouseOnButton(backButton, clickPos)) {
                        window.close();
                        return false;
                    }
                }
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->code == sf::Keyboard::Key::Tab) {
                    if (activeBox == 1) {
                        activeBox = 2;
                    }
                    else {
                        activeBox = 1;
                    }
                }
                else if (keyPressed->code == sf::Keyboard::Key::Backspace) {
                    if (activeBox == 1) {
                        removeLastChar(idText);
                    }
                    else {
                        removeLastChar(passwordText);
                    }
                }
                else if (keyPressed->code == sf::Keyboard::Key::Enter) {
                    loginPressed = true;
                    window.close();
                }
                else if (keyPressed->code == sf::Keyboard::Key::Escape) {
                    window.close();
                    return false;
                }
            }

            if (const auto* textEntered = event->getIf<sf::Event::TextEntered>()) {
                char ch = (char)textEntered->unicode;

                if (ch >= 32 && ch <= 126) {
                    if (activeBox == 1) {
                        if (ch >= '0' && ch <= '9') {
                            appendChar(idText, 15, ch);
                        }
                    }
                    else {
                        appendChar(passwordText, 30, ch);
                    }
                }
            }
        }

        makePasswordStars(passwordText, passwordStars, 30);

        idValue.setString(idText);
        passValue.setString(passwordStars);

        window.clear(backgroundColor);

        window.draw(panel);
        window.draw(title);

        window.draw(idLabel);
        window.draw(passLabel);

        window.draw(idBox);
        window.draw(passBox);

        window.draw(idValue);
        window.draw(passValue);

        window.draw(loginButton);
        window.draw(backButton);

        window.draw(loginText);
        window.draw(backText);

        window.draw(hint);

        window.display();
    }

    if (loginPressed) {
        enteredId = charArrayToInt(idText);
        copyCharArray(enteredPassword, passwordText, 30);
        return true;
    }

    return false;
}

bool compareText(const char a[], const char b[]) {
    int i = 0;

    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return false;
        }
        i++;
    }

    return a[i] == '\0' && b[i] == '\0';
}
//patient login
int loginPatient(Patient patients[], int patientCount)
{
    int enteredId;
    char enteredPassword[30];

    cout << "Enter Patient ID: ";
    cin >> enteredId;

    cout << "Enter Password: ";
    cin >> enteredPassword;

    for (int i = 0; i < patientCount; i++) {
        if (patients[i].getId() == enteredId &&
            compareText(patients[i].getPassword(), enteredPassword)) {
            cout << "Patient login successful." << endl;
            return i;
        }
    }

    cout << " invalid Patient ID or Password," << endl;
    FileHandler::writeSecurityLog("Patient", enteredId, "Failed Login");
    return -1;
}

//doc login
int loginDoctor(Doctor doctors[], int doctorCount) {
    int enteredId;
    char enteredPassword[30];

    cout << "Enter Doctor ID: ";
    cin >> enteredId;

    cout << "Enter Password: ";
    cin >> enteredPassword;

    for (int i = 0; i < doctorCount; i++) {
        if (doctors[i].getId() == enteredId &&
            compareText(doctors[i].getPassword(), enteredPassword)) {
            cout << "Doctor login successful." << endl;
            return i;
        }
    }

    cout << " invalid doctor ID or password." << endl;
    FileHandler::writeSecurityLog("Doctor", enteredId, "Failed Login");
    return -1;
}

//adminlogin
int loginAdmin(Admin admins[], int adminCount) {
    int enteredId;
    char enteredPassword[30];

    cout << "Enter Admin ID: ";
    cin >> enteredId;

    cout << "Enter Password: ";
    cin >> enteredPassword;

    for (int i = 0; i < adminCount; i++) {
        if (admins[i].getId() == enteredId &&
            compareText(admins[i].getPassword(), enteredPassword)) {
            cout << "Admin login successful." << endl;
            return i;
        }
    }

    cout << " invalid admin ID or password." << endl;
    FileHandler::writeSecurityLog("Admin", enteredId, "Failed Login");
    return -1;
}

int checkPatientLogin(Patient patients[], int patientCount, int enteredId, char enteredPassword[]) {
    for (int i = 0; i < patientCount; i++) {
        if (patients[i].getId() == enteredId &&
            compareText(patients[i].getPassword(), enteredPassword)) {
            cout << "Patient login successful." << endl;
            return i;
        }
    }

    cout << "Invalid patient ID or password." << endl;
    FileHandler::writeSecurityLog("Patient", enteredId, "Failed Login");
    return -1;
}

int checkDoctorLogin(Doctor doctors[], int doctorCount, int enteredId, char enteredPassword[]) {
    for (int i = 0; i < doctorCount; i++) {
        if (doctors[i].getId() == enteredId &&
            compareText(doctors[i].getPassword(), enteredPassword)) {
            cout << "Doctor login successful." << endl;
            return i;
        }
    }

    cout << "Invalid doctor ID or password." << endl;
    FileHandler::writeSecurityLog("Doctor", enteredId, "Failed Login");
    return -1;
}

int checkAdminLogin(Admin admins[], int adminCount, int enteredId, char enteredPassword[]) {
    for (int i = 0; i < adminCount; i++) {
        if (admins[i].getId() == enteredId &&
            compareText(admins[i].getPassword(), enteredPassword)) {
            cout << "Admin login successful." << endl;
            return i;
        }
    }

    cout << "Invalid admin ID or password." << endl;
    FileHandler::writeSecurityLog("Admin", enteredId, "Failed Login");
    return -1;
}
//patient menu/////////////////////////////////////////////////////////////////////////////////////////
int findMaxAppointmentId(Appointment appointments[], int appointmentCount)
{
    int maxId = 0;

    for (int i = 0; i < appointmentCount; i++) {
        if (appointments[i].getId() > maxId) {
            maxId = appointments[i].getId();
        }
    }
    return maxId;
}

int findMaxBillId(Bill bills[], int billCount)
{
    int maxId = 0;
    for (int i = 0; i < billCount; i++) {
        if (bills[i].getId() > maxId) {
            maxId = bills[i].getId();
        }
    }
    return maxId;
}

int findDoctorIndexById(Doctor doctors[], int doctorCount, int doctorId) {
    for (int i = 0; i < doctorCount; i++)
    {
        if (doctors[i].getId() == doctorId) 
        {
            return i;
        }
    }

    return -1;
}

int findAppointmentIndexById(Appointment appointments[], int appointmentCount, int appointmentId)
{
    for (int i = 0; i < appointmentCount; i++) 
    {
        if (appointments[i].getId() == appointmentId) {
            return i;
        }
    }

    return -1;
}

int findBillIndexByAppointmentId(Bill bills[], int billCount, int appointmentId) 
{
    for (int i = 0; i < billCount; i++) 
    {
        if (bills[i].getAppointmentId() == appointmentId) {
            return i;
        }
    }
    return -1;
}

bool isSlotAvailable(Appointment appointments[], int appointmentCount, int doctorId, char date[], char timeSlot[]) {
    for (int i = 0; i < appointmentCount; i++) {
        if (appointments[i].getDoctorId() == doctorId &&
            compareText(appointments[i].getDate(), date) &&
            compareText(appointments[i].getTimeSlot(), timeSlot) &&
            !compareText(appointments[i].getStatus(), "cancelled")) {
            return false;
        }
    }

    return true;
}

void viewPatientProfile(Patient patients[], int patientIndex) 
{
    cout << endl;
    cout << " Patient's profile:" << endl;
    patients[patientIndex].display();
}

void viewAllDoctors(Doctor doctors[], int doctorCount) {
    cout << " all DOCTORS: " << endl;

    for (int i = 0; i < doctorCount; i++) 
    {
        doctors[i].display();
    }
}

void bookAppointment(Patient patients[], int patientIndex, Doctor doctors[], int doctorCount,
    Appointment appointments[], int& appointmentCount,
    Bill bills[], int& billCount)
{
    int doctorId;
    char date[15];
    char timeSlot[10];

    cout << endl;
    cout << " Book appointment:" << endl;

    viewAllDoctors(doctors, doctorCount);

    cout << "Enter Doctor ID: ";
    cin >> doctorId;

    int doctorIndex = findDoctorIndexById(doctors, doctorCount, doctorId);

    if (doctorIndex == -1) {
        cout << "Doctor not found." << endl;
        return;
    }

    cout << "Enter Date (DD-MM-YYYY): ";
    cin >> date;

    cout << "Enter Time Slot (like, 09:30): ";
    cin >> timeSlot;

    try {
        if (!Validator::isValidDate(date)) {
            throw InvalidInputException("Invalid date. Use DD-MM-YYYY format.");
        }

        if (!Validator::isValidTime(timeSlot)) {
            throw InvalidInputException("Invalid time. Use HH:MM format.");
        }
    }
    catch (HospitalException& e) {
        cout << "Error: " << e.what() << endl;
        return;
    }

    cout << endl;

    try {
        if (!isSlotAvailable(appointments, appointmentCount, doctorId, date, timeSlot)) {
            throw SlotUnavailableException("This slot is already booked. Please choose another slot.");
        }
    }
    catch (HospitalException& e) {
        cout << "Error: " << e.what() << endl;
        return;
    }

    int newAppointmentId = findMaxAppointmentId(appointments, appointmentCount) + 1;

    appointments[appointmentCount].setData(
        newAppointmentId,
        patients[patientIndex].getId(),
        doctorId,
        date,
        timeSlot,
        "pending"
    );
    appointmentCount++;

    int newBillId = findMaxBillId(bills, billCount) + 1;

    bills[billCount].setData( newBillId, patients[patientIndex].getId(),newAppointmentId,doctors[doctorIndex].getFee(),
        "unpaid",
        date
    );

    billCount++;

    FileHandler::saveAppointments(appointments, appointmentCount);
    FileHandler::saveBills(bills, billCount);

    cout << "Appointment booked successfully." << endl;
    cout << "A bill has been generated with unpaid status." << endl;
}

void viewMyAppointments(Patient patients[], int patientIndex,
    Appointment appointments[], int appointmentCount) {
    cout << endl;
    cout << " my appointments :" << endl;

    bool found = false;
    int patientId = patients[patientIndex].getId();

    for (int i = 0; i < appointmentCount; i++) {
        if (appointments[i].getPatientId() == patientId) {
            appointments[i].display();
            found = true;
        }
    }
    cout << endl;
    if (!found) {
        cout << " no appointments found," << endl;
    }
}

void cancelAppointment(Patient patients[], int patientIndex,
    Appointment appointments[], int appointmentCount,
    Bill bills[], int billCount) {

    int appointmentId;
    cout << endl;
    cout << "cancel appointmnt:" << endl;
    viewMyAppointments(patients, patientIndex, appointments, appointmentCount);

    cout << "Enter Appointment ID to cancel: ";
    cin >> appointmentId;

    int appointmentIndex = findAppointmentIndexById(appointments, appointmentCount, appointmentId);

    if (appointmentIndex == -1) {
        cout << " appointment not found." << endl;
        return;
    }

    if (appointments[appointmentIndex].getPatientId() != patients[patientIndex].getId()) {
        cout << " you can only cancel your own appointment. " << endl;
        return;
    }

    if (compareText(appointments[appointmentIndex].getStatus(), "cancelled")) {
        cout << "it is already cancelled," << endl;
        return;
    }

    if (compareText(appointments[appointmentIndex].getStatus(), "completed")) {
        cout << " completed appointment can not be cancelled. " << endl;
        return;
    }

    appointments[appointmentIndex].setStatus("cancelled");

    int billIndex = findBillIndexByAppointmentId(bills, billCount, appointmentId);

    if (billIndex != -1) {
        if (compareText(bills[billIndex].getStatus(), "paid"))
        {
            patients[patientIndex].addBalance(bills[billIndex].getAmount());
            cout << "Paid amount refunded to your balance." << endl;
        }
        bills[billIndex].setStatus("cancelled");
    }

    FileHandler::saveAppointments(appointments, appointmentCount);
    FileHandler::saveBills(bills, billCount);

    cout << "Appointment cancelled successfully." << endl;
}

void viewMyBills(Patient patients[], int patientIndex, Bill bills[], int billCount)
{
    cout << endl;
    cout << " my bills: " << endl;

    bool found = false;
    int patientId = patients[patientIndex].getId();

    for (int i = 0; i < billCount; i++) {
        if (bills[i].getPatientId() == patientId) {
            bills[i].display();
            found = true;
        }
    }

    if (!found) {
        cout << " no bills found." << endl;
    }
}

void payBill(Patient patients[], int patientIndex, int patientCount,
    Bill bills[], int billCount) {

    int billId;

    cout << endl;
    cout << " pay bilL " << endl;
    viewMyBills(patients, patientIndex, bills, billCount);

    cout << " enter Bill id to pay: ";
    cin >> billId;

    int billIndex = -1;

    for (int i = 0; i < billCount; i++) {
        if (bills[i].getId() == billId) {
            billIndex = i;
            break;
        }
    }

    if (billIndex == -1) {
        cout << "Bill not found." << endl;
        return;
    }

    if (bills[billIndex].getPatientId() != patients[patientIndex].getId()) {
        cout << " yu can only pay your own bill." << endl;
        return;
    }

    if (compareText(bills[billIndex].getStatus(), "paid")) {
        cout << "this bill is already paid." << endl;
        return;
    }

    if (compareText(bills[billIndex].getStatus(), "cancelled")) {
        cout << "Cancelled bill cannot be paid." << endl;
        return;
    }

    float amount = bills[billIndex].getAmount();

    if (patients[patientIndex].deductBalance(amount)) {
        bills[billIndex].setStatus("paid");

        FileHandler::savePatients(patients, patientCount);
        FileHandler::saveBills(bills, billCount);

        cout << "Bill paid successfully." << endl;
    }
    else {
        try {
            throw InsufficientFundsException(" insufficient balance. bill cannot be paid.");
        }
        catch (HospitalException& e) {
            cout << "Error: " << e.what() << endl;
        }
    }
}

void addPatientBalance(Patient patients[], int patientIndex, int patientCount) {
    float amount;
    cout << endl;
    cout << " add balance: " << endl;
    cout << " current Balance: pkr " << patients[patientIndex].getBalance() << endl;

    cout << " enter amount to add: ";
    cin >> amount;

    try {
        if (!Validator::isValidAmount(amount)) {
            throw HospitalException(" invalid amount. it must be greater than 0.");
        }

        patients[patientIndex].addBalance(amount);

        FileHandler::savePatients(patients, patientCount);

        cout << "Balance added successfully." << endl;
        cout << "New Balance: PKR " << patients[patientIndex].getBalance() << endl;
    }
    catch (HospitalException& e) {
        cout << " error: " << e.what() << endl;
    }
}

void viewMyPrescriptions(Patient patients[], int patientIndex,
    Prescription prescriptions[], int prescriptionCount) {

    cout << " my prescriptions: " << endl;

    bool found = false;
    int patientId = patients[patientIndex].getId();

    for (int i = 0; i < prescriptionCount; i++) {
        if (prescriptions[i].getPatientId() == patientId) {
            prescriptions[i].display();
            found = true;
        }
    }

    if (!found) {
        cout << "No prescriptions found." << endl;
    }
}

void patientMenu(Patient patients[], int patientIndex, int patientCount,
    Doctor doctors[], int doctorCount,
    Appointment appointments[], int& appointmentCount,
    Bill bills[], int& billCount,
    Prescription prescriptions[], int prescriptionCount) {

    int choice;

    do {
        cout << endl;
        cout << "Parient's menu: " << endl;
        cout << " welcome, " << patients[patientIndex].getName() << endl;
        cout << "1.View Profile" << endl;
        cout << "2. View All Doctors" << endl;
        cout << "3. Book Appointment" << endl;
        cout << "4. view My Appointments" << endl;
        cout << "5.Cancel Appointment" << endl;
        cout << "6. View My Bills" << endl;
        cout << "7. Pay Bill" << endl;
        cout << "8. Add Balance" << endl;
        cout << "9.view my Prescriptions." << endl;
        cout << "10. Logout" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            viewPatientProfile(patients, patientIndex);
        }
        else if (choice == 2) {
            viewAllDoctors(doctors, doctorCount);
        }
        else if (choice == 3) {
            bookAppointment(patients, patientIndex, doctors, doctorCount,
                appointments, appointmentCount, bills, billCount);
        }
        else if (choice == 4) {
            viewMyAppointments(patients, patientIndex, appointments, appointmentCount);
        }
        else if (choice == 5) {
            cancelAppointment(patients, patientIndex,
                appointments, appointmentCount, bills, billCount);

            FileHandler::savePatients(patients, patientCount);
        }
        else if (choice == 6) {
            viewMyBills(patients, patientIndex, bills, billCount);
        }
        else if (choice == 7) {
            payBill(patients, patientIndex, patientCount, bills, billCount);
        }
        else if (choice == 8) {
            addPatientBalance(patients, patientIndex, patientCount);
        }
        else if (choice == 9) {
            viewMyPrescriptions(patients, patientIndex, prescriptions, prescriptionCount);
        }
        else if (choice == 10) {
            cout << "Logging out..." << endl;
        }
        else {
            cout << "Invalid choice." << endl;
        }

    } while (choice != 10);
}

// doctos menu////////////////////////////////////////////////////////////////////////////////

void viewDoctorProfile(Doctor doctors[], int doctorIndex) {
    cout << endl;
    cout << " my profile: " << endl;
    doctors[doctorIndex].display();
}

void viewDoctorAppointments(Doctor doctors[], int doctorIndex,
    Appointment appointments[], int appointmentCount) {

    cout << endl;
    cout << " my appointments: " << endl;

    bool found = false;
    int doctorId = doctors[doctorIndex].getId();
    for (int i = 0; i < appointmentCount; i++)
    {
        if (appointments[i].getDoctorId() == doctorId) {
            appointments[i].display();
            found = true;
        }
    }

    if (!found) 
    {
        cout << " no appointments found" << endl;
    }
}

void viewDoctorPendingAppointments(Doctor doctors[], int doctorIndex,
    Appointment appointments[], int appointmentCount) {

    cout << endl;
    cout << "pending appointments: " << endl;
    cout << endl;
    bool found = false;
    int doctorId = doctors[doctorIndex].getId();

    for (int i = 0; i < appointmentCount; i++) 
    {
        if (appointments[i].getDoctorId() == doctorId &&
            compareText(appointments[i].getStatus(), "pending")) {

            appointments[i].display();
            found = true;
        }
    }

    if (!found) {
        cout << "No pending appointments found." << endl;
    }
}

int findMaxPrescriptionId(Prescription prescriptions[], int prescriptionCount) {
    int maxId = 0;

    for (int i = 0; i < prescriptionCount; i++) {
        if (prescriptions[i].getId() > maxId) {
            maxId = prescriptions[i].getId();
        }
    }

    return maxId;
}

void markAppointmentCompleted(Doctor doctors[], int doctorIndex,
    Appointment appointments[], int appointmentCount) {

    int appointmentId;

    cout << endl;
    cout << " mark appointment completed " << endl;
    viewDoctorPendingAppointments(doctors, doctorIndex, appointments, appointmentCount);

    cout << " enter appointment ID to mark completed: ";
    cin >> appointmentId;

    int appointmentIndex = findAppointmentIndexById(appointments, appointmentCount, appointmentId);

    if (appointmentIndex == -1) 
    {
        cout << " appointment not found." << endl;
        return;
    }

    if (appointments[appointmentIndex].getDoctorId() != doctors[doctorIndex].getId()) {
        cout << "you can only update your own appointment." << endl;
        return;
    }

    if (compareText(appointments[appointmentIndex].getStatus(), "cancelled")) {
        cout << " Cancelled appointment cannot be completed." << endl;
        return;
    }

    if (compareText(appointments[appointmentIndex].getStatus(), "completed")) {
        cout << " appointment is already completed :)" << endl;
        return;
    }

    appointments[appointmentIndex].setStatus("completed");

    FileHandler::saveAppointments(appointments, appointmentCount);

    cout << " appointment marked as completed." << endl;
}

void writePrescription(Doctor doctors[], int doctorIndex,
    Appointment appointments[], int appointmentCount,
    Prescription prescriptions[], int& prescriptionCount) {

    int appointmentId;
    char date[15];
    char medicines[500];
    char notes[300];

    cout << "\n--- Write Prescription ---" << endl;
    viewDoctorAppointments(doctors, doctorIndex, appointments, appointmentCount);

    cout << "Enter Appointment ID: ";
    cin >> appointmentId;

    int appointmentIndex = findAppointmentIndexById(appointments, appointmentCount, appointmentId);

    if (appointmentIndex == -1) {
        cout << "Appointment not found." << endl;
        return;
    }

    if (appointments[appointmentIndex].getDoctorId() != doctors[doctorIndex].getId()) {
        cout << "You can only write prescription for your own appointment." << endl;
        return;
    }

    if (compareText(appointments[appointmentIndex].getStatus(), "cancelled")) {
        cout << "Cannot write prescription for cancelled appointment." << endl;
        return;
    }

    if (!compareText(appointments[appointmentIndex].getStatus(), "completed")) {
        cout << "Appointment must be completed before writing prescription." << endl;
        return;
    }

    cout << "Enter Date (DD-MM-YYYY): ";
    cin >> date;

    cin.ignore();

    cout << "(do not use comma) Enter Medicines: ";
    cin.getline(medicines, 500);

    cout << "Enter Notes: ";
    cin.getline(notes, 300);

    int newPrescriptionId = findMaxPrescriptionId(prescriptions, prescriptionCount) + 1;

    prescriptions[prescriptionCount].setData(
        newPrescriptionId,
        appointmentId,
        appointments[appointmentIndex].getPatientId(),
        doctors[doctorIndex].getId(),
        date,
        medicines,
        notes
    );

    prescriptionCount++;

    FileHandler::savePrescriptions(prescriptions, prescriptionCount);

    cout << " prescription added successfully." << endl;
}

void viewPatientMedicalHistory(Prescription prescriptions[], int prescriptionCount) {
    int patientId;

    cout << " veiw patients medical history: " << endl;
    cout << " enter patient ID: ";
    cin >> patientId;

    bool found = false;

    for (int i = 0; i < prescriptionCount; i++) {
        if (prescriptions[i].getPatientId() == patientId) {
            prescriptions[i].display();
            found = true;
        }
    }

    if (!found) {
        cout << "No medical history found for this patient." << endl;
    }
}

void doctorMenu(Doctor doctors[], int doctorIndex,
    Appointment appointments[], int appointmentCount,
    Prescription prescriptions[], int& prescriptionCount) {

    int choice;

    do {
        cout << "\n========== Doctor Menu ==========" << endl;
        cout << "Welcome, " << doctors[doctorIndex].getName() << endl;
        cout << "1. View Profile" << endl;
        cout << "2. View My Appointments" << endl;
        cout << "3. View Pending Appointments" << endl;
        cout << "4. Mark Appointment Completed" << endl;
        cout << "5. Write Prescription" << endl;
        cout << "6. View Patient Medical History" << endl;
        cout << "7. Logout" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            viewDoctorProfile(doctors, doctorIndex);
        }
        else if (choice == 2) {
            viewDoctorAppointments(doctors, doctorIndex, appointments, appointmentCount);
        }
        else if (choice == 3) {
            viewDoctorPendingAppointments(doctors, doctorIndex, appointments, appointmentCount);
        }
        else if (choice == 4) {
            markAppointmentCompleted(doctors, doctorIndex, appointments, appointmentCount);
        }
        else if (choice == 5) {
            writePrescription(doctors, doctorIndex,
                appointments, appointmentCount,
                prescriptions, prescriptionCount);
        }
        else if (choice == 6) {
            viewPatientMedicalHistory(prescriptions, prescriptionCount);
        }
        else if (choice == 7) {
            cout << "Logging out..." << endl;
        }
        else {
            cout << "Invalid choice." << endl;
        }

    } while (choice != 7);
}

///admin menu//////////////////////////////////////////////////////////////////////////

int findMaxDoctorId(Doctor doctors[], int doctorCount) {
    int maxId = 0;

    for (int i = 0; i < doctorCount; i++)
    {
        if (doctors[i].getId() > maxId) {
            maxId = doctors[i].getId();
        }
    }

    return maxId;
}

int findMaxPatientId(Patient patients[], int patientCount) {
    int maxId = 0;

    for (int i = 0; i < patientCount; i++) {
        if (patients[i].getId() > maxId) {
            maxId = patients[i].getId();
        }
    }

    return maxId;
}

void addPatient(Patient patients[], int& patientCount) {
    char name[50];
    int age;
    char gender[10];
    char contact[20];
    char password[30];
    float balance;

    cout << endl;
    cout << " add patient:" << endl;

    int newPatientId = findMaxPatientId(patients, patientCount) + 1;

    cin.ignore();

    cout << "Enter Patient Name: ";
    cin.getline(name, 50);

    cout << "Enter Age: ";
    cin >> age;

    cout << "Enter Gender: ";
    cin >> gender;

    cout << "Enter Contact: ";
    cin >> contact;

    cout << "Enter Password: ";
    cin >> password;

    cout << "Enter Initial Balance: ";
    cin >> balance;

    try {
        if (!Validator::isValidAge(age)) {
            throw InvalidInputException("Invalid age. Age must be between 1 and 120.");
        }

        if (!Validator::isValidGender(gender)) {
            throw InvalidInputException("Invalid gender. Enter M or F only.");
        }

        if (!Validator::isValidContact(contact)) {
            throw InvalidInputException("Invalid contact. Contact must contain exactly 11 digits.");
        }

        if (!Validator::isValidPassword(password)) {
            throw InvalidInputException("Invalid password. Password must be at least 6 characters.");
        }

        if (balance < 0) {
            throw InvalidInputException("Invalid balance. Balance cannot be negative.");
        }

        patients[patientCount].setData(newPatientId,name,age,
            gender,contact,password,balance );

        patientCount++;

        FileHandler::savePatients(patients, patientCount);

        cout << "Patient added successfully." << endl;
        cout << "New Patient ID: " << newPatientId << endl;
    }
    catch (HospitalException& e) {
        cout << "Error: " << e.what() << endl;
    }
}

int findPatientIndexById(Patient patients[], int patientCount, int patientId) {
    for (int i = 0; i < patientCount; i++) {
        if (patients[i].getId() == patientId) 
        {
            return i;
        }
    }

    return -1;
}

bool canRemoveDoctor(Doctor doctors[], int doctorIndex,
    Appointment appointments[], int appointmentCount) 
{
    int doctorId = doctors[doctorIndex].getId();

    for (int i = 0; i < appointmentCount; i++) {
        if (appointments[i].getDoctorId() == doctorId &&
            compareText(appointments[i].getStatus(), "pending")) 
        {
            return false;
        }
    }

    return true;
}

void viewAllPatients(Patient patients[], int patientCount) {
    cout << endl;
    cout << " all patients: " << endl;

    if (patientCount == 0) {
        cout << " no patient found: " << endl;
        return;
    }

    for (int i = 0; i < patientCount; i++) {
        patients[i].display();
    }
}

void viewAllAppointments(Appointment appointments[], int appointmentCount)
{
    cout << endl;
    cout << " all appointments: " << endl;

    if (appointmentCount == 0) {
        cout << "No appointments found." << endl;
        return;
    }

    for (int i = 0; i < appointmentCount; i++)
    {
        appointments[i].display();
    }
}

void viewAllBills(Bill bills[], int billCount) {
    cout<< endl;
    cout << " all bills: " << endl;

    if (billCount == 0) {
        cout << " no bills found, " << endl;
        return;
    }

    for (int i = 0; i < billCount; i++) {
        bills[i].display();
    }
}

void addDoctor(Doctor doctors[], int& doctorCount) {
    char name[50];
    char specialization[50];
    char contact[20];
    char password[30];
    float fee;

    cout << endl;
    cout << " add doctors" << endl;

    int newDoctorId = findMaxDoctorId(doctors, doctorCount) + 1;

    cin.ignore();

    cout << "Enter Doc name: ";
    cin.getline(name, 50);

    cout << "Enter Specialization: ";
    cin.getline(specialization, 50);

    cout << "Enter Contact: ";
    cin >> contact;

    cout << "Enter Password: ";
    cin >> password;

    cout << "Enter Fee: ";
    cin >> fee;

    try {
        if (!Validator::isValidContact(contact)) {
            throw InvalidInputException("Invalid contact. Contact must contain exactly 11 digits.");
        }

        if (!Validator::isValidPassword(password)) {
            throw InvalidInputException("Invalid password. Password must be at least 6 characters.");
        }

        if (!Validator::isValidAmount(fee)) {
            throw HospitalException("Invalid fee. Fee must be greater than 0.");
        }

        doctors[doctorCount].setData(newDoctorId, name, specialization, contact, password, fee);
        doctorCount++;

        FileHandler::saveDoctors(doctors, doctorCount);

        cout << "Doctor added successfully." << endl;
        cout << "New Doctor ID: " << newDoctorId << endl;
    }
    catch (HospitalException& e) {
        cout << "Error: " << e.what() << endl;
    }
}

void removeDoctor(Doctor doctors[], int& doctorCount,
    Appointment appointments[], int appointmentCount) {

    int doctorId;
    cout << endl;
    cout << " remove doctor: " << endl;
    viewAllDoctors(doctors, doctorCount);

    cout << " enter Doctor ID to remove: ";
    cin >> doctorId;

    int doctorIndex = findDoctorIndexById(doctors, doctorCount, doctorId);

    if (doctorIndex == -1) {
        cout << " doctor not found." << endl;
        return;
    }

    if (!canRemoveDoctor(doctors, doctorIndex, appointments, appointmentCount)) {
        cout << " doctor cannot be removed because pending appointments exist." << endl;
        return;
    }

    for (int i = doctorIndex; i < doctorCount - 1; i++) {
        doctors[i] = doctors[i + 1];
    }

    doctorCount--;

    FileHandler::saveDoctors(doctors, doctorCount);

    cout << " doctor removed successfully." << endl;
}

void dischargePatient(Patient patients[], int& patientCount) {
    int patientId;
    cout << endl;
    cout << " remove patient: " << endl;
    viewAllPatients(patients, patientCount);

    cout << " enter patient ID to discharge: ";
    cin >> patientId;

    int patientIndex = findPatientIndexById(patients, patientCount, patientId);

    if (patientIndex == -1) {
        cout << " patient not found." << endl;
        return;
    }

    FileHandler::appendDischargedPatient(patients[patientIndex]);

    for (int i = patientIndex; i < patientCount - 1; i++) {
        patients[i] = patients[i + 1];
    }

    patientCount--;

    FileHandler::savePatients(patients, patientCount);

    cout << "Patient discharged successfully." << endl;
}

void viewDischargedPatients() {
    Patient dischargedPatients[100];

    int dischargedCount = FileHandler::loadDischargedPatients(dischargedPatients);

    cout << endl;
    cout << " discharged patients:" << endl;

    if (dischargedCount == 0) {
        cout << "No discharged patients found." << endl;
        return;
    }

    for (int i = 0; i < dischargedCount; i++) {
        dischargedPatients[i].display();
    }
}

void demonstrateStorageTemplate(Patient patients[], int patientCount) {
    Storage<Patient> patientStorage;

    for (int i = 0; i < patientCount; i++) {
        patientStorage.add(patients[i]);
    }
    cout << endl;
    cout << " storage template dem0: patients" << endl;
    patientStorage.displayAll();
}

void adminMenu(Patient patients[], int& patientCount,
    Doctor doctors[], int& doctorCount,
    Appointment appointments[], int appointmentCount,
    Bill bills[], int billCount) {

    int choice;

    do {
        cout << endl;
        cout << "1. View All Patients" << endl;
        cout << "2. Add Patient" << endl;
        cout << "3. View All Doctors" << endl;
        cout << "4. Add Doctor" << endl;
        cout << "5. Remove Doctor" << endl;
        cout << "6. View All Appointments" << endl;
        cout << "7. View All Bills" << endl;
        cout << "8. Discharge Patient" << endl;
        cout << "9. View Discharged Patients" << endl;
        cout << "10. Logout" << endl;
        cout << "11. Storage Template Demo" << endl;
        cin >> choice;

        if (choice == 1) {
            viewAllPatients(patients, patientCount);
        }
        else if (choice == 2) {
            addPatient(patients, patientCount);
        }
        else if (choice == 3) {
            viewAllDoctors(doctors, doctorCount);
        }
        else if (choice == 4) {
            addDoctor(doctors, doctorCount);
        }
        else if (choice == 5) {
            removeDoctor(doctors, doctorCount, appointments, appointmentCount);
        }
        else if (choice == 6) {
            viewAllAppointments(appointments, appointmentCount);
        }
        else if (choice == 7) {
            viewAllBills(bills, billCount);
        }
        else if (choice == 8) {
            dischargePatient(patients, patientCount);
        }
        else if (choice == 9) {
            viewDischargedPatients();
        }
        else if (choice == 10) {
            cout << "Logging out..." << endl;
        }
        else if (choice == 11) {
            demonstrateStorageTemplate(patients, patientCount);
        }
        else {
            cout << "Invalid choice." << endl;
        }
    } while (choice != 10);
}


////////////////////////////////////////////////////////////////////////////////////////////////////////////
using namespace std;
int main()
{

    showWelcomeScreen();

	Patient patients[100];
    Doctor doctors[100];
    Appointment appointments[100];
    Bill bills[100];
    Prescription prescriptions[100];
    Admin admins[10];
    int patientCount = 0;
    int doctorCount = 0;
    int appointmentCount = 0;
    int billCount = 0;
    int prescriptionCount = 0;
    int adminCount = 0;

    try {
        patientCount = FileHandler::loadPatients(patients);
        doctorCount = FileHandler::loadDoctors(doctors);
        appointmentCount = FileHandler::loadAppointments(appointments);
        billCount = FileHandler::loadBills(bills);
        prescriptionCount = FileHandler::loadPrescriptions(prescriptions);
        adminCount = FileHandler::loadAdmins(admins);
    }
    catch (HospitalException& e) {
        cout << "Startup Error: " << e.what() << endl;
        cout << "Program cannot continue because a required file is missing." << endl;
        return 0;
    }

    int choice;

    do {
        choice = showRoleSelectionScreen();

        if (choice == 0) {
            cout << "\nSFML role screen failed. Using console menu." << endl;
            cout << "Login as:" << endl;
            cout << "1. Patient" << endl;
            cout << "2. Doctor" << endl;
            cout << "3. Admin" << endl;
            cout << "4. Exit" << endl;
            cout << "Enter choice: ";
            cin >> choice;
        }

        if (choice == 1) {
            int enteredId;
            char enteredPassword[30];

            if (showLoginScreen("Patient", enteredId, enteredPassword)) {
                int index = checkPatientLogin(patients, patientCount, enteredId, enteredPassword);

                if (index != -1) {
                    patientMenu(patients, index, patientCount,
                        doctors, doctorCount,
                        appointments, appointmentCount,
                        bills, billCount,
                        prescriptions, prescriptionCount);
                }
            }
        }
        else if (choice == 2) {
            int enteredId;
            char enteredPassword[30];

            if (showLoginScreen("Doctor", enteredId, enteredPassword)) {
                int index = checkDoctorLogin(doctors, doctorCount, enteredId, enteredPassword);

                if (index != -1) {
                    doctorMenu(doctors, index,
                        appointments, appointmentCount,
                        prescriptions, prescriptionCount);
                }
            }
        }
        else if (choice == 3) {
            int enteredId;
            char enteredPassword[30];

            if (showLoginScreen("Admin", enteredId, enteredPassword)) {
                int index = checkAdminLogin(admins, adminCount, enteredId, enteredPassword);

                if (index != -1) {
                    adminMenu(patients, patientCount,
                        doctors, doctorCount,
                        appointments, appointmentCount,
                        bills, billCount);
                }
            }
        }
        else if (choice == 4) {
            cout << "Exiting system " << endl;
        }
        else {
            cout << "Invalid choice." << endl;
        }

    } while (choice != 4);


    return 0;
}