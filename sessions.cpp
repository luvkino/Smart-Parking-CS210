#include "sessions.h"
#include "validation.h"
#include "spaces.h"
#include "vehicles.h"
#include "fees.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdlib>
#include <climits>

using namespace std;

const string SESSIONS_FILE = "sessions.txt";
const int FIELDS_PER_SESSION = 7;

// Split a line by '|' into parts, returns the number of parts (-1 if too many)
// تقسيم السطر عند الرمز | إلى أجزاء، ويرجع عدد الأجزاء (-1 إذا زادت)
int splitLine(string line, string parts[], int maxParts)
{
    int count = 0;
    string current = "";

    for (int i = 0; i < (int)line.length(); i++)
    {
        if (line[i] == '|')
        {
            if (count >= maxParts)
                return -1;

            parts[count] = current;
            count++;
            current = "";
        }
        else
        {
            current += line[i];
        }
    }

    if (count >= maxParts)
        return -1;

    parts[count] = current;
    return count + 1;
}

// Convert a text of digits to a whole number, returns false if it is not valid
// تحويل نص أرقام إلى رقم صحيح، ويرجع false إذا كان غير صالح
bool parseLong(string value, long& result)
{
    if (value.empty() || value.length() > 18)
        return false;

    for (int i = 0; i < (int)value.length(); i++)
    {
        if (value[i] < '0' || value[i] > '9')
            return false;
    }

    result = atol(value.c_str());
    return true;
}

// Convert a text to a decimal number, returns false if it is not valid
// تحويل نص إلى رقم عشري، ويرجع false إذا كان غير صالح
bool parseDouble(string value, double& result)
{
    if (value.empty() || value.length() > 18)
        return false;

    int dots = 0;
    int digits = 0;

    for (int i = 0; i < (int)value.length(); i++)
    {
        if (value[i] == '.')
            dots++;
        else if (value[i] >= '0' && value[i] <= '9')
            digits++;
        else
            return false;
    }

    if (dots > 1 || digits == 0)
        return false;

    result = atof(value.c_str());
    return true;
}

// Find the last session of a space with the given status (-1 if none)
// البحث عن آخر جلسة لموقف بحالة معينة (-1 إذا لا توجد)
int findSessionBySpace(ParkingSession sessions[], int sCount, int spaceNumber, string status)
{
    for (int i = sCount - 1; i >= 0; i--)
    {
        if (sessions[i].spaceNumber == spaceNumber &&
            sessions[i].status == status)
        {
            return i;
        }
    }

    return -1;
}

// Remove a session from the array
// حذف جلسة من المصفوفة
void removeSession(ParkingSession sessions[], int& sCount, int index)
{
    if (index < 0 || index >= sCount)
        return;

    for (int i = index; i < sCount - 1; i++)
        sessions[i] = sessions[i + 1];

    sCount--;
}

// Ask the user for a time (day, hour, minute) and return it in minutes
// طلب وقت من المستخدم (يوم، ساعة، دقيقة) وإرجاعه بالدقائق
long getCurrentTime()
{
    int day = readInt("  Day number (1-31): ", 1, 31);
    int hour = readInt("  Hour (0-23): ", 0, 23);
    int minute = readInt("  Minute (0-59): ", 0, 59);

    return (long)day * 1440 + hour * 60 + minute;
}

// Print a time in minutes as "Day X, HH:MM"
// طباعة الوقت (بالدقائق) بصيغة يوم وساعة ودقيقة
void formatTime(long t)
{
    int day = (int)(t / 1440);
    int hour = (int)((t % 1440) / 60);
    int minute = (int)(t % 60);

    cout << "Day " << day << ", ";

    if (hour < 10)
        cout << "0";

    cout << hour << ":";

    if (minute < 10)
        cout << "0";

    cout << minute;
}

// Find the Assigned or Active session of a plate (-1 if none)
// البحث عن جلسة Assigned أو Active للوحة (-1 إذا لا توجد)
int findActiveSessionByPlate(ParkingSession sessions[], int sCount, string plate)
{
    for (int i = 0; i < sCount; i++)
    {
        if (sessions[i].plateNumber == plate &&
            (sessions[i].status == "Assigned" ||
             sessions[i].status == "Active"))
        {
            return i;
        }
    }

    return -1;
}

// Create a new session ID (-1 if no ID is available)
// إنشاء رقم جلسة جديد (-1 إذا لا يوجد)
int generateSessionId(ParkingSession sessions[], int sCount)
{
    int highest = 0;

    for (int i = 0; i < sCount; i++)
    {
        if (sessions[i].sessionId > highest)
            highest = sessions[i].sessionId;
    }

    if (highest == INT_MAX)
        return -1;

    return highest + 1;
}

