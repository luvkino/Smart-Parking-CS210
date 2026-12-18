#include "validation.h"
#include <iostream>
#include <cctype>
#include <cstdlib>

using namespace std;

// Read a valid integer within [min, max] and prevent crashes on invalid input
// قراءة رقم صحيح ضمن مدى محدد ومنع تعليق البرنامج عند إدخال حروف أو أرقام خارج النطاق
int readInt(string prompt, int min, int max) {
    string input;
    while (true) {
        cout << prompt;
        if (!getline(cin, input)) exit(0); // input ended / انتهى الإدخال

        if (input.empty()) {
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        bool isNumber = true;
        int start = (input[0] == '-') ? 1 : 0;
        if (start == 1 && input.length() == 1) isNumber = false;

        for (size_t i = start; i < input.length(); i++) {
            if (!isdigit(input[i])) {
                isNumber = false;
                break;
            }
        }

        if (!isNumber) {
            cout << "Invalid input. Numbers only.\n";
            continue;
        }

        // Reject very long numbers so they cannot overflow int
        // رفض الأرقام الطويلة جدًا حتى لا تتجاوز سعة int
        if (input.length() - start > 9) {
            cout << "Number out of range.\n";
            continue;
        }

        int value = atoi(input.c_str());
        if (value >= min && value <= max) {
            return value;
        }
        cout << "Number must be between " << min << " and " << max << ".\n";
    }
}

// Read a valid decimal number within [min, max]
// قراءة رقم عشري ضمن مدى محدد
double readDouble(string prompt, double min, double max) {
    string input;
    while (true) {
        cout << prompt;
        if (!getline(cin, input)) exit(0); // input ended / انتهى الإدخال

        if (input.empty()) {
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        bool isValid = true;
        int dotCount = 0;
        int start = (input[0] == '-') ? 1 : 0;
        if (start == 1 && input.length() == 1) isValid = false;

        for (size_t i = start; i < input.length(); i++) {
            if (input[i] == '.') {
                dotCount++;
                if (dotCount > 1) {
                    isValid = false;
                    break;
                }
            } else if (!isdigit(input[i])) {
                isValid = false;
                break;
            }
        }

        if (!isValid || input == "." || input == "-.") {
            cout << "Invalid decimal number.\n";
            continue;
        }

        // Reject very long numbers so they stay in a safe range
        // رفض الأرقام الطويلة جدًا للبقاء ضمن مدى آمن
        if (input.length() > 15) {
            cout << "Value out of range.\n";
            continue;
        }

        double value = atof(input.c_str());
        if (value >= min && value <= max) {
            return value;
        }
        cout << "Value must be between " << min << " and " << max << ".\n";
    }
}

// Read a non-empty string and block '|' to protect file storage format
// قراءة نص غير فارغ مع منع رمز | حتى لا يخرب حفظ الملفات
string readNonEmptyString(string prompt) {
    string input;
    while (true) {
        cout << prompt;
        if (!getline(cin, input)) exit(0); // input ended / انتهى الإدخال

        bool hasChar = false;
        for (size_t i = 0; i < input.length(); i++) {
            if (!isspace(input[i])) {
                hasChar = true;
                break;
            }
        }

        if (!hasChar) {
            cout << "Input cannot be empty.\n";
        } else if (input.find('|') != string::npos) {
            cout << "Input cannot contain '|'.\n";
        } else {
            return input;
        }
    }
}

// Ask user for yes/no confirmation
// سؤال تأكيد (نعم أو لا)
bool readYesNo(string prompt) {
    while (true) {
        string ans = readNonEmptyString(prompt + " (y/n): ");
        if (ans == "y" || ans == "Y") return true;
        if (ans == "n" || ans == "N") return false;
        cout << "Please enter 'y' or 'n'.\n";
    }
}

// Validate plate format (3 to 10 characters and no '|')
// التحقق من صيغة اللوحة (بين 3 و 10 خانات وبدون رمز |)
bool isValidPlate(string plate) {
    if (plate.length() < 3 || plate.length() > 10) return false;
    if (plate.find('|') != string::npos) return false;
    return true;
}

// Validate phone number (exactly 10 digits)
// التحقق من رقم الجوال (10 أرقام فقط)
bool isValidPhone(string phone) {
    if (phone.length() != 10) return false;
    for (size_t i = 0; i < phone.length(); i++) {
        if (!isdigit(phone[i])) return false;
    }
    return true;
}

// Validate student / university ID (6 to 10 digits)
// التحقق من الرقم الجامعي أو رقم الهوية (من 6 إلى 10 أرقام)
bool isValidOwnerId(string id) {
    if (id.length() < 6 || id.length() > 10) return false;
    for (size_t i = 0; i < id.length(); i++) {
        if (!isdigit(id[i])) return false;
    }
    return true;
}

// Select vehicle type by number to keep naming consistent across the system
// اختيار نوع المركبة برقم لضمان تطابق الاسم في كل النظام
string readVehicleType() {
    cout << "Select Vehicle Type:\n";
    cout << "1. Motorcycle\n";
    cout << "2. Car\n";
    cout << "3. Truck\n";
    int choice = readInt("Choice (1-3): ", 1, 3);

    if (choice == 1) return "Motorcycle";
    if (choice == 2) return "Car";
    return "Truck";
}

// Select the user category by number: Student, Staff or Visitor
// اختيار فئة المستخدم برقم: طالبة أو موظفة أو زائرة
string readUserType() {
    cout << "Select User Category:\n";
    cout << "1. Student\n";
    cout << "2. Staff\n";
    cout << "3. Visitor\n";
    int choice = readInt("Choice (1-3): ", 1, 3);

    if (choice == 1) return "Student";
    if (choice == 2) return "Staff";
    return "Visitor";
}
