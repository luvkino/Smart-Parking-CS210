#ifndef VEHICLES_H
#define VEHICLES_H

#include "common.h"

int findVehicleIndex(Vehicle vehicles[], int vehicleCount, string plate);
void addVehicle(Vehicle vehicles[], int& vehicleCount);
void updateVehicle(Vehicle vehicles[], int vehicleCount);
void deleteVehicle(Vehicle vehicles[], int& vehicleCount, ParkingSession sessions[], int sessionCount);
void showAllVehicles(Vehicle vehicles[], int vehicleCount);
void loadVehicles(Vehicle vehicles[], int& vehicleCount);
void saveVehicles(Vehicle vehicles[], int vehicleCount);

#endif