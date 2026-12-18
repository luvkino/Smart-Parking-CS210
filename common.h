#ifndef COMMON_H
#define COMMON_H

#include <string>
using namespace std;

const int MAX_SPACES = 100;
const int MAX_VEHICLES = 200;
const int MAX_SESSIONS = 500;

struct ParkingSpace {
    int spaceNumber;
    int floor;
    string type;   // Regular / Disabled / VIP
    string status; // Available / Reserved / Occupied / Maintenance
};

struct Vehicle {
    string plateNumber;
    string type;   // Motorcycle / Car / Truck
    string ownerName;
    string ownerId;   // Student / university ID (digits)
    string phone;
    string userType; // Student / Staff / Visitor
};

struct ParkingSession {
    int sessionId;
    string plateNumber;
    int spaceNumber;
    long entryTime;
    long exitTime;
    double fee;
    string status; // Assigned / Active / Completed
};

#endif