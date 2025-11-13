#include "RentalSystem.h"
#include "InvoiceGenerator.h"
#include <iostream>
using namespace std;

void RentalSystem::addVehicle(Vehicle* v) { vehicles.push_back(v); }
void RentalSystem::addCustomer(Customer* c) { customers.push_back(c); }

Vehicle* RentalSystem::findVehicle(string regNo) {
    for (auto v:vehicles)
        if (v->getRegistrationNo() == regNo)
            return v;
    return nullptr;
}
Customer* RentalSystem::findCustomer(string name) {
    for (auto c: customers)
        if (c->getName() == name)
            return c;
    return nullptr;
}
void RentalSystem::rentVehicle(string customerName, string regNo, int days) {
    Vehicle* v=findVehicle(regNo);
    if (!v||v->getIsRented()) {
        cout<< "Vehicle not available!\n";
        return;
    }
    Customer* c=findCustomer(customerName);
    if (!c) {
        cout<<"Customer not found!\n";
        return;
    }
    c->rentVehicle(v, days);
    v->setIsRented(true);
    cout << "\nVehicle rented successfully!\n";
    cout << "Customer: " << customerName
         << "\nVehicle: " << v->getType() << " - " << v->getModel()
         << "\nDays: " << days
         << "\nRate: ₹" << v->getRentPerDay()
         << "\nTotal (approx): ₹" << (v->getRentPerDay() * days) << endl;
}
void RentalSystem::returnVehicle(string customerName, string regNo) {
    Vehicle* v=findVehicle(regNo);
    if (!v||!v->getIsRented()) {
        cout<< "Invalid vehicle!\n";
        return;
    }
    Customer* c=findCustomer(customerName);
    if (!c) {
        cout<<"Customer not found!\n";
        return;
    }
    int days;
    cout<< "Enter number of days rented: ";
    cin>>days;

    c->returnVehicle(v);
    v->setIsRented(false);

    double total = v->getRentPerDay() * days;
    cout << "\nVehicle returned successfully!\n";
    cout << "Customer: " << customerName
         << "\nVehicle: " << v->getType() << " - " << v->getModel()
         << "\nDays: " << days
         << "\nRate: Rs." << v->getRentPerDay()
         << "\nTotal Bill: Rs." << total << endl;


    InvoiceGenerator::generateInvoiceQR(
        customerName,
        v->getType() + " - " + v->getModel(),
        v->getRentPerDay(),
        days,
        total
    );
}
void RentalSystem::displayAvailableVehicles() {
    cout<<"\nType\tCompany\tModel\tRegNo\tRent/day\tStatus\n";
    for (auto v:vehicles)
        v->displayDetails();
}
void RentalSystem::displayAllCustomers() {
    cout<<"\nCustomer Details:\n";
    for (auto c : customers)
        c->displayDetails();
}
