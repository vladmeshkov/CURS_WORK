#pragma once
#include <string>
#include <iostream>
#include <windows.h>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <conio.h>
using namespace std;

// Коды предметов
#define SUBJECT_RUSSIAN 1
#define SUBJECT_BELARUSIAN 2
#define SUBJECT_MATH 3
#define SUBJECT_PHYSICS 4
#define SUBJECT_INFORMATICS 5

const char DELIMITER = '|'; // Разделитель полей в файле
const string adminsFile = "admins.txt";  // Файл для записи админов и учителей
const string studentsFile = "students.txt";  // Файл для записи учеников
const int caesarShift = 13; // Шаг шифра Цезаря

// Структура для хранения оценок по предмету
struct SubjectGrades {
    int* grades=nullptr;
    int count=0;
};

// Данные ученика
struct StudentData {
    SubjectGrades belLang;    // Оценки по белорусскому языку
    SubjectGrades rusLang;    // Оценки по русскому языку
    SubjectGrades math;       // Оценки по математике
    SubjectGrades physics;    // Оценки по физике
    SubjectGrades informatics;// Оценки по информатике
    double average = 0;       // Средний балл
    string classGroup;        // Класс
};

// Данные учителя
struct TeacherData {
    int subjectCode = 0; //Код преподаваемого предмета. По умолчанию 0, код предмета администратор выбирает сам
};

// Основная структура пользователя
struct User {
    string login;             // Логин          
    string password;          // Пароль
    int role;                 // Роль (0 - ученик, 1 - учитель, 2 - администратор)
    int access;               // Режим доступа (0 - доступа нет, 1 - доступ разрешен)
    string fullName;          // ФИО
    StudentData studentData;  // Данные ученика
    TeacherData teacherData;  // Данные учителя
};

extern User* g_admins;  //Глобальный массив для хранения данных об учителях и администраторах
extern int g_adminCount; //Счётчик админов/учителей
extern User* g_students; //Глобальный массив для хранения данных об учениках
extern int g_studentCount; //Счётчик учеников
extern User currentUser; //Даннфе о текущем пользователе