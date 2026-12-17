#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <limits>
#include "common.h"
#include "sessions.h"
#include "validation.h"
#include "spaces.h"
#include "vehicles.h"
#include "fees.h"

using namespace std;

const string SESSIONS_FILE = "sessions.txt";
const int FIELDS_PER_SESSION = 7;

int splitLine(const string& line, string parts[], int maxParts)
{
    int count = 0;
    string current;

    for (int i = 0; i < (int)line.length(); i++)
    {
        if (line[i] == '|')
        {
            if (count >= maxParts)
                return -1;

            parts[count] = current;
            count++;
            current.clear();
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

bool parseLong(const string& value, long& result)
{
    if (value.empty())
        return false;

    stringstream input(value);
    input >> result;

    return !input.fail() && input.eof();
}

bool parseDouble(const string& value, double& result)
{
    if (value.empty())
        return false;

    stringstream input(value);
    input >> result;

    return !input.fail() && input.eof();
}

int findSessionBySpace(int spaceNumber, const string& status)
{
    for (int i = sessionCount - 1; i >= 0; i--)
    {
        if (sessions[i].spaceNumber == spaceNumber &&
            sessions[i].status == status)
        {
            return i;
        }
    }

    return -1;
}

void removeSession(int index)
{
    if (index < 0 || index >= sessionCount)
        return;

    for (int i = index; i < sessionCount - 1; i++)
        sessions[i] = sessions[i + 1];

    sessionCount--;
}

long getCurrentTime()
{
    int day = readInt("  Day number (1-31): ", 1, 31);
    int hour = readInt("  Hour (0-23): ", 0, 23);
    int minute = readInt("  Minute (0-59): ", 0, 59);

    return (long)day * 1440 + hour * 60 + minute;
}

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

int findActiveSessionByPlate(string plate)
{
    for (int i = 0; i < sessionCount; i++)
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

int generateSessionId()
{
    int highest = 0;

    for (int i = 0; i < sessionCount; i++)
    {
        if (sessions[i].sessionId > highest)
            highest = sessions[i].sessionId;
    }

    if (highest == numeric_limits<int>::max())
        return -1;

    return highest + 1;
}

void assignVehicleToSpace()
{
    cout << "\n--- Assign Vehicle to Space ---\n";

    if (sessionCount >= MAX_SESSIONS)
    {
        cout << "Error: session storage is full.\n";
        return;
    }

    string plate = readNonEmptyString("Plate number: ");

    if (findVehicleIndex(plate) == -1)
    {
        cout << "Error: this vehicle is not registered.\n";
        return;
    }

    if (findActiveSessionByPlate(plate) != -1)
    {
        cout << "Error: this vehicle already has an assigned or active session.\n";
        return;
    }

    int spaceNumber = readInt("Space number: ", 1, 9999);
    int spaceIndex = findSpaceIndex(spaceNumber);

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

    int newSessionId = generateSessionId();

    if (newSessionId == -1)
    {
        cout << "Error: no more session IDs are available.\n";
        return;
    }

    sessions[sessionCount].sessionId = newSessionId;
    sessions[sessionCount].plateNumber = plate;
    sessions[sessionCount].spaceNumber = spaceNumber;
    sessions[sessionCount].entryTime = 0;
    sessions[sessionCount].exitTime = 0;
    sessions[sessionCount].fee = 0.0;
    sessions[sessionCount].status = "Assigned";
    sessionCount++;

    setSpaceStatus(spaceNumber, "Reserved");

    cout << "Vehicle " << plate << " assigned to space "
         << spaceNumber << ". Session ID: "
         << sessions[sessionCount - 1].sessionId << ".\n";
}

void recordEntry()
{
    cout << "\n--- Record Vehicle Entry ---\n";

    string plate = readNonEmptyString("Plate number: ");
    int index = findActiveSessionByPlate(plate);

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

    setSpaceStatus(sessions[index].spaceNumber, "Occupied");

    cout << "Entry recorded at ";
    formatTime(sessions[index].entryTime);
    cout << " in space " << sessions[index].spaceNumber << ".\n";
}

void recordExit()
{
    cout << "\n--- Record Vehicle Exit ---\n";

    string plate = readNonEmptyString("Plate number: ");
    int index = findActiveSessionByPlate(plate);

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

    cout << "Exit time:\n";
    long exitTime = getCurrentTime();

    while (exitTime < sessions[index].entryTime)
    {
        cout << "Error: exit time cannot be earlier than entry time (";
        formatTime(sessions[index].entryTime);
        cout << "). Please enter the time again.\n";
        exitTime = getCurrentTime();
    }

    sessions[index].exitTime = exitTime;
    sessions[index].fee = calculateFee(sessions[index]);
    sessions[index].status = "Completed";

    printReceipt(sessions[index]);

    if (readYesNo("Release the space now? (y/n): "))
    {
        setSpaceStatus(sessions[index].spaceNumber, "Available");
        cout << "Space " << sessions[index].spaceNumber
             << " is now Available.\n";
    }
    else
    {
        cout << "The space remains Occupied. Use Release Space when ready.\n";
    }
}

void releaseSpace()
{
    cout << "\n--- Release Parking Space ---\n";

    int spaceNumber = readInt("Space number: ", 1, 9999);
    int spaceIndex = findSpaceIndex(spaceNumber);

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
        int assignedIndex = findSessionBySpace(spaceNumber, "Assigned");

        if (assignedIndex == -1)
        {
            cout << "Error: no assignment was found for this reserved space.\n";
            return;
        }

        removeSession(assignedIndex);
        setSpaceStatus(spaceNumber, "Available");

        cout << "The assignment was cancelled. Space "
             << spaceNumber << " is now Available.\n";
    }
    else if (status == "Occupied")
    {
        if (findSessionBySpace(spaceNumber, "Active") != -1)
        {
            cout << "Error: a vehicle is still inside. Record its exit first.\n";
            return;
        }

        if (findSessionBySpace(spaceNumber, "Completed") == -1)
        {
            cout << "Error: no completed session was found for this occupied space.\n";
            return;
        }

        setSpaceStatus(spaceNumber, "Available");
        cout << "Space " << spaceNumber << " has been released.\n";
    }
    else
    {
        cout << "Error: this space has an unknown status.\n";
    }
}

void loadSessions()
{
    sessionCount = 0;

    ifstream file(SESSIONS_FILE.c_str());

    if (!file)
        return;

    string line;
    string parts[FIELDS_PER_SESSION];

    while (sessionCount < MAX_SESSIONS && getline(file, line))
    {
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

        if (sessionId <= 0 || sessionId > numeric_limits<int>::max() ||
            spaceNumber <= 0 || spaceNumber > 9999 ||
            entryTime < 0 || exitTime < 0 || fee < 0 ||
            fee != fee || fee > numeric_limits<double>::max() ||
            parts[1].empty() ||
            (parts[6] != "Assigned" && parts[6] != "Active" &&
             parts[6] != "Completed"))
        {
            continue;
        }

        sessions[sessionCount].sessionId = (int)sessionId;
        sessions[sessionCount].plateNumber = parts[1];
        sessions[sessionCount].spaceNumber = (int)spaceNumber;
        sessions[sessionCount].entryTime = entryTime;
        sessions[sessionCount].exitTime = exitTime;
        sessions[sessionCount].fee = fee;
        sessions[sessionCount].status = parts[6];

        sessionCount++;
    }

    file.close();
}

void saveSessions()
{
    ofstream file(SESSIONS_FILE.c_str());

    if (!file)
    {
        cout << "Error: could not save " << SESSIONS_FILE << ".\n";
        return;
    }

    file << fixed << setprecision(2);

    for (int i = 0; i < sessionCount; i++)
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
