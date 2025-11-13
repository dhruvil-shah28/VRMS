#ifndef RENTALSYSTEM_H
#define RENTALSYSTEM_H

#include <vector>
#include "Vehicle.h"
#include "Car.h"
#include "Bike.h"
#include "Customer.h"
using namespace std;

class RentalSystem {
private:
    vector<Vehicle*> vehicles;
    vector<Customer*> customers;
public:
    void addVehicle(Vehicle* v);
    void addCustomer(Customer* c);
    void rentVehicle(string customerName, string regNo, int days);
    void returnVehicle(string customerName, string regNo);
    void displayAvailableVehicles();
    void displayAllCustomers();
    Vehicle* findVehicle(string regNo);
    Customer* findCustomer(string name);
};
#endif
