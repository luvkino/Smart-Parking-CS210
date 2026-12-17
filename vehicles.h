#ifndef VEHICLES_H
#define VEHICLES_H

#include "common.h"

// Find vehicle index by plate number (-1 if not found)
// البحث عن رقم خانة المركبة في المصفوفة
int findVehicleIndex(Vehicle vehicles[], int vehicleCount, string plate);

// Add a new unique vehicle
// إضافة مركبة جديدة
void addVehicle(Vehicle vehicles[], int& vehicleCount);

// Update an existing vehicle's data
// تعديل بيانات مركبة موجودة
void updateVehicle(Vehicle vehicles[], int vehicleCount);

// Delete a vehicle if it has no active session
// حذف مركبة إذا لم تكن مرتبطة بجلسة نشطة
void deleteVehicle(Vehicle vehicles[], int& vehicleCount, ParkingSession sessions[], int sessionCount);

// Display all registered vehicles
// عرض جميع المركبات المسجلة
void showAllVehicles(Vehicle vehicles[], int vehicleCount);

// Load vehicles from vehicles.txt
// قراءة المركبات من ملف vehicles.txt
void loadVehicles(Vehicle vehicles[], int& vehicleCount);

// Save vehicles to vehicles.txt
// حفظ المركبات في ملف vehicles.txt
void saveVehicles(Vehicle vehicles[], int vehicleCount);

#endif
