#ifndef VALIDATION_H
#define VALIDATION_H

#include <string>
using namespace std;

int readInt(string prompt, int min, int max);
double readDouble(string prompt, double min, double max);
string readNonEmptyString(string prompt);
bool readYesNo(string prompt);
bool isValidPlate(string plate);
bool isValidPhone(string phone);
string readVehicleType();

#endif