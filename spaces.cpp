// spaces.cpp - Parking spaces module (Ziyed)
// ملف إدارة المواقف: إضافة، تعديل، حذف، عرض، تحميل وحفظ

#include "spaces.h"
#include "validation.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdlib>

using namespace std;

const string SPACES_FILE = "spaces.txt";
const int MAX_SPACE_NUMBER = MAX_SPACES; // Space numbers go from 1 to 100 / أرقام المواقف من 1 إلى 100
const int MAX_FLOOR = 20;

// Remove spaces and line breaks from both ends of a text (Ziyed)
// حذف المسافات وفواصل الأسطر من بداية ونهاية النص
string spacesClean(string s) {
    int start = 0;
    int end = (int)s.length() - 1;
    while (start <= end && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r' || s[start] == '\n')) {
        start++;
    }
    while (end >= start && (s[end] == ' ' || s[end] == '\t' || s[end] == '\r' || s[end] == '\n')) {
        end--;
    }
    return s.substr(start, end - start + 1);
}

// Check that a text is not empty and has digits only (Ziyed)
// التحقق أن النص غير فارغ ويحتوي أرقامًا فقط
bool spacesIsDigits(string s) {
    if (s.length() == 0) {
        return false;
    }
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] < '0' || s[i] > '9') {
            return false;
        }
    }
    return true;
}

// Check that the type is Regular, Disabled or VIP (Ziyed)
// التحقق أن النوع Regular أو Disabled أو VIP
bool spacesIsValidType(string type) {
    return type == "Regular" || type == "Disabled" || type == "VIP";
}

// Check that the status is one of the four allowed values (Ziyed)
// التحقق أن الحالة إحدى القيم الأربع المسموحة
bool spacesIsValidStatus(string status) {
    return status == "Available" || status == "Reserved" ||
           status == "Occupied" || status == "Maintenance";
}

// Let the user choose a space type by number (Ziyed)
// اختيار نوع الموقف برقم
string spacesChooseType() {
    cout << "1. Regular\n";
    cout << "2. Disabled\n";
    cout << "3. VIP\n";
    int choice = readInt("Choose type (1-3): ", 1, 3);
    if (choice == 1) {
        return "Regular";
    }
    if (choice == 2) {
        return "Disabled";
    }
    return "VIP";
}

// Print the table header (Ziyed)
// طباعة عنوان الجدول
void spacesPrintHeader() {
    cout << left << setw(8) << "Space#" << setw(7) << "Floor"
         << setw(11) << "Type" << setw(12) << "Status" << "\n";
    cout << "---------------------------------------\n";
}

// Print one parking space as a table row (Ziyed)
// طباعة موقف واحد كسطر في الجدول
void spacesPrintRow(ParkingSpace s) {
    cout << left << setw(8) << s.spaceNumber << setw(7) << s.floor
         << setw(11) << s.type << setw(12) << s.status << "\n";
}

// Find a parking space by its number, returns -1 if not found (Ziyed)
// البحث عن موقف برقمه (يرجع -1 إذا لم يوجد)
int findSpaceIndex(ParkingSpace spaces[], int count, int spaceNum) {
    for (int i = 0; i < count; i++) {
        if (spaces[i].spaceNumber == spaceNum) {
            return i;
        }
    }
    return -1;
}

// Add a new parking space with status Available (Ziyed)
// إضافة موقف جديد بحالة Available
void addParkingSpace(ParkingSpace spaces[], int& count) {
    cout << "\n--- Add New Parking Space ---\n";

    // Stop if the array is full
    // التوقف إذا المصفوفة ممتلئة
    if (count >= MAX_SPACES) {
        cout << "Storage is full.\n";
        return;
    }

    int number = readInt("Space number (1-100): ", 1, MAX_SPACE_NUMBER);

    // Prevent duplicate space numbers
    // منع تكرار رقم الموقف
    if (findSpaceIndex(spaces, count, number) != -1) {
        cout << "Space number " << number << " already exists.\n";
        return;
    }

    int floorNo = readInt("Floor (0-20): ", 0, MAX_FLOOR);
    string type = spacesChooseType();

    spaces[count].spaceNumber = number;
    spaces[count].floor = floorNo;
    spaces[count].type = type;
    spaces[count].status = "Available";
    count++;

    cout << "Parking space added.\n";
}

