// main.cpp - Smart Parking Management System (Ziyed)
// البرنامج الرئيسي: القائمة الرئيسية وربط جميع أجزاء المشروع

#include "common.h"
#include "validation.h"
#include "spaces.h"
#include "vehicles.h"
#include "search.h"
#include "sessions.h"
#include "fees.h"
#include <iostream>

using namespace std;

// Save all data files (Ziyed)
// حفظ جميع ملفات البيانات
void saveAllData(ParkingSpace spaces[], int spCount,
                 Vehicle vehicles[], int vCount,
                 ParkingSession sessions[], int sCount) {
    saveSpaces(spaces, spCount);
    saveVehicles(vehicles, vCount);
    saveSessions(sessions, sCount);
}

// Show the current fee of a vehicle that is parked now (Ziyed)
// عرض الرسوم الحالية لمركبة موقوفة الآن
void estimateFee(ParkingSession sessions[], int sCount, Vehicle vehicles[], int vCount) {
    cout << "\n--- Calculate Current Parking Fee ---\n";

    string plate = readNonEmptyString("Enter plate: ");

    // Find the active session of this plate
    // البحث عن الجلسة النشطة لهذه اللوحة
    int sIndex = -1;
    for (int i = 0; i < sCount; i++) {
        if (sessions[i].plateNumber == plate && sessions[i].status == "Active") {
            sIndex = i;
        }
    }
    if (sIndex == -1) {
        cout << "No active session for this plate.\n";
        return;
    }

    int vIndex = findVehicleIndex(vehicles, vCount, plate);
    if (vIndex == -1) {
        cout << "Vehicle not found.\n";
        return;
    }

    // Ask for the current time (day, hour, minute), like the exit time
    // طلب الوقت الحالي (يوم، ساعة، دقيقة) مثل وقت الخروج
    cout << "Current time:\n";
    long now = getCurrentTime();
    if (now < sessions[sIndex].entryTime) {
        cout << "Current time cannot be earlier than the entry time.\n";
        return;
    }

    // Use a copy so the real session does not change
    // استخدام نسخة حتى لا تتغير الجلسة الأصلية
    ParkingSession temp = sessions[sIndex];
    temp.exitTime = now;

    double fee = calculateFeeForUser(temp, vehicles[vIndex].type, vehicles[vIndex].userType);
    long minutes = temp.exitTime - temp.entryTime;

    cout << "Space: " << temp.spaceNumber << " | Type: " << vehicles[vIndex].type
         << " | User: " << vehicles[vIndex].userType << "\n";
    cout << "Parked for: " << minutes << " minute(s)\n";
    cout << "Current fee: " << fee << " SAR\n";
}

// Parking spaces menu (Ziyed)
// قائمة المواقف
void spacesMenu(ParkingSpace spaces[], int& spCount,
                Vehicle vehicles[], int vCount,
                ParkingSession sessions[], int sCount) {
    int choice;
    do {
        cout << "\n--- Parking Spaces ---\n";
        cout << "1. Add parking space\n";
        cout << "2. Update parking space\n";
        cout << "3. Delete parking space\n";
        cout << "4. Show available spaces\n";
        cout << "5. Show all spaces\n";
        cout << "6. Show occupied spaces\n";
        cout << "7. Search parking space\n";
        cout << "0. Back\n";
        choice = readInt("Choice: ", 0, 7);

        if (choice == 1) {
            addParkingSpace(spaces, spCount);
        } else if (choice == 2) {
            updateParkingSpace(spaces, spCount);
        } else if (choice == 3) {
            deleteParkingSpace(spaces, spCount);
        } else if (choice == 4) {
            showAvailableSpaces(spaces, spCount);
        } else if (choice == 5) {
            showAllSpaces(spaces, spCount);
        } else if (choice == 6) {
            showOccupiedSpaces(spaces, spCount);
        } else if (choice == 7) {
            searchParkingSpace(spaces, spCount);
        }

        // Save after every change
        // الحفظ بعد كل تغيير
        if (choice >= 1 && choice <= 3) {
            saveAllData(spaces, spCount, vehicles, vCount, sessions, sCount);
        }
    } while (choice != 0);
}

