#include "search.h"
#include "vehicles.h"
#include "validation.h"
#include <iostream>

using namespace std;

// Helper function to print a single vehicle
// دالة مساعدة لطباعة مركبة واحدة
void printVehicle(Vehicle v) {
    cout << "Plate: " << v.plateNumber << " | Type: " << v.type
         << " | User: " << v.userType
         << " | Owner: " << v.ownerName << " | ID: " << v.ownerId << " | Phone: " << v.phone << "\n";
}

// Helper function to print a single parking session
// دالة مساعدة لطباعة جلسة واحدة
void printSession(ParkingSession s) {
    cout << "ID: " << s.sessionId << " | Plate: " << s.plateNumber
         << " | Space: " << s.spaceNumber << " | Status: " << s.status
         << " | Fee: " << s.fee << "\n";
}

// Search for a vehicle by plate number
// البحث عن مركبة برقم اللوحة
void searchVehicleByPlate(Vehicle vehicles[], int vehicleCount) {
    string plate = readNonEmptyString("Enter plate: ");
    int idx = findVehicleIndex(vehicles, vehicleCount, plate);
    if (idx != -1) printVehicle(vehicles[idx]);
    else cout << "Vehicle not found.\n";
}

// Search for vehicles by owner name
// البحث عن مركبات باسم المالك
void searchVehicleByOwner(Vehicle vehicles[], int vehicleCount) {
    string owner = readNonEmptyString("Enter owner name: ");
    bool found = false;
    for (int i = 0; i < vehicleCount; i++) {
        if (vehicles[i].ownerName == owner) {
            printVehicle(vehicles[i]);
            found = true;
        }
    }
    if (!found) cout << "No vehicles found.\n";
}

// Search for vehicles by student / university ID
// البحث عن مركبات بالرقم الجامعي
void searchVehicleByOwnerId(Vehicle vehicles[], int vehicleCount) {
    string id = readNonEmptyString("Enter student/university ID: ");
    bool found = false;
    for (int i = 0; i < vehicleCount; i++) {
        if (vehicles[i].ownerId == id) {
            printVehicle(vehicles[i]);
            found = true;
        }
    }
    if (!found) cout << "No vehicles found.\n";
}

// Search for parking sessions by plate number
// البحث عن جلسات الوقوف برقم اللوحة
void searchSessionsByPlate(ParkingSession sessions[], int sessionCount) {
    string plate = readNonEmptyString("Enter plate: ");
    bool found = false;
    for (int i = 0; i < sessionCount; i++) {
        if (sessions[i].plateNumber == plate) {
            printSession(sessions[i]);
            found = true;
        }
    }
    if (!found) cout << "No sessions found.\n";
}

// Search for a parking session by session ID
// البحث عن جلسة برقم الجلسة
void searchSessionById(ParkingSession sessions[], int sessionCount) {
    int id = readInt("Enter session ID: ", 1, 999999);
    for (int i = 0; i < sessionCount; i++) {
        if (sessions[i].sessionId == id) {
            printSession(sessions[i]);
            return;
        }
    }
    cout << "Session not found.\n";
}

// Search for parking sessions by space number
// البحث عن جلسات برقم الموقف
void searchSessionsBySpace(ParkingSession sessions[], int sessionCount) {
    int space = readInt("Enter space number: ", 1, MAX_SPACES);
    bool found = false;
    for (int i = 0; i < sessionCount; i++) {
        if (sessions[i].spaceNumber == space) {
            printSession(sessions[i]);
            found = true;
        }
    }
    if (!found) cout << "No sessions found.\n";
}

// Display the search sub-menu
// قائمة البحث الفرعية
void showSearchMenu(Vehicle vehicles[], int vehicleCount, ParkingSession sessions[], int sessionCount) {
    while (true) {
        cout << "\n--- Search Menu ---\n"
             << "1. Vehicle by Plate   2. Vehicle by Owner\n"
             << "3. Sessions by Plate  4. Session by ID   5. Sessions by Space\n"
             << "6. Vehicle by Student/University ID   0. Back\n";
        int c = readInt("Choice: ", 0, 6);
        if (c == 0) break;
        else if (c == 1) searchVehicleByPlate(vehicles, vehicleCount);
        else if (c == 2) searchVehicleByOwner(vehicles, vehicleCount);
        else if (c == 3) searchSessionsByPlate(sessions, sessionCount);
        else if (c == 4) searchSessionById(sessions, sessionCount);
        else if (c == 5) searchSessionsBySpace(sessions, sessionCount);
        else if (c == 6) searchVehicleByOwnerId(vehicles, vehicleCount);
    }
}
