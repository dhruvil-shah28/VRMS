#include "Bike.h"
#include <iostream>
using namespace std;

Bike::Bike(string company, string model, string regNo, double rent)
    : Vehicle("Bike", company, model, regNo, rent) {}

void Bike::displayDetails() {
    cout<<"Bike\t"<<company<<"\t" <<model<<"\t"<< registrationNo
         <<"\tRent/day: "<<rentPerDay
         <<"\tStatus: "<<(isRented ? "Rented" : "Available")<<endl;
}
