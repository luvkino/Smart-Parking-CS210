// session_records.h
// Member 4 - show, update and delete parking sessions
#ifndef SESSION_RECORDS_H
#define SESSION_RECORDS_H

#include "common.h"

int findSession(ParkingSession sessions[], int sCount, int id);
void showSession(ParkingSession s);
void showAllSessions(ParkingSession sessions[], int sCount);
void showActiveSessions(ParkingSession sessions[], int sCount);
void updateSession(ParkingSession sessions[], int sCount, Vehicle vehicles[], int vCount);
void deleteSession(ParkingSession sessions[], int& sCount);

#endif
