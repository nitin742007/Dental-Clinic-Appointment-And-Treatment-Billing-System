
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

const int MAX_DENTISTS = 5;
const int MAX_APPOINTMENTS = 50;
const int MAX_TREATMENTS = 10;
const int MAX_VISITS = 50;

class AppointmentException
{
public:
    string message;

    AppointmentException(string msg)
    {
        message = msg;
    }
};

int convertTime(int time)
{
    int hours = time / 100;
    int minutes = time % 100;

    if (hours < 0 || hours > 23 ||
        minutes < 0 || minutes > 59)
        return -1;

    return hours * 60 + minutes;
}

string formatTime(int time)
{
    int hours = time / 60;
    int minutes = time % 60;

    string result = "";

    if (hours < 10)
        result += "0";

    result += to_string(hours);
    result += ":";

    if (minutes < 10)
        result += "0";

    result += to_string(minutes);

    return result;
}

class Treatment
{
private:
    string treatmentName;
    double charge;

public:
    Treatment()
    {
        treatmentName = "Consultation";
        charge = 500;
    }

    Treatment(string name, double amount)
    {
        treatmentName = name;
        charge = amount;
    }

    string getName() const
    {
        return treatmentName;
    }

    double getCharge() const
    {
        return charge;
    }

    Treatment operator+(const Treatment& other) const
    {
        return Treatment(
            treatmentName + " + " + other.treatmentName,
            charge + other.charge
        );
    }

    Treatment& operator+=(const Treatment& other)
    {
        treatmentName += " + " + other.treatmentName;
        charge += other.charge;
        return *this;
    }
};

class Visit
{
private:
    int visitID;
    string patientName;
    int patientAge;
    string appointmentDate;
    int startTime;
    int endTime;

    Treatment treatments[MAX_TREATMENTS];
    int treatmentCount;

public:
    Visit()
    {
        visitID = 0;
        patientName = "";
        patientAge = 0;
        appointmentDate = "";
        startTime = 0;
        endTime = 0;
        treatmentCount = 0;
    }

    Visit(int id, string name, int age,
          string date, int start, int end)
    {
        visitID = id;
        patientName = name;
        patientAge = age;
        appointmentDate = date;
        startTime = start;
        endTime = end;
        treatmentCount = 0;
    }

    int getVisitID() const
    {
        return visitID;
    }

    string getPatientName() const
    {
        return patientName;
    }

    int getPatientAge() const
    {
        return patientAge;
    }

    string getDate() const
    {
        return appointmentDate;
    }

    int getStartTime() const
    {
        return startTime;
    }

    int getEndTime() const
    {
        return endTime;
    }

    void addTreatment(const Treatment& treatment)
    {
        if (treatmentCount < MAX_TREATMENTS)
            treatments[treatmentCount++] = treatment;
        else
            cout << "Treatment limit reached!\n";
    }

    double calculateBill() const
    {
        double total = 0;

        for (int i = 0; i < treatmentCount; i++)
            total += treatments[i].getCharge();

        return total;
    }

    void printBill() const
    {
        cout << "\n========================================\n";
        cout << "           DENTAL CLINIC BILL\n";
        cout << "========================================\n";

        cout << "Visit ID        : " << visitID << endl;
        cout << "Patient Name    : " << patientName << endl;
        cout << "Patient Age     : " << patientAge << endl;
        cout << "Appointment Date: " << appointmentDate << endl;
        cout << "Appointment Time: "
             << formatTime(startTime) << " - "
             << formatTime(endTime) << endl;

        cout << "----------------------------------------\n";
        cout << left << setw(25) << "Treatment"
             << right << setw(12) << "Charge\n";
        cout << "----------------------------------------\n";

        for (int i = 0; i < treatmentCount; i++)
        {
            cout << left << setw(25)
                 << treatments[i].getName();

            cout << right << setw(12)
                 << fixed << setprecision(2)
                 << treatments[i].getCharge() << endl;
        }

        cout << "----------------------------------------\n";
        cout << left << setw(25) << "Total Amount"
             << right << setw(12)
             << calculateBill() << endl;
        cout << "========================================\n";
    }
};

class Dentist
{
private:
    int dentistID;
    string dentistName;
    string specialization;

    Visit appointments[MAX_APPOINTMENTS];
    int appointmentCount;

public:
    Dentist()
    {
        dentistID = 0;
        dentistName = "";
        specialization = "";
        appointmentCount = 0;
    }

