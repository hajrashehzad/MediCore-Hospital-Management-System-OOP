# MediCore Hospital Management System


## Project Overview

MediCore Hospital Management System is a C++ Object Oriented Programming project. It is designed to manage basic hospital operations for patients, doctors, and admins.

The system allows patients to book appointments, view bills, pay bills, add balance, cancel appointments, and view prescriptions.
Doctors can view appointments, mark appointments as completed, write prescriptions, and view patient medical history.
Admins can manage patients, doctors, appointments, bills, and discharged patients.

The project uses file handling to store data permanently in text files. It also includes SFML based GUI screens for welcome screen, role selection, and login.

---

## Technologies Used

- C++
- Object Oriented Programming
- File Handling
- SFML Graphics Library
- Text Files for data storage

---

## Main Features

### Patient Features

- Patient login
- View profile
- View all doctors
- Book appointment
- Cancel appointment
- View appointments
- View bills
- Pay bills
- Add balance
- View prescriptions and medical history

### Doctor Features

- Doctor login
- View profile
- View all appointments
- View pending appointments
- Mark appointment as completed
- Write prescription
- View patient medical history

### Admin Features

- Admin login
- View all patients
- Add patient
- View all doctors
- Add doctor
- Remove doctor
- View all appointments
- View all bills
- Discharge patient
- View discharged patients
- Storage template demo

---

## SFML GUI Implementation

The project includes SFML based graphical screens.

Implemented SFML screens:

1. Welcome screen
2. Role selection screen
3. Login screen

After login, the main hospital operations are handled through console based menus.
The SFML GUI is connected with the backend login system.

---

## OOP Concepts Used

### Classes and Objects

The project uses multiple classes such as:

- Person
- Patient
- Doctor
- Admin
- Appointment
- Bill
- Prescription
- FileHandler
- Validator
- Storage

### Inheritance

Patient, Doctor, and Admin inherit from the Person class.

### Abstraction

Person is an abstract base class because it contains a pure virtual display function.

### Encapsulation

Class data members are private or protected. Public getter, setter, and display functions are used to access data safely.

### Operator Overloading

The equality operator `==` is overloaded to compare objects using their unique IDs.

### Templates

A template class `Storage<T>` is implemented using:

```cpp
T data[100];
int count;