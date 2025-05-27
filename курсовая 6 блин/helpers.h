#pragma once
#include"header.h"
extern bool isLoginUnique(const string& login);
extern bool isLoginValid(const string& login);
extern bool isPasswordValid(const string& password);
extern string getSubjectFullName(int subjectCode);
extern bool isStudentFullNameValid(const string& fullName);
extern bool isClassFormatValid(const string& classGroup);
extern bool isFullNameValidTeacher(const string& fullName);
extern string inputPasswordMasked();
extern int safeInput(int minValue, int maxValue);
extern string caesarEncrypt(const string& text, int shift);
