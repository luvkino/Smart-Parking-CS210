#ifndef SESSIONS_H
#define SESSIONS_H

#include "common.h"

// Assign a vehicle to an available parking space
// ربط مركبة بموقف متاح
void assignVehicleToSpace(ParkingSpace spaces[], int spCount, Vehicle vehicles[], int vCount, ParkingSession sessions[], int& sCount);

// Record the entry of an assigned vehicle
// تسجيل دخول مركبة تم ربطها بموقف
void recordEntry(ParkingSpace spaces[], int spCount, ParkingSession sessions[], int sCount);

// Record the exit of a vehicle and calculate its fee
// تسجيل خروج مركبة وحساب الرسوم
void recordExit(ParkingSession sessions[], int sCount, Vehicle vehicles[], int vCount);

// Release a parking space
// تحرير موقف
void releaseSpace(ParkingSpace spaces[], int spCount, ParkingSession sessions[], int& sCount);

// Load sessions from sessions.txt
// قراءة الجلسات من ملف sessions.txt
void loadSessions(ParkingSession sessions[], int& sCount);

// Save sessions to sessions.txt
// حفظ الجلسات في ملف sessions.txt
void saveSessions(ParkingSession sessions[], int sCount);

// Ask the user for a time (day, hour, minute) and return it in minutes
// طلب وقت من المستخدم (يوم، ساعة، دقيقة) وإرجاعه بالدقائق
long getCurrentTime();

// Print a time in minutes as "Day X, HH:MM"
// طباعة الوقت (بالدقائق) بصيغة يوم وساعة ودقيقة
void formatTime(long t);

// Find the Assigned or Active session of a plate (-1 if none)
// البحث عن جلسة Assigned أو Active للوحة (-1 إذا لا توجد)
int findActiveSessionByPlate(ParkingSession sessions[], int sCount, string plate);

// Create a new session ID (-1 if no ID is available)
// إنشاء رقم جلسة جديد (-1 إذا لا يوجد)
int generateSessionId(ParkingSession sessions[], int sCount);

#endif
