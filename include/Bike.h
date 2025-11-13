#ifndef BIKE_H
#define BIKE_H

#include "Vehicle.h"
using namespace std;

class Bike:public Vehicle {
public:
    Bike(string company, string model, string regNo, double rentPerDay);
    void displayDetails() override;
};
#endif
