#ifndef VALIDATION_H
#define VALIDATION_H

#include <string>
using namespace std;

// Read a valid integer within [min, max]
// قراءة رقم صحيح ضمن مدى محدد
int readInt(string prompt, int min, int max);

// Read a valid decimal number within [min, max]
// قراءة رقم عشري ضمن مدى محدد
double readDouble(string prompt, double min, double max);

// Read a non-empty string without '|'
// قراءة نص غير فارغ بدون رمز |
string readNonEmptyString(string prompt);

// Ask for yes/no confirmation
// سؤال تأكيد (نعم أو لا)
bool readYesNo(string prompt);

// Validate vehicle plate format
// التحقق من صيغة لوحة المركبة
bool isValidPlate(string plate);

// Validate 10-digit phone number
// التحقق من رقم الجوال (10 أرقام)
bool isValidPhone(string phone);

// Select vehicle type from menu
// اختيار نوع المركبة من القائمة
string readVehicleType();

// Validate student / university ID (6 to 10 digits)
// التحقق من الرقم الجامعي أو رقم الهوية (من 6 إلى 10 أرقام)
bool isValidOwnerId(string id);

// Select user category (Student / Staff / Visitor)
// اختيار فئة المستخدم (طالبة / موظفة / زائرة)
string readUserType();

#endif
