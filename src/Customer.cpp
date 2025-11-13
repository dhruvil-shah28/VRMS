#include "Customer.h"
#include <iostream>
using namespace std;

Customer::Customer(string n, string phone, string license) {
    name=n;
    phoneNumber= phone;
    licenseNumber= license;
}
void Customer::rentVehicle(Vehicle* v, int days) {
    rentedVehicles.push_back(v);
    v->setIsRented(true);
    cout<<"Vehicle rented for "<<days<< " days.\n";
}
void Customer::returnVehicle(Vehicle* v) {
    v->setIsRented(false);
    for (size_t i=0; i< rentedVehicles.size(); ++i) {
        if (rentedVehicles[i]==v) {
            rentedVehicles.erase(rentedVehicles.begin()+i);
            break;
        }
    }
    cout<<"Vehicle returned successfully.\n";
}
void Customer::displayDetails() {
    cout <<"Name: "<< name
         <<"\tPhone: "<< phoneNumber
         << "\tLicense: " << licenseNumber
         <<"\tRented Vehicles: "<<rentedVehicles.size()<< endl;
}
string Customer::getName(){return name;}
