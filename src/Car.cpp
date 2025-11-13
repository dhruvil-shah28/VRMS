#include "Car.h"
#include <iostream>
using namespace std;

Car::Car(string company, string model, string regNo, int seats, double rent)
    : Vehicle("Car", company, model, regNo, rent), noOfSeats(seats) {}

void Car::displayDetails() {
    cout<<"Car\t"<<company<<"\t"<< model<<"\t"<<registrationNo
         <<"\tSeats: "<<noOfSeats<< "\tRent/day: "<<rentPerDay
         <<"\tStatus: "<<(isRented ? "Rented" : "Available")<<endl;
}