// Vehicles menu (Ziyed)
// قائمة المركبات
void vehiclesMenu(ParkingSpace spaces[], int spCount,
                  Vehicle vehicles[], int& vCount,
                  ParkingSession sessions[], int sCount) {
    int choice;
    do {
        cout << "\n--- Vehicles ---\n";
        cout << "1. Add vehicle\n";
        cout << "2. Update vehicle\n";
        cout << "3. Delete vehicle\n";
        cout << "4. Show all vehicles\n";
        cout << "0. Back\n";
        choice = readInt("Choice: ", 0, 4);

        if (choice == 1) {
            addVehicle(vehicles, vCount);
        } else if (choice == 2) {
            updateVehicle(vehicles, vCount);
        } else if (choice == 3) {
            deleteVehicle(vehicles, vCount, sessions, sCount);
        } else if (choice == 4) {
            showAllVehicles(vehicles, vCount);
        }

        if (choice >= 1 && choice <= 3) {
            saveAllData(spaces, spCount, vehicles, vCount, sessions, sCount);
        }
    } while (choice != 0);
}

// Parking operations menu: assign, entry, exit, release (Ziyed)
// قائمة عمليات الوقوف: ربط، دخول، خروج، تحرير
void operationsMenu(ParkingSpace spaces[], int spCount,
                    Vehicle vehicles[], int vCount,
                    ParkingSession sessions[], int& sCount) {
    int choice;
    do {
        cout << "\n--- Parking Operations ---\n";
        cout << "1. Assign vehicle to space\n";
        cout << "2. Record entry\n";
        cout << "3. Record exit\n";
        cout << "4. Release space\n";
        cout << "0. Back\n";
        choice = readInt("Choice: ", 0, 4);

        if (choice == 1) {
            assignVehicleToSpace(spaces, spCount, vehicles, vCount, sessions, sCount);
        } else if (choice == 2) {
            recordEntry(spaces, spCount, sessions, sCount);
        } else if (choice == 3) {
            recordExit(sessions, sCount, vehicles, vCount);
        } else if (choice == 4) {
            releaseSpace(spaces, spCount, sessions, sCount);
        }

        if (choice >= 1 && choice <= 4) {
            saveAllData(spaces, spCount, vehicles, vCount, sessions, sCount);
        }
    } while (choice != 0);
}

// Fees and sessions menu (Ziyed)
// قائمة الرسوم والجلسات
void feesMenu(ParkingSpace spaces[], int spCount,
              Vehicle vehicles[], int vCount,
              ParkingSession sessions[], int& sCount) {
    int choice;
    do {
        cout << "\n--- Fees and Sessions ---\n";
        cout << "1. Calculate current fee\n";
        cout << "2. Show all sessions\n";
        cout << "3. Update session\n";
        cout << "4. Delete session\n";
        cout << "0. Back\n";
        choice = readInt("Choice: ", 0, 4);

        if (choice == 1) {
            estimateFee(sessions, sCount, vehicles, vCount);
        } else if (choice == 2) {
            showAllSessions(sessions, sCount);
        } else if (choice == 3) {
            updateSession(sessions, sCount, vehicles, vCount);
        } else if (choice == 4) {
            deleteSession(sessions, sCount);
        }

        if (choice == 3 || choice == 4) {
            saveAllData(spaces, spCount, vehicles, vCount, sessions, sCount);
        }
    } while (choice != 0);
}

// Main function: load data, show the main menu, save and exit (Ziyed)
// الدالة الرئيسية: تحميل البيانات، عرض القائمة الرئيسية، ثم الحفظ والخروج
int main() {
    ParkingSpace spaces[MAX_SPACES];
    Vehicle vehicles[MAX_VEHICLES];
    ParkingSession sessions[MAX_SESSIONS];
    int spCount = 0;
    int vCount = 0;
    int sCount = 0;

    // Load saved data from the files
    // تحميل البيانات المحفوظة من الملفات
    loadSpaces(spaces, spCount);
    loadVehicles(vehicles, vCount);
    loadSessions(sessions, sCount);

    cout << "=== Smart Campus Parking Management System ===\n";

    int choice;
    do {
        cout << "\n--- Main Menu ---\n";
        cout << "1. Parking spaces\n";
        cout << "2. Vehicles\n";
        cout << "3. Parking operations\n";
        cout << "4. Fees and sessions\n";
        cout << "5. Search\n";
        cout << "0. Save and exit\n";
        choice = readInt("Choice: ", 0, 5);

        if (choice == 1) {
            spacesMenu(spaces, spCount, vehicles, vCount, sessions, sCount);
        } else if (choice == 2) {
            vehiclesMenu(spaces, spCount, vehicles, vCount, sessions, sCount);
        } else if (choice == 3) {
            operationsMenu(spaces, spCount, vehicles, vCount, sessions, sCount);
        } else if (choice == 4) {
            feesMenu(spaces, spCount, vehicles, vCount, sessions, sCount);
        } else if (choice == 5) {
            showSearchMenu(vehicles, vCount, sessions, sCount);
        }
    } while (choice != 0);

    saveAllData(spaces, spCount, vehicles, vCount, sessions, sCount);
    cout << "Data saved. Goodbye!\n";
    return 0;
}