// Update a parking space (Ziyed)
// تعديل بيانات موقف
void updateParkingSpace(ParkingSpace spaces[], int count) {
    cout << "\n--- Update Parking Space ---\n";

    if (count == 0) {
        cout << "No parking spaces found.\n";
        return;
    }

    int number = readInt("Enter space number to update: ", 1, MAX_SPACE_NUMBER);
    int index = findSpaceIndex(spaces, count, number);
    if (index == -1) {
        cout << "Space not found.\n";
        return;
    }

    spacesPrintHeader();
    spacesPrintRow(spaces[index]);

    cout << "1. Floor\n";
    cout << "2. Type\n";
    cout << "3. Status\n";
    cout << "0. Cancel\n";
    int choice = readInt("What do you want to change? (0-3): ", 0, 3);

    if (choice == 1) {
        spaces[index].floor = readInt("New floor (0-20): ", 0, MAX_FLOOR);
        cout << "Space updated.\n";
    } else if (choice == 2) {
        spaces[index].type = spacesChooseType();
        cout << "Space updated.\n";
    } else if (choice == 3) {
        // Reserved and Occupied are changed only by the parking operations
        // الحالتان Reserved و Occupied تتغيران فقط من عمليات الوقوف
        if (spaces[index].status == "Reserved" || spaces[index].status == "Occupied") {
            cout << "Cannot change status: space is " << spaces[index].status << ".\n";
            return;
        }
        cout << "1. Available\n";
        cout << "2. Maintenance\n";
        int s = readInt("New status (1-2): ", 1, 2);
        if (s == 1) {
            spaces[index].status = "Available";
        } else {
            spaces[index].status = "Maintenance";
        }
        cout << "Space updated.\n";
    }
}

// Delete a parking space (blocked if Reserved or Occupied) (Ziyed)
// حذف موقف (ممنوع إذا كان Reserved أو Occupied)
void deleteParkingSpace(ParkingSpace spaces[], int& count) {
    cout << "\n--- Delete Parking Space ---\n";

    if (count == 0) {
        cout << "No parking spaces found.\n";
        return;
    }

    int number = readInt("Enter space number to delete: ", 1, MAX_SPACE_NUMBER);
    int index = findSpaceIndex(spaces, count, number);
    if (index == -1) {
        cout << "Space not found.\n";
        return;
    }

    if (spaces[index].status == "Occupied" || spaces[index].status == "Reserved") {
        cout << "Cannot delete: space is " << spaces[index].status << ".\n";
        return;
    }

    if (!readYesNo("Confirm delete?")) {
        return;
    }

    // Move the next spaces one step back to fill the gap
    // تحريك المواقف التالية خطوة للخلف لسد الفراغ
    for (int i = index; i < count - 1; i++) {
        spaces[i] = spaces[i + 1];
    }
    count--;

    cout << "Parking space deleted.\n";
}

// Show available spaces (all, or filtered by floor or type) (Ziyed)
// عرض المواقف المتاحة (الكل، أو حسب الدور أو النوع)
void showAvailableSpaces(ParkingSpace spaces[], int count) {
    cout << "\n--- Available Parking Spaces ---\n";

    cout << "1. All available spaces\n";
    cout << "2. Filter by floor\n";
    cout << "3. Filter by type\n";
    int filter = readInt("Choice (1-3): ", 1, 3);

    int floorFilter = 0;
    string typeFilter = "";
    if (filter == 2) {
        floorFilter = readInt("Floor (0-20): ", 0, MAX_FLOOR);
    } else if (filter == 3) {
        typeFilter = spacesChooseType();
    }

    int found = 0;
    spacesPrintHeader();
    for (int i = 0; i < count; i++) {
        if (spaces[i].status != "Available") {
            continue;
        }
        if (filter == 2 && spaces[i].floor != floorFilter) {
            continue;
        }
        if (filter == 3 && spaces[i].type != typeFilter) {
            continue;
        }
        spacesPrintRow(spaces[i]);
        found++;
    }

    if (found == 0) {
        cout << "No available spaces.\n";
    } else {
        cout << "Total available: " << found << "\n";
    }
}

// Show the occupied spaces (and how many are reserved) (Ziyed)
// عرض المواقف المشغولة (وعدد المواقف المحجوزة)
void showOccupiedSpaces(ParkingSpace spaces[], int count) {
    cout << "\n--- Occupied Parking Spaces ---\n";

    int occupied = 0;
    int reserved = 0;
    spacesPrintHeader();
    for (int i = 0; i < count; i++) {
        if (spaces[i].status == "Occupied") {
            spacesPrintRow(spaces[i]);
            occupied++;
        } else if (spaces[i].status == "Reserved") {
            reserved++;
        }
    }

    if (occupied == 0) {
        cout << "No occupied spaces.\n";
    } else {
        cout << "Total occupied: " << occupied << "\n";
    }
    cout << "(Reserved spaces waiting for entry: " << reserved << ")\n";
}