    Dentist(int id, string name, string spec)
    {
        dentistID = id;
        dentistName = name;
        specialization = spec;
        appointmentCount = 0;
    }

    int getID() const
    {
        return dentistID;
    }

    string getName() const
    {
        return dentistName;
    }

    string getSpecialization() const
    {
        return specialization;
    }

    bool isAvailable(const Visit& visit) const
    {
        for (int i = 0; i < appointmentCount; i++)
        {
            if (appointments[i].getDate() == visit.getDate())
            {
                int oldStart = appointments[i].getStartTime();
                int oldEnd = appointments[i].getEndTime();

                if (visit.getStartTime() < oldEnd &&
                    visit.getEndTime() > oldStart)
                    return false;
            }
        }

        return true;
    }

    void bookAppointment(const Visit& visit)
    {
        if (appointmentCount >= MAX_APPOINTMENTS)
            throw AppointmentException(
                "Maximum appointment limit reached!");

        if (!isAvailable(visit))
            throw AppointmentException(
                "Appointment time is already booked!");

        appointments[appointmentCount++] = visit;
    }

    void displayDentist() const
    {
        cout << "\nDentist ID     : " << dentistID << endl;
        cout << "Dentist Name   : " << dentistName << endl;
        cout << "Specialization : " << specialization << endl;
    }
};

class Clinic
{
private:
    string clinicName;
    Dentist dentists[MAX_DENTISTS];
    int dentistCount;

    Visit visits[MAX_VISITS];
    int visitCount;

public:
    Clinic()
    {
        clinicName = "Dental Care Clinic";
        dentistCount = 0;
        visitCount = 0;
    }

    Clinic(string name)
    {
        clinicName = name;
        dentistCount = 0;
        visitCount = 0;
    }

    void displayClinicName() const
    {
        cout << "\n========================================\n";
        cout << "Welcome to " << clinicName << endl;
        cout << "========================================\n";
    }

    void addDentist()
    {
        if (dentistCount >= MAX_DENTISTS)
        {
            cout << "Dentist limit reached!\n";
            return;
        }

        int id;
        string name, specialization;

        cout << "\nEnter Dentist ID: ";
        cin >> id;

        for (int i = 0; i < dentistCount; i++)
        {
            if (dentists[i].getID() == id)
            {
                cout << "Dentist ID already exists!\n";
                return;
            }
        }

        cin.ignore(1000, '\n');

        cout << "Enter Dentist Name: ";
        getline(cin, name);

        cout << "Enter Specialization: ";
        getline(cin, specialization);

        dentists[dentistCount++] =
            Dentist(id, name, specialization);

        cout << "Dentist added successfully!\n";
    }

    void displayDentists() const
    {
        if (dentistCount == 0)
        {
            cout << "\nNo dentists available!\n";
            return;
        }

        cout << "\n========== DENTIST DETAILS ==========\n";

        for (int i = 0; i < dentistCount; i++)
            dentists[i].displayDentist();
    }

    int findDentist(int id) const
    {
        for (int i = 0; i < dentistCount; i++)
        {
            if (dentists[i].getID() == id)
                return i;
        }

        return -1;
    }

    void addTreatments(Visit& visit)
    {
        char choice = 'y';

        while (choice == 'y' || choice == 'Y')
        {
            string name;
            double charge;

            cin.ignore(1000, '\n');

            cout << "\nEnter Treatment Name: ";
            getline(cin, name);

            cout << "Enter Treatment Charge: ";
            cin >> charge;

            if (charge < 0)
            {
                cout << "Invalid charge!\n";
                return;
            }

            visit.addTreatment(Treatment(name, charge));

            cout << "Add another treatment? (y/n): ";
            cin >> choice;
        }
    }

