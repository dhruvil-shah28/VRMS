#ifndef CAR_H
#define CAR_H

#include "Vehicle.h"
using namespace std;

class Car:public Vehicle {
private:
    int noOfSeats;
public:
    Car(string company, string model, string regNo, int seats, double rentPerDay);
    void displayDetails() override;
};
#endif
