#ifndef SEARCH_H
#define SEARCH_H

#include "common.h"

void searchVehicleByPlate(Vehicle vehicles[], int vehicleCount);
void searchVehicleByOwner(Vehicle vehicles[], int vehicleCount);
void searchSessionsByPlate(ParkingSession sessions[], int sessionCount);
void searchSessionById(ParkingSession sessions[], int sessionCount);
void searchSessionsBySpace(ParkingSession sessions[], int sessionCount);
void showSearchMenu(Vehicle vehicles[], int vehicleCount, ParkingSession sessions[], int sessionCount);

#endif