#include"header.h"
#include"helpers.h"
#include"grades.h"
#include"students.h"
void studentMenu(User& currentStudent) {
    int choice;
    do {
        system("cls");
        cout << "=====================================\n";
        cout << "|            МЕНЮ УЧЕНИКА           |\n";
        cout << "=====================================\n";
        cout << "| 1. Просмотреть оценки             |\n";
        cout << "| 2. Просмотреть средний балл       |\n";
        cout << "| 3. Список моих учителей           |\n";
        cout << "| 4. Рекомендации по успеваемости   |\n";
        cout << "| 0. Выход                          |\n";
        cout << "=====================================\n";
        cout << "Выберите действие: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            int subChoice;
            do {
                system("cls");
                cout << "=====================================\n";
                cout << "|        ПРОСМОТР ОЦЕНОК            |\n";
                cout << "=====================================\n";
                cout << "| 1. Все предметы                   |\n";
                cout << "| 2. Конкретный предмет             |\n";
                cout << "| 0. Назад                          |\n";
                cout << "=====================================\n";
                cout << "Выберите: ";
                cin >> subChoice;

                switch (subChoice) {
                case 1:
                    cout << "\n============================================\n";
                    cout << "| Предмет           | Оценки               |\n";
                    cout << "--------------------------------------------\n";
                    cout << "| Белорусский язык  | "; printGrades(currentStudent.studentData.belLang); cout << "\n";
                    cout << "| Русский язык      | "; printGrades(currentStudent.studentData.rusLang); cout << "\n";
                    cout << "| Математика        | "; printGrades(currentStudent.studentData.math); cout << "\n";
                    cout << "| Физика            | "; printGrades(currentStudent.studentData.physics); cout << "\n";
                    cout << "| Информатика       | "; printGrades(currentStudent.studentData.informatics); cout << "\n";
                    cout << "============================================\n";
                    system("pause");
                    break;

                case 2: {
                    int subjectCode;
                    cout << "\nВыберите предмет:\n";
                    cout << " 1. Русский язык\n";
                    cout << " 2. Белорусский язык\n";
                    cout << " 3. Математика\n";
                    cout << " 4. Физика\n";
                    cout << " 5. Информатика\n";
                    cout << "Ваш выбор: ";
                    cin >> subjectCode;

                    cout << "\n=========================================\n";
                    cout << "| Предмет           | Оценки            |\n";
                    cout << "-----------------------------------------\n";
                    cout << "| " << left << setw(18) << getSubjectFullName(subjectCode) << "| ";
                    switch (subjectCode) {
                    case SUBJECT_RUSSIAN: printGrades(currentStudent.studentData.rusLang); break;
                    case SUBJECT_BELARUSIAN: printGrades(currentStudent.studentData.belLang); break;
                    case SUBJECT_MATH: printGrades(currentStudent.studentData.math); break;
                    case SUBJECT_PHYSICS: printGrades(currentStudent.studentData.physics); break;
                    case SUBJECT_INFORMATICS: printGrades(currentStudent.studentData.informatics); break;
                    default: cout << "Неверный выбор предмета."; break;
                    }
                    cout << "|\n";
                    cout << "=========================================\n";
                    system("pause");
                    break;
                }

                case 0:
                    break;

                default:
                    cout << "Неверный выбор!\n";
                    system("pause");
                    break;
                }

            } while (subChoice != 0);
            break;
        }
        case 2:
            calculateStudentAverage(currentStudent.studentData);
            cout << "\nВаш средний балл: "
                << fixed << setprecision(2) << currentStudent.studentData.average << endl;
            system("pause");
            break;

        case 3:
            viewTeachersContacts();
            system("pause");
            break;

        case 4:
            showImprovementTips(currentStudent.studentData);
            break;

        case 0:
            cout << "Возврат в главное меню...\n";
            break;

        default:
            cout << "Неверный выбор. Повторите попытку.\n";
            system("pause");
            break;
        }

    } while (choice != 0);
}

// Функция сравнения
bool compareBySubjectCode(const User& a, const User& b) {
    return a.teacherData.subjectCode < b.teacherData.subjectCode;
}

void viewTeachersContacts() {
    if (g_adminCount == 0) {
        cout << "\nНет зарегистрированных преподавателей!\n";
        return;
    }
    // Собираем только учителей во временный вектор
    vector<User> teachers;
    for (int i = 0; i < g_adminCount; ++i) {
        teachers.push_back(g_admins[i]);
    }
    if (teachers.empty()) {
        cout << "\nУчителя не найдены!\n";
        return;
    }
    // Сортировка по subjectCode
    sort(teachers.begin(), teachers.end(), compareBySubjectCode);
    // Заголовок таблицы
    cout << "\n=== КОНТАКТЫ ПРЕПОДАВАТЕЛЕЙ (по всем предметам) ===\n";
    cout << "+--------------------+------------------------------+----------------------+\n";
    cout << "| Логин              | ФИО                          | Предмет              |\n";
    cout << "+--------------------+------------------------------+----------------------+\n";

    for (const auto& teacher : teachers) {
        cout << "| " << left << setw(20) << teacher.login
            << "| " << setw(30) << teacher.fullName
            << "| " << setw(22) << getSubjectFullName(teacher.teacherData.subjectCode) << "|\n";
    }

    cout << "+--------------------+------------------------------+----------------------+\n";
}
void showImprovementTips(const StudentData& studentData) {
    system("cls");
    cout << "=== РЕКОМЕНДАЦИИ ПО УЛУЧШЕНИЮ УСПЕВАЕМОСТИ ===\n\n";

    // Прямо из структуры StudentData
    vector<pair<string, SubjectGrades>> subjects = {
        {"Белорусский язык", studentData.belLang},
        {"Русский язык", studentData.rusLang},
        {"Математика", studentData.math},
        {"Физика", studentData.physics},
        {"Информатика", studentData.informatics}
    };

    bool hasIssues = false;
    // Проходим по всем предметам
    for (const auto& subject : subjects) {
        double avg = calculateSubjectAverage(subject.second);  // используем оценки из SubjectGrades
        if (avg < 6.0 && subject.second.count > 0) {  // Если средний балл ниже 6
            hasIssues = true;
            cout << "- По предмету \"" << subject.first << "\" средний балл: " << fixed << setprecision(2) << avg << "\n";
            cout << "  Рекомендуется больше практиковаться, обращаться за помощью к учителю или посещать дополнительные занятия.\n\n";
        }
    }

    // Если все в порядке
    if (!hasIssues) {
        cout << "У вас нет предметов со средней оценкой ниже 6. Продолжайте в том же духе!\n";
    }

    cout << "\n";
    system("pause");
}



