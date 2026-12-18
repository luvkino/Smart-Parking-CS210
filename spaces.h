#ifndef SPACES_H
#define SPACES_H

#include "common.h"

// Find a parking space by its number, returns -1 if not found (Ziyed)
// البحث عن موقف برقمه (يرجع -1 إذا لم يوجد)
int findSpaceIndex(ParkingSpace spaces[], int count, int spaceNum);

// Add a new parking space (Ziyed)
// إضافة موقف جديد
void addParkingSpace(ParkingSpace spaces[], int& count);

// Update floor, type or status of a parking space (Ziyed)
// تعديل الدور أو النوع أو الحالة لموقف موجود
void updateParkingSpace(ParkingSpace spaces[], int count);

// Delete a parking space if it is not reserved or occupied (Ziyed)
// حذف موقف إذا لم يكن محجوزًا أو مشغولًا
void deleteParkingSpace(ParkingSpace spaces[], int& count);

// Show only the available parking spaces (Ziyed)
// عرض المواقف المتاحة فقط
void showAvailableSpaces(ParkingSpace spaces[], int count);

// Show the occupied parking spaces (Ziyed)
// عرض المواقف المشغولة
void showOccupiedSpaces(ParkingSpace spaces[], int count);

// Search for a parking space by number, floor, type or status (Ziyed)
// البحث عن موقف برقمه أو الدور أو النوع أو الحالة
void searchParkingSpace(ParkingSpace spaces[], int count);

// Show all parking spaces (Ziyed)
// عرض جميع المواقف
void showAllSpaces(ParkingSpace spaces[], int count);

// Load parking spaces from spaces.txt (Ziyed)
// قراءة المواقف من ملف spaces.txt
void loadSpaces(ParkingSpace spaces[], int& count);

// Save parking spaces to spaces.txt (Ziyed)
// حفظ المواقف في ملف spaces.txt
void saveSpaces(ParkingSpace spaces[], int count);

#endif
