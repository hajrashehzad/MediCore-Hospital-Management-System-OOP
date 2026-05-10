#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include "patient.h"
#include "doctor.h"
#include"appointment.h"
#include "bill.h"
#include "prescription.h"
#include "admin.h"


class FileHandler {
public:
    static int loadPatients(Patient patients[]);
    static void savePatients(Patient patients[], int count);

    static int loadDoctors(Doctor doctors[]);
    static void saveDoctors(Doctor doctors[], int count);

    static int loadAppointments(Appointment appointments[]);
    static void saveAppointments(Appointment appointments[], int count);

    static int loadBills(Bill bills[]);
    static void saveBills(Bill bills[], int count);

    static int loadPrescriptions(Prescription prescriptions[]);
    static void savePrescriptions(Prescription prescriptions[], int count);

    static int loadAdmins(Admin admins[]);
    static void saveAdmins(Admin admins[], int count);

    static void appendDischargedPatient(Patient p);
    static int loadDischargedPatients(Patient patients[]);

    static void writeSecurityLog(const char role[], int enteredId, const char result[]);
};

#endif