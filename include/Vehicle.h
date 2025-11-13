#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>
using namespace std;

class Vehicle {
protected:
    string type;
    string company;
    string model;
    string registrationNo;
    double rentPerDay;
    bool isRented;

public:
    Vehicle(string t, string c, string m, string reg, double rent);
    virtual void displayDetails();
    bool getIsRented();
    void setIsRented(bool status);
    string getRegistrationNo();
    string getType();
    string getCompany();
    string getModel();
    double getRentPerDay();
    virtual ~Vehicle() {}
};
#endif
