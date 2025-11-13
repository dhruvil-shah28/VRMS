#include "Vehicle.h"
#include <iostream>
using namespace std;

Vehicle::Vehicle(string t, string c, string m, string reg, double rent) {
    type=t;
    company=c;
    model=m;
    registrationNo=reg;
    rentPerDay=rent;
    isRented=false;
}
void Vehicle::displayDetails() {
    cout << type << "\t" << company << "\t" << model << "\t" << registrationNo
         << "\t" << rentPerDay << "\t" << (isRented ? "Rented" : "Available") << endl;
}
bool Vehicle::getIsRented() { return isRented; }
void Vehicle::setIsRented(bool status) { isRented = status; }
string Vehicle::getRegistrationNo() { return registrationNo; }
string Vehicle::getType() { return type; }
string Vehicle::getCompany() { return company; }
string Vehicle::getModel() { return model; }
double Vehicle::getRentPerDay() { return rentPerDay; }