    void bookVisit()
    {
        if (dentistCount == 0)
        {
            cout << "Please add a dentist first!\n";
            return;
        }

        if (visitCount >= MAX_VISITS)
        {
            cout << "Maximum visit limit reached!\n";
            return;
        }

        int id, age, dentistID;
        int startInput, endInput;
        string name, date;

        cout << "\nEnter Patient ID: ";
        cin >> id;

        for (int i = 0; i < visitCount; i++)
        {
            if (visits[i].getVisitID() == id)
            {
                cout << "Patient ID already exists!\n";
                return;
            }
        }

        cin.ignore(1000, '\n');

        cout << "Enter Patient Name: ";
        getline(cin, name);

        cout << "Enter Patient Age: ";
        cin >> age;

        if (age <= 0 || age > 120)
        {
            cout << "Invalid patient age!\n";
            return;
        }

        cin.ignore(1000, '\n');

        cout << "Enter Appointment Date (DD-MM-YYYY): ";
        getline(cin, date);

        displayDentists();

        cout << "\nEnter Dentist ID: ";
        cin >> dentistID;

        int dentistIndex = findDentist(dentistID);

        if (dentistIndex == -1)
        {
            cout << "Dentist not found!\n";
            return;
        }

        cout << "Enter Start Time (HHMM): ";
        cin >> startInput;

        cout << "Enter End Time (HHMM): ";
        cin >> endInput;

        int start = convertTime(startInput);
        int end = convertTime(endInput);

        if (start == -1 || end == -1 || end <= start)
        {
            cout << "Invalid appointment time!\n";
            return;
        }

        Visit newVisit(id, name, age, date, start, end);

        addTreatments(newVisit);

        try
        {
            dentists[dentistIndex].bookAppointment(newVisit);

            visits[visitCount++] = newVisit;

            cout << "\nAppointment booked successfully!\n";
            newVisit.printBill();
        }
        catch (const AppointmentException& e)
        {
            cout << "\nAppointment rejected!\n";
            cout << "Reason: " << e.message << endl;
        }
    }

    void displayAppointments() const
    {
        if (visitCount == 0)
        {
            cout << "\nNo appointments booked!\n";
            return;
        }

        cout << "\n========== APPOINTMENT DETAILS ==========\n";

        for (int i = 0; i < visitCount; i++)
        {
            cout << "\nPatient ID   : "
                 << visits[i].getVisitID() << endl;

            cout << "Patient Name : "
                 << visits[i].getPatientName() << endl;

            cout << "Date         : "
                 << visits[i].getDate() << endl;

            cout << "Time         : "
                 << formatTime(visits[i].getStartTime())
                 << " - "
                 << formatTime(visits[i].getEndTime())
                 << endl;
        }
    }

    void displayAllBills() const
    {
        if (visitCount == 0)
        {
            cout << "\nNo bills available!\n";
            return;
        }

        for (int i = 0; i < visitCount; i++)
            visits[i].printBill();
    }

    void searchBill() const
    {
        int id;

        cout << "\nEnter Patient ID: ";
        cin >> id;

        for (int i = 0; i < visitCount; i++)
        {
            if (visits[i].getVisitID() == id)
            {
                visits[i].printBill();
                return;
            }
        }

        cout << "Patient bill not found!\n";
    }

    void operatorOverloadingDemo()
    {
        Treatment t1("Cleaning", 1000);
        Treatment t2("Filling", 1500);
        Treatment t3("Extraction", 2000);

        Treatment combined = t1 + t2;

        cout << "\nUsing operator +\n";
        cout << combined.getName() << endl;
        cout << "Charge: " << combined.getCharge() << endl;

        combined += t3;

        cout << "\nUsing operator +=\n";
        cout << combined.getName() << endl;
        cout << "Charge: " << combined.getCharge() << endl;
    }
};

int main()
{
    cout << fixed << setprecision(2);

    Clinic clinic("Smile Dental Clinic");
    clinic.displayClinicName();

    int choice;

    do
    {
        cout << "\n========== MAIN MENU ==========\n";
        cout << "1. Add Dentist\n";
        cout << "2. Display Dentists\n";
        cout << "3. Book Appointment\n";
        cout << "4. Display Appointments\n";
        cout << "5. Display All Bills\n";
        cout << "6. Search Patient Bill\n";
        cout << "7. Operator Overloading Demo\n";
        cout << "8. Exit\n";
        cout << "==============================\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            clinic.addDentist();
            break;

        case 2:
            clinic.displayDentists();
            break;

        case 3:
            clinic.bookVisit();
            break;

        case 4:
            clinic.displayAppointments();
            break;

        case 5:
            clinic.displayAllBills();
            break;

        case 6:
            clinic.searchBill();
            break;

        case 7:
            clinic.operatorOverloadingDemo();
            break;

        case 8:
            cout << "\nThank you for using Smile Dental Clinic!\n";
            break;

        default:
            cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 8);

    return 0;
} 
