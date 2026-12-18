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
    v.userType = readUserType();
    v.ownerName = readNonEmptyString("Enter owner name: ");
    while (true) {
        v.ownerId = readNonEmptyString("Enter student/university ID (6-10 digits): ");
        if (isValidOwnerId(v.ownerId)) break;
        cout << "Invalid ID.\n";
    }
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
    vehicles[idx].userType = readUserType();
    vehicles[idx].ownerName = readNonEmptyString("Enter new owner: ");
    while (true) {
        vehicles[idx].ownerId = readNonEmptyString("Enter new student/university ID: ");
        if (isValidOwnerId(vehicles[idx].ownerId)) break;
        cout << "Invalid ID.\n";
    }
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
             << " | User: " << vehicles[i].userType
             << " | Owner: " << vehicles[i].ownerName
             << " | ID: " << vehicles[i].ownerId
             << " | Phone: " << vehicles[i].phone << "\n";
    }
}

// Split a line by '|' into parts, returns the number of parts
// تقسيم السطر عند الرمز | إلى أجزاء، ويرجع عدد الأجزاء
int vehiclesSplitLine(string line, string parts[], int maxParts) {
    int count = 0;
    string current = "";
    for (int i = 0; i < (int)line.length(); i++) {
        if (line[i] == '|' && count < maxParts - 1) {
            parts[count++] = current;
            current = "";
        } else {
            current += line[i];
        }
    }
    parts[count++] = current;
    return count;
}

// Load vehicles from vehicles.txt using '|' delimiter
// Line format: plate|type|owner|phone|userType|ownerId (the last two are optional)
// قراءة المركبات من ملف vehicles.txt باستخدام الفاصل |
// صيغة السطر: اللوحة|النوع|المالك|الجوال|الفئة|الرقم الجامعي (آخر حقلين اختياريان)
void loadVehicles(Vehicle vehicles[], int& vehicleCount) {
    ifstream file("vehicles.txt");
    if (!file.is_open()) return;
    vehicleCount = 0;
    string line;
    string parts[6];
    while (vehicleCount < MAX_VEHICLES && getline(file, line)) {
        // Remove the extra \r that Windows may add / حذف \r الذي قد يضيفه Windows
        if (!line.empty() && line[line.length() - 1] == '\r') {
            line.erase(line.length() - 1);
        }
        if (line.empty()) continue;

        int n = vehiclesSplitLine(line, parts, 6);
        if (n < 4) continue;   // damaged line / سطر تالف

        Vehicle v;
        v.plateNumber = parts[0];
        v.type = parts[1];
        v.ownerName = parts[2];
        v.phone = parts[3];

        // Use default values if a field is missing or not valid
        // استخدام قيم افتراضية إذا كان الحقل ناقصًا أو غير صحيح
        v.userType = "Visitor";
        if (n >= 5 && (parts[4] == "Student" || parts[4] == "Staff" || parts[4] == "Visitor")) {
            v.userType = parts[4];
        }
        v.ownerId = "0000000";
        if (n >= 6 && isValidOwnerId(parts[5])) {
            v.ownerId = parts[5];
        }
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
             << vehicles[i].phone << "|"
             << vehicles[i].userType << "|"
             << vehicles[i].ownerId << "\n";
    }
    file.close();
}
