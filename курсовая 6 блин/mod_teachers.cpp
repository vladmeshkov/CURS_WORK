#include"header.h"
#include"helpers.h"
#include"admins.h"
void teacherMenu(User& teacher) {
    system("cls");
    int choice;
    do {

        cout << "====================================\n";
        cout << "|            МЕНЮ УЧИТЕЛЯ          |\n";
        cout << "====================================\n";
        cout << "| 1. Просмотреть учеников по классу|\n";
        cout << "| 2. Редактировать оценки ученика  |\n";
        cout << "| 0. Выход                         |\n";
        cout << "====================================\n";
        cout << "Выберите: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(256, '\n');
            cout << "Ошибка ввода. Введите число от 0 до 2.\n";
            system("pause");
            continue;
        }

        switch (choice) {
        case 1: {
            string classGroup;
            cout << "Введите класс (например: 10-А): ";
            cin >> classGroup;

            system("cls");
            cout << "Ученики класса " << classGroup
                << " по предмету \"" << getSubjectFullName(teacher.teacherData.subjectCode) << "\":\n";

            cout << "+-----------------------------+-------------------------------+-----------------------------------+---------------+\n";
            cout << "| Логин                       | ФИО                           | Оценки                            | Итоговый балл |\n";
            cout << "+-----------------------------+-------------------------------+-----------------------------------+---------------+\n";
            bool found = false;
            for (int i = 0; i < g_studentCount; ++i) {
                if (g_students[i].studentData.classGroup == classGroup) {
                    const User& student = g_students[i];
                    const SubjectGrades* subject = nullptr;

                    switch (teacher.teacherData.subjectCode) {
                    case SUBJECT_RUSSIAN: subject = &student.studentData.rusLang; break;
                    case SUBJECT_BELARUSIAN: subject = &student.studentData.belLang; break;
                    case SUBJECT_MATH: subject = &student.studentData.math; break;
                    case SUBJECT_PHYSICS: subject = &student.studentData.physics; break;
                    case SUBJECT_INFORMATICS: subject = &student.studentData.informatics; break;
                    }

                    // формируем строку с оценками
                    stringstream gradeStream;
                    string gradeStr;
                    if (subject && subject->count > 0) {
                        for (int j = 0; j < subject->count; ++j) {
                            gradeStream << subject->grades[j];
                            if (j < subject->count - 1) gradeStream << ", ";
                        }
                        gradeStr = gradeStream.str();
                    }
                    else {
                        gradeStr = "Нет оценок";
                    }

                    // рассчитываем средний балл
                    string avgStr;
                    if (subject && subject->count > 0) {
                        double sum = 0;
                        for (int j = 0; j < subject->count; ++j) {
                            sum += subject->grades[j];
                        }
                        double average = sum / subject->count;
                        stringstream avgStream;
                        avgStream << fixed << setprecision(2) << average;
                        avgStr = avgStream.str();
                    }
                    else {
                        avgStr = "-";
                    }

                    // вывод строки
                    cout << "| " << left << setw(28) << student.login
                        << "| " << setw(30) << student.fullName
                        << "| " << setw(34) << gradeStr
                        << "| " << setw(14) << avgStr << "|\n";

                    found = true;
                }
            }
            if (!found) {
                cout << "| Нет учеников в данном классе или по предмету                                                                    |\n";
            }
            cout << "+-----------------------------+-------------------------------+-----------------------------------+---------------+\n";
            system("pause");
            break;
        }



        case 2: {
            string login;
            cout << "Введите логин ученика: ";
            cin >> login;
            bool found = false;
            for (int i = 0; i < g_studentCount; ++i) {
                if (g_students[i].login == login) {
                    editStudentGrades(g_students[i], teacher.teacherData.subjectCode);
                    found = true;
                    break;
                }
            }
            if (!found) {
                cout << "Ученик с таким логином не найден.\n";
                system("pause");
            }
            break;
        }
        case 0:
            cout << "Возврат в главное меню...\n";
            system("pause");
            break;

        default:
            cout << "Неверный выбор! Введите число от 0 до 2.\n";
            system("pause");
        }

    } while (choice != 0);
}
