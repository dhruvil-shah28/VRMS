#ifndef CUSTOMER_H
#define CUSTOMER_H
#include <string>
#include <vector>
#include "Vehicle.h"
using namespace std;

class Customer {
private:
    string name;
    string phoneNumber;
    string licenseNumber;
    vector<Vehicle*> rentedVehicles;
public:
    Customer(string n, string phone, string license);
    void rentVehicle(Vehicle* v, int days);
    void returnVehicle(Vehicle* v);
    void displayDetails();
    string getName();
};
#endif