// Assign a vehicle to an available parking space
// ربط مركبة بموقف متاح
void assignVehicleToSpace(ParkingSpace spaces[], int spCount, Vehicle vehicles[], int vCount, ParkingSession sessions[], int& sCount)
{
    cout << "\n--- Assign Vehicle to Space ---\n";

    if (sCount >= MAX_SESSIONS)
    {
        cout << "Error: session storage is full.\n";
        return;
    }

    string plate = readNonEmptyString("Plate number: ");

    if (findVehicleIndex(vehicles, vCount, plate) == -1)
    {
        cout << "Error: this vehicle is not registered.\n";
        return;
    }

    if (findActiveSessionByPlate(sessions, sCount, plate) != -1)
    {
        cout << "Error: this vehicle already has an assigned or active session.\n";
        return;
    }

    int spaceNumber = readInt("Space number: ", 1, MAX_SPACES);
    int spaceIndex = findSpaceIndex(spaces, spCount, spaceNumber);

    if (spaceIndex == -1)
    {
        cout << "Error: parking space not found.\n";
        return;
    }

    if (spaces[spaceIndex].status != "Available")
    {
        cout << "Error: space " << spaceNumber
             << " is not available (status: "
             << spaces[spaceIndex].status << ").\n";
        return;
    }

    int newSessionId = generateSessionId(sessions, sCount);

    if (newSessionId == -1)
    {
        cout << "Error: no more session IDs are available.\n";
        return;
    }

    sessions[sCount].sessionId = newSessionId;
    sessions[sCount].plateNumber = plate;
    sessions[sCount].spaceNumber = spaceNumber;
    sessions[sCount].entryTime = 0;
    sessions[sCount].exitTime = 0;
    sessions[sCount].fee = 0.0;
    sessions[sCount].status = "Assigned";
    sCount++;

    // The space becomes Reserved until the vehicle enters
    // يصبح الموقف Reserved حتى تدخل المركبة
    spaces[spaceIndex].status = "Reserved";

    cout << "Vehicle " << plate << " assigned to space "
         << spaceNumber << ". Session ID: "
         << sessions[sCount - 1].sessionId << ".\n";
}

// Record the entry of an assigned vehicle
// تسجيل دخول مركبة تم ربطها بموقف
void recordEntry(ParkingSpace spaces[], int spCount, ParkingSession sessions[], int sCount)
{
    cout << "\n--- Record Vehicle Entry ---\n";

    string plate = readNonEmptyString("Plate number: ");
    int index = findActiveSessionByPlate(sessions, sCount, plate);

    if (index == -1)
    {
        cout << "Error: no assigned session was found for this vehicle.\n";
        return;
    }

    if (sessions[index].status != "Assigned")
    {
        cout << "Error: this vehicle has already entered.\n";
        return;
    }

    cout << "Entry time:\n";
    sessions[index].entryTime = getCurrentTime();
    sessions[index].status = "Active";

    // The space becomes Occupied
    // يصبح الموقف Occupied
    int spaceIndex = findSpaceIndex(spaces, spCount, sessions[index].spaceNumber);
    if (spaceIndex != -1)
        spaces[spaceIndex].status = "Occupied";

    cout << "Entry recorded at ";
    formatTime(sessions[index].entryTime);
    cout << " in space " << sessions[index].spaceNumber << ".\n";
}

// Record the exit of a vehicle and calculate its fee
// تسجيل خروج مركبة وحساب الرسوم
void recordExit(ParkingSession sessions[], int sCount, Vehicle vehicles[], int vCount)
{
    cout << "\n--- Record Vehicle Exit ---\n";

    string plate = readNonEmptyString("Plate number: ");
    int index = findActiveSessionByPlate(sessions, sCount, plate);

    if (index == -1)
    {
        cout << "Error: no session was found for this vehicle.\n";
        return;
    }

    if (sessions[index].status != "Active")
    {
        cout << "Error: record the vehicle's entry before its exit.\n";
        return;
    }

    int vehicleIndex = findVehicleIndex(vehicles, vCount, plate);
    if (vehicleIndex == -1)
    {
        cout << "Error: this vehicle is not registered.\n";
        return;
    }

    cout << "Exit time:\n";
    long exitTime = getCurrentTime();

    // The exit time cannot be before the entry time
    // وقت الخروج لا يمكن أن يكون قبل وقت الدخول
    while (exitTime < sessions[index].entryTime)
    {
        cout << "Error: exit time cannot be earlier than entry time (";
        formatTime(sessions[index].entryTime);
        cout << "). Please enter the time again.\n";
        exitTime = getCurrentTime();
    }

    sessions[index].exitTime = exitTime;
    sessions[index].fee = calculateFeeForUser(sessions[index], vehicles[vehicleIndex].type, vehicles[vehicleIndex].userType);
    sessions[index].status = "Completed";

    printReceipt(sessions[index], vehicles[vehicleIndex].type);
    cout << "User category: " << vehicles[vehicleIndex].userType
         << " (discount " << (int)getDiscountPercent(vehicles[vehicleIndex].userType) << "%)\n";

    cout << "Use 'Release space' to make space " << sessions[index].spaceNumber
         << " available again.\n";
}

