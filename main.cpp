#include <iostream>
#include "include/RentalSystem.h"
using namespace std;

int main() {
    RentalSystem system;
    int choice;

    while (true) {
        cout << "\n====== VEHICLE RENTAL MANAGEMENT SYSTEM ======\n";
        cout << "1. Add Vehicle\n2. Add Customer\n3. Rent Vehicle\n4. Return Vehicle\n";
        cout << "5. View All Vehicles\n6. View All Customers\n7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            int typeChoice;
            cout << "1. Car\n2. Bike\nChoose Vehicle Type: ";
            cin >> typeChoice;

            string company, model, regNo;
            double rent;
            cout << "Enter Company: "; cin >> company;
            cout << "Enter Model: "; cin >> model;
            cout << "Enter Registration No: "; cin >> regNo;
            cout << "Enter Rent per Day: "; cin >> rent;

            if (typeChoice == 1) {
                int seats;
                cout << "Enter Number of Seats: "; cin >> seats;
                system.addVehicle(new Car(company, model, regNo, seats, rent));
            } else {
                system.addVehicle(new Bike(company, model, regNo, rent));
            }

            cout << "Vehicle added successfully!\n";
        }

        else if (choice == 2) {
            string name, phone, license;
            cout << "Enter Customer Name: "; cin >> name;
            cout << "Enter Phone Number: "; cin >> phone;
            cout << "Enter License Number: "; cin >> license;
            system.addCustomer(new Customer(name, phone, license));
            cout << "Customer added successfully!\n";
        }

        else if (choice == 3) {
            string name, regNo;
            int days;
            cout << "Enter Customer Name: "; cin >> name;
            cout << "Enter Vehicle Reg No: "; cin >> regNo;
            cout << "Enter Number of Days: "; cin >> days;
            system.rentVehicle(name, regNo, days);
        }

        else if (choice == 4) {
            string name, regNo;
            cout << "Enter Customer Name: "; cin >> name;
            cout << "Enter Vehicle Reg No: "; cin >> regNo;
            system.returnVehicle(name, regNo);
        }

        else if (choice == 5)
            system.displayAvailableVehicles();

        else if (choice == 6)
            system.displayAllCustomers();

        else if (choice == 7)
            break;

        else
            cout << "Invalid choice!\n";
    }

    return 0;
}
