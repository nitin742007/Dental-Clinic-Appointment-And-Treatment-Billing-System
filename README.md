# Dental Clinic Appointment & Billing System

## About the Project

The Dental Clinic Appointment & Billing System is a simple console-based C++ project.

This project helps a dental clinic manage dentists, patient appointments, treatments, and bills.

It is developed using Object-Oriented Programming (OOP) concepts in C++.

The project is designed for beginners to understand how OOP concepts work in a real-life application.
   
## Features

- Add new dentists
- Display dentist details
- Book patient appointments
- Check appointment time availability
- Add multiple treatments for a patient
- Calculate the total treatment bill
- Display all appointments
- Display all patient bills
- Search a patient's bill using Patient ID
- Demonstrate operator overloading
- Handle appointment errors using exception handling

## Technologies Used

- C++ Programming Language
- Object-Oriented Programming
- Fixed-size arrays
- Console-based interface

## OOP Concepts Used

### 1. Classes and Objects

The project uses classes to organize data and functions.

For example, the `Dentist` class stores dentist information, and objects are created to represent different dentists.

### 2. Encapsulation

Data members are declared as `private`, and public functions are used to access the required information.

### 3. Constructors

The project uses default and parameterized constructors to initialize objects.

### 4. Operator Overloading

The `+` operator combines two treatments.

The `+=` operator adds another treatment to an existing treatment object.

### 5. Exception Handling

A custom exception class is used to handle appointment-related errors.

The program uses `try`, `throw`, and `catch` to reject overlapping appointments.

## Classes Used

### Treatment

This class stores:

- Treatment name
- Treatment charge

It also supports operator overloading.

### Visit

This class stores:

- Patient ID
- Patient name
- Patient age
- Appointment date and time
- Treatments
- Total bill

It calculates and displays the patient's bill.

### Dentist

This class stores dentist information and manages appointments.

It also checks whether a dentist is available at a particular time.

### Clinic

This class manages the complete clinic system.

It allows users to add dentists, book appointments, display appointments, and search patient bills.

## How to Run the Project

### Step 1: Install a C++ Compiler

Install GCC or MinGW on your computer.

You can also use Visual Studio Code with a C++ compiler.

### Step 2: Download the Project

Download or clone this repository from GitHub.

### Step 3: Open the Project

Open the project folder in Visual Studio Code.

### Step 4: Compile the Program

Open the terminal and run:

```bash
g++ DentalClinic.cpp -o DentalClinic
```

### Step 5: Run the Program

On Windows, run:

```bash
.\DentalClinic.exe
```

## How to Use the Project

1. Select the Add Dentist option.
2. Enter the dentist's ID, name, and specialization.
3. Select the Book Appointment option.
4. Enter the patient's details.
5. Select a dentist and enter the appointment date and time.
6. Enter treatment names and their charges.
7. The program calculates the total bill automatically.
8. Use the menu to display appointments or search patient bills.

## Appointment Time Format

The program accepts time in 24-hour format without a colon.

| Time | Input |
|---|---|
| 9:00 AM | 900 |
| 10:30 AM | 1030 |
| 2:00 PM | 1400 |
| 5:30 PM | 1730 |

The program checks whether the selected dentist already has an overlapping appointment on the same date.

## Project Limitations

- The project uses fixed-size arrays.
- A maximum of 5 dentists can be added.
- A maximum of 50 appointments can be stored.
- The project does not use a database.
- Data is not saved permanently after the program closes.
- The project does not have a graphical user interface.

## Learning Outcomes

Through this project, I learned how to:

- Create classes and objects in C++
- Use constructors
- Apply encapsulation
- Use arrays inside classes
- Implement operator overloading
- Handle exceptions
- Create a menu-driven console application
- Apply OOP concepts to a real-life problem

## Conclusion

The Dental Clinic Appointment & Billing System is a beginner-to-intermediate C++ project.

It demonstrates how Object-Oriented Programming can be used to manage dentist information, patient appointments, treatments, and billing in a simple and organized way.

This project helped me improve my understanding of C++ and practical OOP programming.