// Release a parking space
// تحرير موقف
void releaseSpace(ParkingSpace spaces[], int spCount, ParkingSession sessions[], int& sCount)
{
    cout << "\n--- Release Parking Space ---\n";

    int spaceNumber = readInt("Space number: ", 1, MAX_SPACES);
    int spaceIndex = findSpaceIndex(spaces, spCount, spaceNumber);

    if (spaceIndex == -1)
    {
        cout << "Error: parking space not found.\n";
        return;
    }

    string status = spaces[spaceIndex].status;

    if (status == "Available")
    {
        cout << "Error: this space is already Available.\n";
    }
    else if (status == "Maintenance")
    {
        cout << "Error: this space is under Maintenance. Change its status from the Spaces menu.\n";
    }
    else if (status == "Reserved")
    {
        // Cancel the assignment that was never used
        // إلغاء الربط الذي لم يُستخدم
        int assignedIndex = findSessionBySpace(sessions, sCount, spaceNumber, "Assigned");

        if (assignedIndex == -1)
        {
            cout << "Error: no assignment was found for this reserved space.\n";
            return;
        }

        removeSession(sessions, sCount, assignedIndex);
        spaces[spaceIndex].status = "Available";

        cout << "The assignment was cancelled. Space "
             << spaceNumber << " is now Available.\n";
    }
    else if (status == "Occupied")
    {
        if (findSessionBySpace(sessions, sCount, spaceNumber, "Active") != -1)
        {
            cout << "Error: a vehicle is still inside. Record its exit first.\n";
            return;
        }

        if (findSessionBySpace(sessions, sCount, spaceNumber, "Completed") == -1)
        {
            cout << "Error: no completed session was found for this occupied space.\n";
            return;
        }

        spaces[spaceIndex].status = "Available";
        cout << "Space " << spaceNumber << " has been released.\n";
    }
    else
    {
        cout << "Error: this space has an unknown status.\n";
    }
}

// Load sessions from sessions.txt
// قراءة الجلسات من ملف sessions.txt
void loadSessions(ParkingSession sessions[], int& sCount)
{
    sCount = 0;

    ifstream file(SESSIONS_FILE.c_str());

    if (!file)
        return;

    string line;
    string parts[FIELDS_PER_SESSION];

    while (sCount < MAX_SESSIONS && getline(file, line))
    {
        // Remove the extra \r that Windows adds at the end of a line
        // حذف الرمز \r الذي يضيفه Windows في نهاية السطر
        if (!line.empty() && line[line.length() - 1] == '\r')
            line.erase(line.length() - 1);

        if (line.empty())
            continue;

        if (splitLine(line, parts, FIELDS_PER_SESSION) != FIELDS_PER_SESSION)
            continue;

        long sessionId;
        long spaceNumber;
        long entryTime;
        long exitTime;
        double fee;

        if (!parseLong(parts[0], sessionId) ||
            !parseLong(parts[2], spaceNumber) ||
            !parseLong(parts[3], entryTime) ||
            !parseLong(parts[4], exitTime) ||
            !parseDouble(parts[5], fee))
        {
            continue;
        }

        if (sessionId <= 0 || sessionId > INT_MAX ||
            spaceNumber <= 0 || spaceNumber > MAX_SPACES ||
            parts[1].empty() ||
            (parts[6] != "Assigned" && parts[6] != "Active" &&
             parts[6] != "Completed"))
        {
            continue;
        }

        sessions[sCount].sessionId = (int)sessionId;
        sessions[sCount].plateNumber = parts[1];
        sessions[sCount].spaceNumber = (int)spaceNumber;
        sessions[sCount].entryTime = entryTime;
        sessions[sCount].exitTime = exitTime;
        sessions[sCount].fee = fee;
        sessions[sCount].status = parts[6];

        sCount++;
    }

    file.close();
}

// Save sessions to sessions.txt
// حفظ الجلسات في ملف sessions.txt
void saveSessions(ParkingSession sessions[], int sCount)
{
    ofstream file(SESSIONS_FILE.c_str());

    if (!file)
    {
        cout << "Error: could not save " << SESSIONS_FILE << ".\n";
        return;
    }

    file << fixed << setprecision(2);

    for (int i = 0; i < sCount; i++)
    {
        file << sessions[i].sessionId << "|"
             << sessions[i].plateNumber << "|"
             << sessions[i].spaceNumber << "|"
             << sessions[i].entryTime << "|"
             << sessions[i].exitTime << "|"
             << sessions[i].fee << "|"
             << sessions[i].status << "\n";
    }

    file.close();
}
