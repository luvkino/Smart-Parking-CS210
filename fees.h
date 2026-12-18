// fees.h
// Member 4 - fees and session records
#ifndef FEES_H
#define FEES_H

#include <string>
#include "common.h"
#include "session_records.h"   // so main.cpp can also see the session record functions
using namespace std;

double calculateFee(ParkingSession s, string vehicleType);
void printReceipt(ParkingSession s, string vehicleType);
double getDiscountPercent(string userType);
double calculateFeeForUser(ParkingSession s, string vehicleType, string userType);
void showRates();
void showRevenueSummary(ParkingSession sessions[], int sCount);

#endif
