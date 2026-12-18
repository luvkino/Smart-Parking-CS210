// fees.cpp
// Member 4 - parking fees, receipt, rates and revenue
// note: all times are in minutes (day*1440 + hour*60 + minute)

#include <iostream>
#include <iomanip>
#include <string>
#include "common.h"
#include "fees.h"
#include "sessions.h"
using namespace std;

// calculates the fee for a session
// rules: price depends on vehicle type, round up to next hour,
// at least 1 hour, and not more than 50 SAR for one day
double calculateFee(ParkingSession s, string vehicleType)
{
    // price for one hour
    double rate;
    if (vehicleType == "Motorcycle")
        rate = 2;
    else if (vehicleType == "Truck")
        rate = 10;
    else
        rate = 5;

    // how many hours to pay for
    long minutes = s.exitTime - s.entryTime;
    int hours = minutes / 60;
    if (minutes % 60 != 0)
        hours = hours + 1;      // if there are extra minutes count them as an hour
    if (hours == 0)
        hours = 1;              // minimum is 1 hour

    // split into full days and the hours left
    int days = hours / 24;
    int hoursLeft = hours % 24;

    double oneDayPrice = 24 * rate;
    if (oneDayPrice > 50)
        oneDayPrice = 50;

    double hoursLeftPrice = hoursLeft * rate;
    if (hoursLeftPrice > 50)
        hoursLeftPrice = 50;

    double fee = days * oneDayPrice + hoursLeftPrice;
    return fee;
}

// discount percent for each campus user category
// نسبة الخصم لكل فئة مستخدم في الجامعة
double getDiscountPercent(string userType)
{
    if (userType == "Student")
        return 50;
    if (userType == "Staff")
        return 25;
    return 0;   // Visitor pays the full price
}

// fee after the user category discount
// الرسوم بعد خصم فئة المستخدم
double calculateFeeForUser(ParkingSession s, string vehicleType, string userType)
{
    double fee = calculateFee(s, vehicleType);
    double discount = getDiscountPercent(userType);
    return fee - fee * discount / 100;
}

// prints the receipt of a session
void printReceipt(ParkingSession s, string vehicleType)
{
    cout << fixed << setprecision(2);
    cout << endl;
    cout << "========= RECEIPT =========" << endl;
    cout << "Session ID: " << s.sessionId << endl;
    cout << "Plate: " << s.plateNumber << " (" << vehicleType << ")" << endl;
    cout << "Space: " << s.spaceNumber << endl;
    cout << "Entry: ";
    formatTime(s.entryTime);
    cout << endl;
    cout << "Exit: ";
    formatTime(s.exitTime);
    cout << endl;
    cout << "Minutes parked: " << s.exitTime - s.entryTime << endl;
    cout << "Total fee: " << s.fee << " SAR" << endl;
    cout << "===========================" << endl;
}

// prints the prices
void showRates()
{
    cout << "------ Rates ------" << endl;
    cout << "Motorcycle: 2 SAR per hour" << endl;
    cout << "Car: 5 SAR per hour" << endl;
    cout << "Truck: 10 SAR per hour" << endl;
    cout << "(rounded up to the hour, minimum 1 hour, max 50 SAR per day)" << endl;
    cout << "Discount: Student 50%, Staff 25%, Visitor 0%" << endl;
}

// adds up the fees of all completed sessions
void showRevenueSummary(ParkingSession sessions[], int sCount)
{
    double total = 0;
    int completed = 0;

    for (int i = 0; i < sCount; i++)
    {
        if (sessions[i].status == "Completed")
        {
            total = total + sessions[i].fee;
            completed++;
        }
    }

    cout << fixed << setprecision(2);
    cout << "Completed sessions: " << completed << endl;
    cout << "Total revenue: " << total << " SAR" << endl;
}
