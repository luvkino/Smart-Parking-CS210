#include "vehicles.h"
#include "validation.h"
#include <iostream>
#include <fstream>

using namespace std;

// Find vehicle index in array by plate number (-1 if not found)
// البحث عن رقم خانة المركبة في المصفوفة (-1 إذا لم توجد)
int findVehicleIndex(Vehicle vehicles[], int vehicleCount, string plate) {
    for (int i = 0; i < vehicleCount; i++) {
        if (vehicles[i].plateNumber == plate) return i;
    }
    return -1;
}

// Add a new vehicle and prevent duplicate plate numbers
// إضافة مركبة جديدة مع منع تكرار رقم اللوحة
void addVehicle(Vehicle vehicles[], int& vehicleCount) {
    if (vehicleCount >= MAX_VEHICLES) {
        cout << "Storage is full.\n";
        return;
    }
    Vehicle v;
    while (true) {
        v.plateNumber = readNonEmptyString("Enter plate: ");
        if (!isValidPlate(v.plateNumber)) cout << "Must be 3-10 chars.\n";
        else if (findVehicleIndex(vehicles, vehicleCount, v.plateNumber) != -1) cout << "Already exists.\n";
        else break;
    }
    v.type = readVehicleType();
    v.ownerName = readNonEmptyString("Enter owner name: ");
    while (true) {
        v.phone = readNonEmptyString("Enter phone (10 digits): ");
        if (isValidPhone(v.phone)) break;
        cout << "Invalid phone.\n";
    }
    vehicles[vehicleCount++] = v;
    cout << "Vehicle added.\n";
}

// Update an existing vehicle's information
// تعديل بيانات مركبة موجودة
void updateVehicle(Vehicle vehicles[], int vehicleCount) {
    string plate = readNonEmptyString("Enter plate to update: ");
    int idx = findVehicleIndex(vehicles, vehicleCount, plate);
    if (idx == -1) {
        cout << "Vehicle not found.\n";
        return;
    }
    vehicles[idx].type = readVehicleType();
    vehicles[idx].ownerName = readNonEmptyString("Enter new owner: ");
    while (true) {
        vehicles[idx].phone = readNonEmptyString("Enter new phone: ");
        if (isValidPhone(vehicles[idx].phone)) break;
        cout << "Invalid phone.\n";
    }
    cout << "Vehicle updated.\n";
}

// Delete a vehicle (blocked if it has an Active or Assigned session)
// حذف مركبة (ممنوع إذا كانت في جلسة Active أو Assigned)
void deleteVehicle(Vehicle vehicles[], int& vehicleCount, ParkingSession sessions[], int sessionCount) {
    string plate = readNonEmptyString("Enter plate to delete: ");
    int idx = findVehicleIndex(vehicles, vehicleCount, plate);
    if (idx == -1) {
        cout << "Vehicle not found.\n";
        return;
    }
    // Check if the vehicle is linked to an active or assigned session
    // التحقق مما إذا كانت المركبة مرتبطة بجلسة نشطة أو محجوزة
    for (int i = 0; i < sessionCount; i++) {
        if (sessions[i].plateNumber == plate &&
           (sessions[i].status == "Active" || sessions[i].status == "Assigned")) {
            cout << "Cannot delete: vehicle has an active session.\n";
            return;
        }
    }
    if (!readYesNo("Confirm delete?")) return;

    for (int i = idx; i < vehicleCount - 1; i++) {
        vehicles[i] = vehicles[i + 1];
    }
    vehicleCount--;
    cout << "Vehicle deleted.\n";
}

// Display all registered vehicles
// عرض جميع المركبات المسجلة
void showAllVehicles(Vehicle vehicles[], int vehicleCount) {
    if (vehicleCount == 0) {
        cout << "No vehicles registered.\n";
        return;
    }
    for (int i = 0; i < vehicleCount; i++) {
        cout << i + 1 << ". Plate: " << vehicles[i].plateNumber
             << " | Type: " << vehicles[i].type
             << " | Owner: " << vehicles[i].ownerName
             << " | Phone: " << vehicles[i].phone << "\n";
    }
}

// Load vehicles from vehicles.txt using '|' delimiter
// قراءة المركبات من ملف vehicles.txt باستخدام الفاصل |
void loadVehicles(Vehicle vehicles[], int& vehicleCount) {
    ifstream file("vehicles.txt");
    if (!file.is_open()) return;
    vehicleCount = 0;
    Vehicle v;
    while (vehicleCount < MAX_VEHICLES && getline(file, v.plateNumber, '|')) {
        if (!getline(file, v.type, '|')) break;
        getline(file, v.ownerName, '|');
        getline(file, v.phone);
        vehicles[vehicleCount++] = v;
    }
    file.close();
}

// Save all vehicles to vehicles.txt using '|' delimiter
// حفظ جميع المركبات في ملف vehicles.txt باستخدام الفاصل |
void saveVehicles(Vehicle vehicles[], int vehicleCount) {
    ofstream file("vehicles.txt");
    for (int i = 0; i < vehicleCount; i++) {
        file << vehicles[i].plateNumber << "|"
             << vehicles[i].type << "|"
             << vehicles[i].ownerName << "|"
             << vehicles[i].phone << "\n";
    }
    file.close();
}
