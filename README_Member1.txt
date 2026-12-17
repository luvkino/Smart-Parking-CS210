SMART PARKING MANAGEMENT SYSTEM - Member 1 files
=================================================

ملفاتي (العضو 1) - ترفع على GitHub:
  spaces.h / spaces.cpp   دوال المواقف: إضافة، تعديل، حذف، عرض، تحميل، حفظ
  main.cpp                القائمة الرئيسية والقوائم الفرعية وربط كل الوحدات
  spaces.txt              بيانات تجريبية (20 موقف)
  common.h                نفس الموجود في GitHub (لا ترفعينه إذا موجود، فقط تأكدي إنه نفس المحتوى)

main.cpp يستخدم ملفات الأعضاء: validation.h (readInt, readNonEmptyString)، vehicles.h، search.h (showSearchMenu)،
sessions.h (العضو 3)، fees.h (العضو 4).

التجميع (يحتاج C++11 بسبب stoi في validation.cpp):
  g++ -std=c++11 main.cpp spaces.cpp vehicles.cpp validation.cpp search.cpp sessions.cpp fees.cpp -o parking

ملفات البيانات (spaces.txt / vehicles.txt / sessions.txt) لازم تكون في نفس المجلد اللي يشتغل منه البرنامج.

اتفاقات مطلوبة من الباقين:
  - العضو 3: حالات الموقف نصًا حرفيًا: "Available" / "Reserved" / "Occupied" / "Maintenance"،
    وحالات الجلسة: "Assigned" / "Active" / "Completed". أرقام المواقف من 1 إلى MAX_SPACES (100).
  - العضو 4: calculateFee لازم تحسب من session.entryTime و session.exitTime اللي تستلمها فقط
    (ولا تقرأ الوقت الحالي بنفسها)، لأن خيار "Calculate current parking fee" يرسل لها نسخة من الجلسة
    وقت الخروج فيها = الوقت الحالي.

كل قائمة تحفظ الملفات بعد أي عملية تغيّر البيانات، وتحفظ مرة أخيرة عند الخروج.
