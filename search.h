#ifndef SEARCH_H
#define SEARCH_H

#include "common.h"

// Search for a vehicle by plate number
// البحث عن مركبة برقم اللوحة
void searchVehicleByPlate(Vehicle vehicles[], int vehicleCount);

// Search for vehicles by owner name
// البحث عن مركبات باسم المالك
void searchVehicleByOwner(Vehicle vehicles[], int vehicleCount);

// Search for vehicles by student / university ID
// البحث عن مركبات بالرقم الجامعي
void searchVehicleByOwnerId(Vehicle vehicles[], int vehicleCount);

// Search for parking sessions by plate number
// البحث عن جلسات الوقوف برقم اللوحة
void searchSessionsByPlate(ParkingSession sessions[], int sessionCount);

// Search for a parking session by session ID
// البحث عن جلسة برقم الجلسة
void searchSessionById(ParkingSession sessions[], int sessionCount);

// Search for parking sessions by space number
// البحث عن جلسات برقم الموقف
void searchSessionsBySpace(ParkingSession sessions[], int sessionCount);

// Display the search sub-menu
// عرض قائمة البحث الفرعية
void showSearchMenu(Vehicle vehicles[], int vehicleCount, ParkingSession sessions[], int sessionCount);

#endif