// Search for a parking space by number, floor, type or status (Ziyed)
// البحث عن موقف برقمه أو الدور أو النوع أو الحالة
void searchParkingSpace(ParkingSpace spaces[], int count) {
    cout << "\n--- Search Parking Space ---\n";
    cout << "1. By space number\n";
    cout << "2. By floor\n";
    cout << "3. By type\n";
    cout << "4. By status\n";
    int choice = readInt("Search by (1-4): ", 1, 4);

    int number = 0;
    int floorNo = 0;
    string type = "";
    string status = "";
    if (choice == 1) {
        number = readInt("Space number (1-100): ", 1, MAX_SPACE_NUMBER);
    } else if (choice == 2) {
        floorNo = readInt("Floor (0-20): ", 0, MAX_FLOOR);
    } else if (choice == 3) {
        type = spacesChooseType();
    } else {
        cout << "1. Available\n";
        cout << "2. Reserved\n";
        cout << "3. Occupied\n";
        cout << "4. Maintenance\n";
        int s = readInt("Status (1-4): ", 1, 4);
        if (s == 1) {
            status = "Available";
        } else if (s == 2) {
            status = "Reserved";
        } else if (s == 3) {
            status = "Occupied";
        } else {
            status = "Maintenance";
        }
    }

    int found = 0;
    spacesPrintHeader();
    for (int i = 0; i < count; i++) {
        bool match = false;
        if (choice == 1 && spaces[i].spaceNumber == number) {
            match = true;
        } else if (choice == 2 && spaces[i].floor == floorNo) {
            match = true;
        } else if (choice == 3 && spaces[i].type == type) {
            match = true;
        } else if (choice == 4 && spaces[i].status == status) {
            match = true;
        }
        if (match) {
            spacesPrintRow(spaces[i]);
            found++;
        }
    }

    if (found == 0) {
        cout << "No parking spaces found.\n";
    } else {
        cout << "Found: " << found << "\n";
    }
}

// Show all parking spaces with a short summary (Ziyed)
// عرض جميع المواقف مع ملخص بسيط
void showAllSpaces(ParkingSpace spaces[], int count) {
    cout << "\n--- All Parking Spaces ---\n";

    if (count == 0) {
        cout << "No parking spaces found.\n";
        return;
    }

    int available = 0;
    int reserved = 0;
    int occupied = 0;
    int maintenance = 0;

    spacesPrintHeader();
    for (int i = 0; i < count; i++) {
        spacesPrintRow(spaces[i]);
        if (spaces[i].status == "Available") {
            available++;
        } else if (spaces[i].status == "Reserved") {
            reserved++;
        } else if (spaces[i].status == "Occupied") {
            occupied++;
        } else if (spaces[i].status == "Maintenance") {
            maintenance++;
        }
    }

    cout << "Total: " << count << " | Available: " << available
         << " | Reserved: " << reserved << " | Occupied: " << occupied
         << " | Maintenance: " << maintenance << "\n";
}

// Load spaces from spaces.txt using '|' between fields (Ziyed)
// قراءة المواقف من ملف spaces.txt باستخدام الفاصل |
void loadSpaces(ParkingSpace spaces[], int& count) {
    count = 0;

    ifstream file(SPACES_FILE.c_str());
    if (!file.is_open()) {
        return;
    }

    int skipped = 0;
    string fNumber, fFloor, fType, fStatus;

    // Each line: number|floor|type|status
    // كل سطر: الرقم|الدور|النوع|الحالة
    while (getline(file, fNumber, '|')) {
        fFloor = "";
        fType = "";
        fStatus = "";
        getline(file, fFloor, '|');
        getline(file, fType, '|');
        getline(file, fStatus);

        fNumber = spacesClean(fNumber);
        fFloor = spacesClean(fFloor);
        fType = spacesClean(fType);
        fStatus = spacesClean(fStatus);

        // Ignore empty lines
        // تجاهل الأسطر الفارغة
        if (fNumber.length() == 0 && fFloor.length() == 0 && fType.length() == 0 && fStatus.length() == 0) {
            continue;
        }

        bool valid = spacesIsDigits(fNumber) && spacesIsDigits(fFloor) &&
                     spacesIsValidType(fType) && spacesIsValidStatus(fStatus);

        int number = 0;
        int floorNo = 0;
        if (valid) {
            number = atoi(fNumber.c_str());
            floorNo = atoi(fFloor.c_str());
            if (number < 1 || number > MAX_SPACE_NUMBER || floorNo > MAX_FLOOR) {
                valid = false;
            }
        }

        // Skip duplicate numbers and stop adding when the array is full
        // تخطي الأرقام المكررة وعدم الإضافة إذا المصفوفة ممتلئة
        if (valid && findSpaceIndex(spaces, count, number) != -1) {
            valid = false;
        }
        if (valid && count >= MAX_SPACES) {
            valid = false;
        }

        if (!valid) {
            skipped++;
            continue;
        }

        spaces[count].spaceNumber = number;
        spaces[count].floor = floorNo;
        spaces[count].type = fType;
        spaces[count].status = fStatus;
        count++;
    }

    file.close();

    if (skipped > 0) {
        cout << "Warning: " << skipped << " invalid line(s) skipped in " << SPACES_FILE << ".\n";
    }
}

// Save spaces to spaces.txt using '|' between fields (Ziyed)
// حفظ المواقف في ملف spaces.txt باستخدام الفاصل |
void saveSpaces(ParkingSpace spaces[], int count) {
    ofstream file(SPACES_FILE.c_str());
    if (!file.is_open()) {
        cout << "Error: cannot open " << SPACES_FILE << " for writing.\n";
        return;
    }

    for (int i = 0; i < count; i++) {
        file << spaces[i].spaceNumber << "|" << spaces[i].floor << "|"
             << spaces[i].type << "|" << spaces[i].status << "\n";
    }

    file.close();
}
