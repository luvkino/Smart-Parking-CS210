// session_records.cpp
// Member 4 - show, update and delete parking sessions

#include <iostream>
#include <iomanip>
#include <string>
#include "common.h"
#include "fees.h"
#include "session_records.h"
#include "validation.h"
#include "vehicles.h"
#include "sessions.h"
using namespace std;

// searches for a session by its ID
// returns the index, or -1 if it is not there
int findSession(ParkingSession sessions[], int sCount, int id)
{
    for (int i = 0; i < sCount; i++)
    {
        if (sessions[i].sessionId == id)
            return i;
    }
    return -1;
}

// prints one session in one line
void showSession(ParkingSession s)
{
    cout << fixed << setprecision(2);
    cout << s.sessionId << " | " << s.plateNumber << " | space " << s.spaceNumber << " | in: ";
    if (s.entryTime == 0)
        cout << "--";
    else
        formatTime(s.entryTime);
    cout << " | out: ";
    if (s.exitTime == 0)
        cout << "--";
    else
        formatTime(s.exitTime);
    cout << " | " << s.fee << " SAR | " << s.status << endl;
}

// prints all the sessions
void showAllSessions(ParkingSession sessions[], int sCount)
{
    if (sCount == 0)
    {
        cout << "No sessions" << endl;
        return;
    }
    for (int i = 0; i < sCount; i++)
    {
        showSession(sessions[i]);
    }
}

// prints only the sessions that are not completed yet
void showActiveSessions(ParkingSession sessions[], int sCount)
{
    for (int i = 0; i < sCount; i++)
    {
        if (sessions[i].status != "Completed")
        {
            showSession(sessions[i]);
        }
    }
}

// lets the user change the space or the times of a completed session
// then the fee is calculated again
void updateSession(ParkingSession sessions[], int sCount, Vehicle vehicles[], int vCount)
{
    int id = readInt("Enter session ID: ", 1, 999999);
    int index = findSession(sessions, sCount, id);

    if (index == -1)
    {
        cout << "Session not found" << endl;
        return;
    }
    if (sessions[index].status != "Completed")
    {
        cout << "You can only update completed sessions" << endl;
        return;
    }

    cout << "1. Change space" << endl;
    cout << "2. Change entry time" << endl;
    cout << "3. Change exit time" << endl;
    int choice = readInt("Choice: ", 1, 3);

    // save the old times in case the new ones are wrong
    long oldEntry = sessions[index].entryTime;
    long oldExit = sessions[index].exitTime;

    if (choice == 1)
    {
        sessions[index].spaceNumber = readInt("New space number: ", 1, MAX_SPACES);
    }
    else if (choice == 2)
    {
        cout << "New entry time:" << endl;
        sessions[index].entryTime = getCurrentTime();
    }
    else
    {
        cout << "New exit time:" << endl;
        sessions[index].exitTime = getCurrentTime();
    }

    // exit has to be after entry
    if (sessions[index].exitTime < sessions[index].entryTime)
    {
        cout << "Exit can't be before entry, nothing was changed" << endl;
        sessions[index].entryTime = oldEntry;
        sessions[index].exitTime = oldExit;
        return;
    }

    // calculate the fee again using the vehicle type
    string type = "Car";
    string userType = "Visitor";
    int vIndex = findVehicleIndex(vehicles, vCount, sessions[index].plateNumber);
    if (vIndex != -1)
    {
        type = vehicles[vIndex].type;
        userType = vehicles[vIndex].userType;
    }

    sessions[index].fee = calculateFeeForUser(sessions[index], type, userType);
    cout << "Session updated:" << endl;
    showSession(sessions[index]);
}

// deletes a completed session (asks first)
void deleteSession(ParkingSession sessions[], int& sCount)
{
    int id = readInt("Enter session ID: ", 1, 999999);
    int index = findSession(sessions, sCount, id);

    if (index == -1)
    {
        cout << "Session not found" << endl;
        return;
    }
    if (sessions[index].status != "Completed")
    {
        cout << "You can only delete completed sessions" << endl;
        return;
    }

    showSession(sessions[index]);
    bool sure = readYesNo("Are you sure?");
    if (sure == false)
    {
        cout << "Not deleted" << endl;
        return;
    }

    // move all the sessions after it one step back
    for (int i = index; i < sCount - 1; i++)
    {
        sessions[i] = sessions[i + 1];
    }
    sCount--;

    cout << "Session deleted" << endl;
}
