#ifndef SESSIONS_H
#define SESSIONS_H

#include <string>
#include "common.h"

using namespace std;

void loadSessions();
void saveSessions();

void assignVehicleToSpace();
void recordEntry();
void recordExit();
void releaseSpace();

long getCurrentTime();
void formatTime(long t);

int findActiveSessionByPlate(string plate);
int generateSessionId();

#endif
