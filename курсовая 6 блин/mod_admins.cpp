#include"header.h"
#include"helpers.h"
#include"grades.h"
#include"admins.h"
void adminMenu() {
    int choice;
    do {
        system("cls");
        cout << "===========================================\n";
        cout << "|        МЕНЮ АДМИНИСТРАТОРА              |\n";
        cout << "===========================================\n";
        cout << "|  1. Управление учителями                |\n";
        cout << "|  2. Управление учениками                |\n";
        cout << "|  3. Подтверждение новых аккаунтов       |\n";
        cout << "|  4. Просмотр данных по классам          |\n";
        cout << "|  5. Сортировка записей                  |\n";
        cout << "|  6. Анализ общей успеваемости           |\n";
        cout << "|  0. Выход                               |\n";
        cout << "===========================================\n";
        cout << "Выберите действие: ";
        choice = safeInput(0, 6);

        switch (choice) {
        case 1:
            cout << "Переход к управлению учителями...\n";
            system("pause");
            manageTeachers();
            break;
        case 2:
            cout << "Переход к управлению учениками...\n";
            system("pause");
            manageStudents();
            break;
        case 3:
            cout << "Переход к подтверждению новых аккаунтов...\n";
            system("pause");
            confirmUsers();
            break;
        case 4:
            cout << "Переход к просмотру данных по классам...\n";
            system("pause");
            viewClassPerformanceMenu();
            break;
        case 5:
            cout << "Переход к сортировке записей...\n";
            system("pause");
            sortRecordsMenu();
            break;
        case 6:
            cout << "Переход к анализу общей успеваемости...\n";
            system("pause");
            analyzePerformance();
            break;
        case 0:
            cout << "Выход из меню администратора...\n";
            system("pause");
            break;
        default:
            cout << "Неверный выбор! Введите число от 0 до 6.\n";
            system("pause");
        }
    } while (choice != 0);
}
void manageTeachers() {
    system("cls");
    int choice;
    do {

        cout << "============================================\n";
        cout << "|         УПРАВЛЕНИЕ УЧИТЕЛЯМИ             |\n";
        cout << "============================================\n";
        cout << "|  1. Просмотр записей учителей            |\n";
        cout << "|  2. Добавить учителя                     |\n";
        cout << "|  3. Редактировать данные учителя         |\n";
        cout << "|  4. Удалить учителя                      |\n";
        cout << "|  0. Назад                                |\n";
        cout << "============================================\n";
        cout << "Выберите действие: ";

        choice=safeInput(0,4);
        switch (choice) {
        case 1:
            cout << "Переход к просмотру всех учителей...\n";
            system("pause");
            viewTeachers();
            break;
        case 2:
            cout << "Переход к добавлению нового учителя...\n";
            system("pause");
            addTeacher();
            break;
        case 3:
            cout << "Переход к редактированию учителя...\n";
            system("pause");
            editTeacher();
            break;
        case 4:
            cout << "Переход к удалению учителя...\n";
            system("pause");
            deleteTeacher();
            break;
        case 0:
            cout << "Возврат в предыдущее меню...\n";
            system("pause");
            break;
        default:
            cout << "Неверный выбор! Введите число от 0 до 4.\n";
        }
    } while (choice != 0);
}
void viewClassPerformanceMenu() {
    system("cls");
    string classGroup;
    do {
        cout << "\nВведите класс для просмотра (например, 10-A): ";
        cin >> classGroup;
    } while (!isClassFormatValid(classGroup));
    viewClassPerformance(classGroup);
}
void confirmUsers() {
    system("cls"); // Очищаем экран

    // Создаем список пользователей, ожидающих подтверждения
    vector<int> pendingUsers;
    for (int i = 0; i < g_studentCount; ++i) {
        if (g_students[i].access == 0) {
            pendingUsers.push_back(i);
        }
    }

    // Если нет пользователей для подтверждения
    if (pendingUsers.empty()) {
        cout << "\nНет пользователей для подтверждения!\n";
        system("pause"); // Ждем нажатия любой клавиши
        return;
    }

    // Основной цикл меню подтверждения
    int currentUser = 0;
    while (currentUser < pendingUsers.size()) {
        system("cls");
        int userIndex = pendingUsers[currentUser];

        // Выводим информацию о текущем пользователе
        cout << "\n=== ПОДТВЕРЖДЕНИЕ РЕГИСТРАЦИЙ ===";
        cout << "\nПользователь " << currentUser + 1 << " из " << pendingUsers.size();
        cout << "\nЛогин: " << g_students[userIndex].login;
        cout << "\nФИО: " << g_students[userIndex].fullName;
        cout << "\nКласс: " << g_students[userIndex].studentData.classGroup;

        // Меню действий
        cout << "\n\n1. Подтвердить регистрацию";
        cout << "\n2. Отклонить регистрацию";
        cout << "\n3. Пропустить";
        cout << "\n0. Выйти из меню подтверждения";
        cout << "\nВыберите действие: ";

        int choice;
        cin >> choice;

        // Обработка выбора
        if (choice == 0) {
            break; // Выход из меню
        }
        else if (choice == 1) {
            // Подтверждаем пользователя
            g_students[userIndex].access = 1;
            cout << "\nПользователь подтвержден!\n";
            currentUser++;
            system("pause");
        }
        else if (choice == 2) {
            // Удаляем пользователя
            for (int i = userIndex; i < g_studentCount - 1; i++) {
                g_students[i] = g_students[i + 1];
            }
            g_studentCount--;

            // Обновляем индексы в pendingUsers
            for (int& index : pendingUsers) {
                if (index > userIndex) index--;
            }
            pendingUsers.erase(pendingUsers.begin() + currentUser);

            cout << "\nПользователь отклонен и удален!\n";
            system("pause");
        }
        else if (choice == 3) {
            // Пропускаем пользователя
            currentUser++;
        }
        else {
            cout << "\nНеверный выбор! Попробуйте снова.\n";
            system("pause");
        }
    }

    cout << "\nЗавершение работы с подтверждением регистраций.\n";
    system("pause");
}
void editStudentGrades(User& student, int subjectCode) {
    if (subjectCode == -1) {
        // Редактирование всех предметов
        for (int code = SUBJECT_BELARUSIAN; code <= SUBJECT_INFORMATICS; code++) {
            editSingleSubjectGrades(student, code);
        }
    }
    else {
        // Редактирование конкретного предмета
        editSingleSubjectGrades(student, subjectCode);
    }
    calculateStudentAverage(student.studentData);
}
void editSingleSubjectGrades(User& student, int subjectCode) {
    SubjectGrades* subject = nullptr;
    string subjectName;

    switch (subjectCode) {
    case SUBJECT_BELARUSIAN:
        subject = &student.studentData.belLang;
        subjectName = "БЕЛОРУССКОМУ ЯЗЫКУ";
        break;
    case SUBJECT_RUSSIAN:
        subject = &student.studentData.rusLang;
        subjectName = "РУССКОМУ ЯЗЫКУ";
        break;
    case SUBJECT_MATH:
        subject = &student.studentData.math;
        subjectName = "МАТЕМАТИКЕ";
        break;
    case SUBJECT_PHYSICS:
        subject = &student.studentData.physics;
        subjectName = "ФИЗИКЕ";
        break;
    case SUBJECT_INFORMATICS:
        subject = &student.studentData.informatics;
        subjectName = "ИНФОРМАТИКЕ";
        break;
    default: return;
    }

    int choice;
    do {
        cout << "\n=== ОЦЕНКИ ПО " << subjectName << " ===";
        cout << "\nТекущие оценки: ";
        printGrades(*subject);

        cout << "\n1. Добавить оценку"
            << "\n2. Удалить оценку"
            << "\n0. Назад"
            << "\nВыберите: ";
        cin >> choice;

        if (choice == 1) {
            int grade;
            cout << "Введите оценку (1-10): ";
            cin >> grade;
            if (grade >= 1 && grade <= 10) {
                addGrade(*subject, grade);
            }
            else {
                cout << "Некорректная оценка!\n";
            }
        }
        else if (choice == 2 && subject->count > 0) {
            int index;
            cout << "Введите индекс оценки (от 0 до" << subject->count - 1 << "): ";
            cin >> index;
            if (index >= 0 && index < subject->count) {
                removeGrade(*subject, index);
            }
            else {
                cout << "Некорректный индекс!\n";
            }
        }
    } while (choice != 0);
}
void sortRecordsMenu() {
    int mode;
    do {
        cout << "\n=== СОРТИРОВКА ЗАПИСЕЙ ==="
            << "\n1. Ученики"
            << "\n2. Учителя"
            << "\n0. Назад"
            << "\nВыберите режим: ";
        mode = safeInput(0, 2);

        switch (mode) {
        case 1:
            sortStudents();
            break;
        case 2:
            sortTeachers();
            break;
        case 0:
            cout << "Выход из меню сортировки\n";
            return;
        }
    } while (true);
}
void sortStudents() {
    cout << "\n=== СОРТИРОВКА УЧЕНИКОВ ==="
        << "\n1. По логину (А-Я)"
        << "\n2. По ФИО (А-Я)"
        << "\n3. По классу"
        << "\n4. По среднему баллу"
        << "\n0. Назад"
        << "\nВыберите: ";
    int choice = safeInput(0, 4);
    if (choice == 0) return;

    for (int i = 0; i < g_studentCount - 1; ++i) {
        for (int j = 0; j < g_studentCount - i - 1; ++j) {
            bool needSwap = false;
            switch (choice) {
            case 1:
                needSwap = g_students[j].login > g_students[j + 1].login;
                break;
            case 2:
                needSwap = g_students[j].fullName > g_students[j + 1].fullName;
                break;
            case 3: {
                string a = g_students[j].studentData.classGroup;
                string b = g_students[j + 1].studentData.classGroup;

                int aNum = stoi(a.substr(0, a.find('-')));
                int bNum = stoi(b.substr(0, b.find('-')));
                char aChar = a[a.find('-') + 1];
                char bChar = b[b.find('-') + 1];

                needSwap = (aNum > bNum) || (aNum == bNum && aChar > bChar);
                break;
            }
            case 4:
                calculateStudentAverage(g_students[j].studentData);
                calculateStudentAverage(g_students[j + 1].studentData);
                needSwap = g_students[j].studentData.average < g_students[j + 1].studentData.average;
                break;
            }

            if (needSwap) swap(g_students[j], g_students[j + 1]);
        }
    }

    cout << "=== ВСЕ УЧЕНИКИ ШКОЛЫ ===\n";
    cout << "+--------------------+------------------------------+--------+-----------+\n";
    cout << "| Логин              | ФИО                          | Класс  | Ср. балл  |\n";
    cout << "+--------------------+------------------------------+--------+-----------+\n";

    for (int i = 0; i < g_studentCount; ++i) {
        const User& student = g_students[i];
        cout << "| " << left << setw(20) << student.login
            << "| " << setw(30) << student.fullName
            << "| " << setw(8) << student.studentData.classGroup
            << "| " << setw(9) << fixed << setprecision(2) << student.studentData.average << "|\n";
    }

    cout << "+--------------------+------------------------------+--------+-----------+\n";
    system("pause");
}
void sortTeachers() {
    cout << "\n=== СОРТИРОВКА УЧИТЕЛЕЙ ==="
        << "\n1. По логину (А-Я)"
        << "\n2. По ФИО (А-Я)"
        << "\n3. По предмету"
        << "\n0. Назад"
        << "\nВыберите: ";
    int choice = safeInput(0, 3);
    if (choice == 0) return;

    for (int i = 0; i < g_adminCount - 1; ++i) {
        for (int j = 0; j < g_adminCount - i - 1; ++j) {
            if (g_admins[j].role == 0 || g_admins[j + 1].role == 0) continue;

            bool needSwap = false;
            switch (choice) {
            case 1:
                needSwap = g_admins[j].login > g_admins[j + 1].login;
                break;
            case 2:
                needSwap = g_admins[j].fullName > g_admins[j + 1].fullName;
                break;
            case 3:
                needSwap = g_admins[j].teacherData.subjectCode > g_admins[j + 1].teacherData.subjectCode;
                break;
            }

            if (needSwap) swap(g_admins[j], g_admins[j + 1]);
        }
    }

    cout << "\n=== ВСЕ УЧИТЕЛЯ ===";
    cout << "\n+-------------------------+-----------------------------------+--------------------+"
        << "\n| Логин                   | ФИО                               | Предмет            |"
        << "\n+-------------------------+-----------------------------------+--------------------+";

    for (int i = 0; i < g_adminCount; ++i) {
        if (g_admins[i].role == 1) {
            cout << "\n| " << left << setw(23) << g_admins[i].login
                << " | " << setw(33) << g_admins[i].fullName
                << " | " << setw(18) << getSubjectFullName(g_admins[i].teacherData.subjectCode) << " |";
        }
    }

    cout << "\n+-------------------------+-----------------------------------+--------------------+\n";
    system("pause");
}
// Структура категории
struct Category {
    string name;
    double minScore;
    vector<User*> students;
};

// Отдельная функция для вывода категории
void printCategory(const Category& category, int mode, const string& targetClass) {
    vector<User*> toShow;
    for (const auto student : category.students) {
        if (mode == 1 || student->studentData.classGroup == targetClass) {
            toShow.push_back(student);
        }
    }
    cout << "\n\n=== " << category.name << " ===";

    if (toShow.empty()) {
        cout << "\nНет учеников в этой категории.";
        return;
    }
    cout << " (" << toShow.size() << ")";
    cout << "\n+------------+----------------------+--------+-------+"
        << "\n| Логин      | ФИО                  | Класс  | Ср.бал|"
        << "\n+------------+----------------------+--------+-------+";

    for (const auto student : toShow) {
        cout << "\n| " << left << setw(10) << student->login
            << " | " << setw(20) << student->fullName
            << " | " << setw(6) << student->studentData.classGroup
            << " | " << fixed << setprecision(2) << setw(5) << student->studentData.average << " |";
    }

    cout << "\n+------------+----------------------+--------+-------+";
}

// Основная функция
void analyzePerformance() {
    Category categories[] = {
        {"Отличники", 9.0, {}},
        {"Хорошисты", 7.0, {}},
        {"Удовлетворительно", 5.0, {}},
        {"Неуспевающие", 0.0, {}}
    };

    // Расчёт средних и распределение
    for (int i = 0; i < g_studentCount; ++i) {
        calculateStudentAverage(g_students[i].studentData);
        double avg = g_students[i].studentData.average;

        for (auto& category : categories) {
            if (avg >= category.minScore) {
                category.students.push_back(&g_students[i]);
                break;
            }
        }
    }

    while (true) {
        system("cls");
        cout << "=== АНАЛИЗ УСПЕВАЕМОСТИ ===\n";
        cout << "1. По всей школе\n";
        cout << "2. По конкретному классу\n";
        cout << "0. Назад\n";
        cout << "Выберите режим: ";
        int mode = safeInput(0, 2);
        string targetClass;

        if (mode == 0) return;

        if (mode == 2) {
            cout << "Введите название класса (например, 10-А): ";
            cin.ignore(); // Очистка символа '\n' после safeInput
            getline(cin, targetClass);
        }

        while (true) {
            cout << "=== ВЫБЕРИТЕ КАТЕГОРИЮ ===\n";
            cout << "1. Отличники\n";
            cout << "2. Хорошисты\n";
            cout << "3. Удовлетворительно\n";
            cout << "4. Неуспевающие\n";
            cout << "5. Все категории\n";
            cout << "0. Назад\n";
            cout << "Ваш выбор: ";

            int subChoice = safeInput(0, 5);
            if (subChoice == 0) break;

            cout << "\n=== АНАЛИЗ УСПЕВАЕМОСТИ ===";

            if (subChoice >= 1 && subChoice <= 4) {
                printCategory(categories[subChoice - 1], mode, targetClass);
            }
            else {
                for (const auto& cat : categories) {
                    printCategory(cat, mode, targetClass);
                }
            }

            cout << "\n";
            system("pause");
        }
    }
}
void viewTeachers() {
    int choice;

    if (g_adminCount == 0) {
        cout << "\nНет зарегистрированных учителей!\n";
        system("pause");
        return;
    }

    do {
        system("cls");
        cout << "============================================\n";
        cout << "|         ПРОСМОТР СПИСКА УЧИТЕЛЕЙ         |\n";
        cout << "============================================\n";
        cout << "|  1. Показать всех учителей               |\n";
        cout << "|  2. Показать учителей по предмету        |\n";
        cout << "|  3. Найти учителя                        |\n";
        cout << "|  0. Назад                                |\n";
        cout << "============================================\n";
        cout << "Выберите действие: ";
        choice = safeInput(0, 3);

        switch (choice) {
        case 1:
            showAllTeachers();
            break;
        case 2:
            showTeachersBySubject();
            break;
        case 3:
            searchTeacher();
            break;
        case 0:
            return;
        }
    } while (choice != 0);
}
void showAllTeachers() {
    system("cls");
    cout << "\n=== ВСЕ УЧИТЕЛЯ ===";
    cout << "\n+-------------------------+-----------------------------------+--------------------+"
        << "\n| Логин                   | ФИО                               | Предмет            |"
        << "\n+-------------------------+-----------------------------------+--------------------+";

    for (int i = 0; i < g_adminCount; ++i) {
        if (g_admins[i].role == 1) {
            cout << "\n| " << left << setw(23) << g_admins[i].login
                << " | " << setw(33) << g_admins[i].fullName
                << " | " << setw(18) << getSubjectFullName(g_admins[i].teacherData.subjectCode) << " |";
        }
    }

    cout << "\n+-------------------------+-----------------------------------+--------------------+\n";
    system("pause");
}
void showTeachersBySubject() {
    int subjectCode;
    system("cls");
    cout << "Выберите предмет:\n";
    cout << " 1. Русский язык\n";
    cout << " 2. Белорусский язык\n";
    cout << " 3. Математика\n";
    cout << " 4. Физика\n";
    cout << " 5. Информатика\n";
    cout << "Введите номер предмета: ";

    subjectCode = safeInput(1, 5);

    system("cls");
    cout << "\n=== УЧИТЕЛЯ ПО ПРЕДМЕТУ: " << getSubjectFullName(subjectCode) << " ===";
    cout << "\n+-------------------------+-----------------------------------+--------------------+"
        << "\n| Логин                   | ФИО                               | Предмет            |"
        << "\n+-------------------------+-----------------------------------+--------------------+";

    bool found = false;
    for (int i = 0; i < g_adminCount; ++i) {
        if (g_admins[i].role == 1 && g_admins[i].teacherData.subjectCode == subjectCode) {
            found = true;
            cout << "\n| " << left << setw(23) << g_admins[i].login
                << " | " << setw(33) << g_admins[i].fullName
                << " | " << setw(18) << getSubjectFullName(subjectCode) << " |";
        }
    }

    if (!found) {
        cout << "\nНет учителей по выбранному предмету.\n";
    }

    cout << "\n+-------------------------+-----------------------------------+--------------------+\n";
    system("pause");
}
void searchTeacher() {
    system("cls");
    string searchQuery;
    cout << "Введите логин или ФИО учителя: ";
    cin.ignore();
    getline(cin, searchQuery);

    cout << "\n=== РЕЗУЛЬТАТЫ ПОИСКА ===";
    cout << "\n+-------------------------+-----------------------------------+--------------------+"
        << "\n| Логин                   | ФИО                               | Предмет            |"
        << "\n+-------------------------+-----------------------------------+--------------------+";

    bool found = false;
    for (int i = 0; i < g_adminCount; ++i) {
        if (g_admins[i].role == 1 &&
            (g_admins[i].login.find(searchQuery) != string::npos ||
                g_admins[i].fullName.find(searchQuery) != string::npos)) {
            found = true;
            cout << "\n| " << left << setw(23) << g_admins[i].login
                << " | " << setw(33) << g_admins[i].fullName
                << " | " << setw(18) << getSubjectFullName(g_admins[i].teacherData.subjectCode) << " |";
        }
    }

    if (!found) {
        cout << "\nУчитель не найден.\n";
    }

    cout << "\n+-------------------------+-----------------------------------+--------------------+\n";
    system("pause");
}
void addTeacher() {
    User newTeacher;
    newTeacher.access = 1; // Подтвержден автоматически

    cout << "\n=== ДОБАВЛЕНИЕ УЧИТЕЛЯ ===";

    // Логин
    do {
        cout << "\nПридумайте оригинальный логин: ";
        cin >> newTeacher.login;
    } while (!isLoginUnique(newTeacher.login) || !isLoginValid(newTeacher.login));

    // Пароль
    string confirmPassword;
    do {
        cout << "Придумайте надежный пароль (от 8 до 20 символов с заглавными, строчными буквами латиницы и цифрами): ";
        newTeacher.password = inputPasswordMasked();

        if (!isPasswordValid(newTeacher.password)) continue;

        cout << "Подтвердите пароль: ";
        confirmPassword = inputPasswordMasked();

        if (newTeacher.password != confirmPassword) {
            cout << "Пароли не совпадают! Попробуйте снова.\n";
            continue;
        }

        break;
    } while (true);
    //Шифрование
    newTeacher.password = caesarEncrypt(newTeacher.password, caesarShift);
    // ФИО
    string fullName;
    do {
        cout << "ФИО учителя (три слова, кириллица): ";
        cin.ignore();
        getline(cin, fullName);
    } while (!isFullNameValidTeacher(fullName));
    newTeacher.fullName = fullName;


    // Предмет
    do {
        cout << "Какой предмет ведёт учитель?\n"
            << "1 - Русский язык\n"
            << "2 - Белорусский язык\n"
            << "3 - Математика\n"
            << "4 - Физика\n"
            << "5 - Информатика\n"
            << "Введите код предмета из предложенных: ";
        cin >> newTeacher.teacherData.subjectCode;
    } while (newTeacher.teacherData.subjectCode < 1 || newTeacher.teacherData.subjectCode > 5);

    // Назначить администратором?
    char adminConfirm;
    cout << "Выдать учителю права администратора? (y/n): ";
    cin >> adminConfirm;
    newTeacher.role = (tolower(adminConfirm) == 'y') ? 2 : 1;

    // Добавление в массив
    User* temp = new User[g_adminCount + 1];
    copy(g_admins, g_admins + g_adminCount, temp);
    temp[g_adminCount] = newTeacher;
    delete[] g_admins;
    g_admins = temp;
    g_adminCount++;

    cout << "Учитель успешно добавлен!\n";
}
void editTeacher() {
    string login;
    cout << "Введите логин учителя: ";
    cin >> login;

    for (int i = 0; i < g_adminCount; ++i) {
        if ((g_admins[i].login == login) && (g_admins[i].role == 1 || g_admins[i].role == 2)) {
            User original = g_admins[i];

            int choice;
            do {
                cout << "\n=== РЕДАКТИРОВАНИЕ УЧИТЕЛЯ ==="
                    << "\n1. Логин: " << g_admins[i].login
                    << "\n2. Пароль"
                    << "\n3. ФИО: " << g_admins[i].fullName
                    << "\n4. Предмет: " << getSubjectFullName(g_admins[i].teacherData.subjectCode)
                    << "\n5. Права администратора: "
                    << (g_admins[i].role == 2 ? "Администратор" : "Только учитель")
                    << "\n0. Завершить редактирование"
                    << "\nВыберите поле: ";
                cin >> choice;

                switch (choice) {
                case 1: {
                    string newLogin;
                    do {
                        cout << "Новый логин: ";
                        cin >> newLogin;
                        if (!isLoginValid(newLogin)) continue;
                        if (!isLoginUnique(newLogin)) {
                            cout << "Логин уже занят!\n";
                            continue;
                        }
                        break;
                    } while (true);
                    g_admins[i].login = newLogin;
                    break;
                }
                case 2: {
                    string newPass;
                    do {
                        cout << "Новый пароль: ";
                        newPass = inputPasswordMasked();
                        if (isPasswordValid(newPass)) {
                            g_admins[i].password = newPass;
                            break;
                        }
                        else {
                            cout << "Пароль не соответствует требованиям!\n";
                        }
                    } while (true);
                    newPass = caesarEncrypt(newPass, caesarShift);
                    break;
                }
                case 3: {
                    string fullName;
                    cin.ignore();
                    do {
                        cout << "Новое ФИО (три слова, на кириллице и без сокращений): ";
                        getline(cin, fullName);
                    } while (!isFullNameValidTeacher(fullName));
                    g_admins[i].fullName = fullName;
                }
                case 4: {
                    cout << "Новый предмет (1-рус, 2-бел, 3-мат, 4-физ, 5-инф): ";
                    cin >> g_admins[i].teacherData.subjectCode;
                    break;
                }
                case 5: {
                    if (g_admins[i].role == 1) {
                        char confirm;
                        cout << "Выдать права администратора этому учителю? (y/n): ";
                        cin >> confirm;
                        if (tolower(confirm) == 'y') {
                            g_admins[i].role = 2;
                            cout << "Права администратора выданы.\n";
                        }
                    }
                    else if (g_admins[i].role == 2) {
                        char confirm;
                        cout << "Снять права администратора с этого пользователя? (y/n): ";
                        cin >> confirm;
                        if (tolower(confirm) == 'y') {
                            g_admins[i].role = 1;
                            cout << "Права администратора сняты.\n";
                        }
                    }
                    system("pause");
                    break;
                }
                case 0: {
                    char confirm;
                    cout << "\nВы уверены, что хотите сохранить изменения? (y/n): ";
                    cin >> confirm;
                    if (tolower(confirm) == 'y') {
                        cout << "Изменения сохранены.\n";
                    }
                    else {
                        g_admins[i] = original;
                        cout << "Изменения отменены.\n";
                    }
                    system("pause");
                    break;
                }
                default:
                    cout << "Неверный выбор!\n";
                }
            } while (choice != 0);
            return;
        }
    }

    cout << "Учитель не найден!\n";
}
void deleteTeacher() {
    string login;
    cout << "Введите логин учителя для удаления: ";
    cin >> login;
    if (login == currentUser.login) {
        cout << "Вы не можете удалить самого себя из системы!\n";
        return;
    }
    for (int i = 0; i < g_adminCount; ++i) {
        if (g_admins[i].login == login) {
            cout << "Вы уверены, что хотите удалить " << g_admins[i].fullName << "?\n";
            cout << "1. Да\n";
            cout << "2. Нет\n";
            cout << "Ваш выбор: ";
            int confirm;
            confirm = safeInput(1, 2);
            if (confirm == 1) {
                User* temp = new User[g_adminCount - 1];
                copy(g_admins, g_admins + i, temp);
                copy(g_admins + i + 1, g_admins + g_adminCount, temp + i);

                delete[] g_admins;
                g_admins = temp;
                g_adminCount--;

                cout << "Учитель удалён!\n";
            }
            else if (confirm==1){
                cout << "Удаление отменено.\n";
            }
            return;
        }
    }
    cout << "Учитель не найден! Выход из меню удаления.\n";
}
void manageStudents() {
    int choice;
    do {
        system("cls");
        cout << "============================================\n";
        cout << "|          УПРАВЛЕНИЕ УЧЕНИКАМИ            |\n";
        cout << "============================================\n";
        cout << "|  1. Просмотр записей учеников            |\n";
        cout << "|  2. Добавить ученика                     |\n";
        cout << "|  3. Редактировать данные ученика         |\n";
        cout << "|  4. Удалить ученика                      |\n";
        cout << "|  0. Назад                                |\n";
        cout << "============================================\n";
        cout << "Выберите действие: ";

        choice = safeInput(0, 4);
    
        switch (choice) {
        case 1:
            cout << "Переход к просмотру всех учеников...\n";
            viewStudents();
            break;
        case 2:
            cout << "Переход к добавлению нового ученика...\n";
            addStudent();
            break;
        case 3:
            cout << "Переход к редактированию ученика...\n";
            editStudent();
            break;
        case 4:
            cout << "Переход к удалению ученика...\n";
            deleteStudent();
            break;
        case 0:
            cout << "Возврат в предыдущее меню...\n";
            system("pause");
            break;
        default:
            cout << "Неверный выбор! Введите число от 0 до 4.\n";
            system("pause");
        }
    } while (choice != 0);
}
void viewStudents() {
    if (g_studentCount == 0) {
        cout << "\nНет зарегистрированных учеников!\n";
        return;
    }

    int choice;
    do {
        system("cls");
        cout << "=== ПРОСМОТР УЧЕНИКОВ ===\n";
        cout << "1. Показать всех учеников школы\n";
        cout << "2. Показать учеников конкретного класса\n";
        cout << "3. Найти ученика\n";
        cout << "0. Назад\n";
        cout << "Выберите действие: ";
        choice = safeInput(0, 3);
        system("cls");

        switch (choice) {
        case 1: showAllStudents(); break;
        case 2: showStudentsByClass(); break;
        case 3: searchStudent(); break;
        case 0: return;
        }
    } while (true);
}
void showAllStudents() {
    cout << "=== ВСЕ УЧЕНИКИ ШКОЛЫ ===\n";
    printStudentTableHeader();

    for (int i = 0; i < g_studentCount; ++i) {
        printStudent(g_students[i]);
    }

    printStudentTableFooter();
    system("pause");
}
void showStudentsByClass() {
    string classGroup;
    cout << "Введите класс (например: 10-А): ";
    cin >> classGroup;
    cout << endl;

    cout << "=== СПИСОК УЧЕНИКОВ ===\n";
    printStudentTableHeader();

    bool found = false;
    for (int i = 0; i < g_studentCount; ++i) {
        const User& student = g_students[i];
        if (student.studentData.classGroup == classGroup) {
            printStudent(student);
            found = true;
        }
    }

    if (!found) {
        cout << "| Ученики не найдены по заданному параметру.                            |\n";
    }

    printStudentTableFooter();
    system("pause");
}
void searchStudent() {
    string query;
    cout << "Введите логин или ФИО ученика: ";
    getline(cin, query);

    cout << "=== РЕЗУЛЬТАТЫ ПОИСКА ===\n";
    printStudentTableHeader();

    bool found = false;
    for (int i = 0; i < g_studentCount; ++i) {
        const User& student = g_students[i];
        if (student.login.find(query) != string::npos || student.fullName.find(query) != string::npos) {
            printStudent(student);
            found = true;
        }
    }

    if (!found) {
        cout << "| Ученик не найден.                                                       |\n";
    }

    printStudentTableFooter();
    system("pause");
}
void printStudentTableHeader() {
    cout << "+--------------------+------------------------------+--------+-----------+\n";
    cout << "| Логин              | ФИО                          | Класс  | Ср. балл  |\n";
    cout << "+--------------------+------------------------------+--------+-----------+\n";
}

void printStudentTableFooter() {
    cout << "+--------------------+------------------------------+--------+-----------+\n";
}

void printStudent(const User& student) {
    cout << "| " << left << setw(20) << student.login
        << "| " << setw(30) << student.fullName
        << "| " << setw(8) << student.studentData.classGroup
        << "| " << setw(9) << fixed << setprecision(2) << student.studentData.average << "|\n";
}

void addStudent() {
    User newStudent;
    newStudent.role = 0;      // Ученик
    newStudent.access = 1;    // Подтверждён сразу

    cout << "\n=== ДОБАВЛЕНИЕ УЧЕНИКА ===\n";

    // Логин
    do {
        cout << "Логин: ";
        cin >> newStudent.login;
        if (!isLoginValid(newStudent.login)) continue;
        if (!isLoginUnique(newStudent.login)) {
            cout << "Такой логин уже существует. Попробуйте другой.\n";
            continue;
        }
        break;
    } while (true);

    // Пароль
    do {
        cout << "Пароль: ";
        cin >> newStudent.password;
        if (!isPasswordValid(newStudent.password)) {
            cout << "Пароль не соответствует требованиям.\n";
            continue;
        }
        break;
    } while (true);
    newStudent.password = caesarEncrypt(newStudent.password, caesarShift);
    // ФИО
    string fullName;
    do {
        cout << "Фамилия и имя (кириллица): ";
        cin.ignore();
        getline(cin, fullName);
    } while (!isStudentFullNameValid(fullName));
    newStudent.fullName = fullName;

    // Класс
    string classGroup;
    do {
        cout << "Класс (например: 10-А): ";
        cin >> classGroup;
    } while (!isClassFormatValid(classGroup));
    newStudent.studentData.classGroup = classGroup;

    // Добавление
    User* temp = new User[g_studentCount + 1];
    copy(g_students, g_students + g_studentCount, temp);
    temp[g_studentCount] = newStudent;
    delete[] g_students;
    g_students = temp;
    g_studentCount++;

    cout << "Ученик успешно добавлен!\n";
}
void editStudent() {
    string login;
    cout << "Введите логин ученика: ";
    cin >> login;

    for (int i = 0; i < g_studentCount; ++i) {
        if (g_students[i].login == login) {
            User original = g_students[i]; // копия для отмены изменений

            int choice;
            do {
                cout << "\n=== РЕДАКТИРОВАНИЕ УЧЕНИКА ==="
                    << "\n1. Логин: " << g_students[i].login
                    << "\n2. Пароль"
                    << "\n3. ФИО: " << g_students[i].fullName
                    << "\n4. Класс: " << g_students[i].studentData.classGroup
                    << "\n5. Редактировать оценки"
                    << "\n0. Назад"
                    << "\nВыберите поле: ";
                cin >> choice;

                switch (choice) {
                case 1: {
                    string newLogin;
                    do {
                        cout << "Новый логин: ";
                        cin >> newLogin;
                        if (!isLoginValid(newLogin)) continue;
                        if (!isLoginUnique(newLogin)) {
                            cout << "Логин уже занят!\n";
                            continue;
                        }
                        break;
                    } while (true);
                    g_students[i].login = newLogin;
                    break;
                }

                case 2: {
                    string newPass;
                    do {
                        cout << "Новый пароль: ";
                        cin >> newPass;
                        if (isPasswordValid(newPass)) {
                            g_students[i].password = newPass;
                            break;
                        }
                        else {
                            cout << "Пароль не соответствует требованиям!\n";
                        }
                    } while (true);
                    newPass = caesarEncrypt(newPass, caesarShift);
                    break;
                }

                case 3: {
                    string fullName;
                    do {
                        cout << "Новые фамилия и имя: ";
                        cin.ignore();
                        getline(cin, fullName);
                    } while (!isStudentFullNameValid(fullName));
                    g_students[i].fullName = fullName;
                    break;
                }

                case 4: {
                    string classGroup;
                    do {
                        cout << "Новый класс: ";
                        cin >> classGroup;
                    } while (!isClassFormatValid(classGroup));
                    g_students[i].studentData.classGroup = classGroup;
                    break;
                }

                case 5: {
                    cout << "\nВыберите предмет для редактирования:"
                        << "\n1. Белорусский язык"
                        << "\n2. Русский язык"
                        << "\n3. Математика"
                        << "\n4. Физика"
                        << "\n5. Информатика"
                        << "\nВыберите: ";

                    int subjectChoice;
                    cin >> subjectChoice;

                    if (subjectChoice >= 1 && subjectChoice <= 5) {
                        editStudentGrades(g_students[i], subjectChoice);
                    }
                    else {
                        cout << "Неверный выбор предмета!\n";
                    }
                    break;
                }

                case 0: {
                    char confirm;
                    cout << "\nВы уверены, что хотите выйти?\nИзменения будут сохранены. Отменить изменения? (y/n): ";
                    cin >> confirm;
                    if (tolower(confirm) == 'y') {
                        g_students[i] = original;
                        cout << "Изменения отменены.\n";
                    }
                    else {
                        cout << "Изменения сохранены.\n";
                    }
                    return;
                }

                default:
                    cout << "Неверный выбор!\n";
                }
            } while (true);
        }
    }

    cout << "Ученик не найден!\n";
}
void deleteStudent() {
    if (g_studentCount == 0) {
        cout << "Нет зарегистрированных пользователей для удаления!\n";
        return;
    }
    else {
        int deleteFlag = 0;
        string login;
        cout << "Введите логин ученика для удаления: ";
        cin >> login;

        for (int i = 0; i < g_studentCount; ++i) {
            if (g_students[i].login == login) {
                deleteFlag = 1;
                cout << "Вы уверены, что хотите удалить " << g_students[i].fullName << "? (y/n): ";
                char confirm;
                cin >> confirm;

                if (tolower(confirm) == 'y') {
                    User* temp = new User[g_studentCount - 1];
                    copy(g_students, g_students + i, temp);
                    copy(g_students + i + 1, g_students + g_studentCount, temp + i);

                    delete[] g_students;
                    g_students = temp;
                    g_studentCount--;
                    cout << "Ученик удален!\n";
                }
                else if (tolower(confirm) == 'n') {
                    cout << "Удаление отменено!\n";
                }
                else {
                    cout << "Некорректный ввод. Автоматическая отмена удаления!\n";
                }
                i = g_studentCount;
            }
        }
        if (deleteFlag==0)
        cout << "Ученик не найден!\n";
    }
}
void viewClassPerformance(const string& classGroup) {
    bool found = false;
    double classAverage = 0;
    int studentCount = 0;

    cout << "\n=== УСПЕВАЕМОСТЬ КЛАССА " << classGroup << " ===";
    cout << "\n+------------+----------------------+--------+-------+-------+-------+-------+-------+-------+"
        << "\n| Логин      | ФИО                  | Класс  | Бел   | Рус   | Мат   | Физ   | Инф   | Ср.бал|"
        << "\n+------------+----------------------+--------+-------+-------+-------+-------+-------+-------+";

    for (int i = 0; i < g_studentCount; ++i) {
        if (g_students[i].studentData.classGroup == classGroup) {
            found = true;
            calculateStudentAverage(g_students[i].studentData);
            classAverage += g_students[i].studentData.average;
            studentCount++;

            cout << "\n| " << left << setw(10) << g_students[i].login
                << " | " << setw(20) << g_students[i].fullName
                << " | " << setw(6) << g_students[i].studentData.classGroup
                << " | " << fixed << setprecision(2) << setw(5) << calculateSubjectAverage(g_students[i].studentData.belLang)
                << " | " << setw(5) << calculateSubjectAverage(g_students[i].studentData.rusLang)
                << " | " << setw(5) << calculateSubjectAverage(g_students[i].studentData.math)
                << " | " << setw(5) << calculateSubjectAverage(g_students[i].studentData.physics)
                << " | " << setw(5) << calculateSubjectAverage(g_students[i].studentData.informatics)
                << " | " << setw(5) << g_students[i].studentData.average << " |";
        }
    }

    cout << "\n+------------+----------------------+--------+-------+-------+-------+-------+-------+-------+";
    if (found) {
        cout << "\n| Средний по классу: " << setw(63) << "" << "| "
            << fixed << setprecision(2) << setw(6) << (classAverage / studentCount) << " |";
        cout << "\n+------------+----------------------+--------+-------+-------+-------+-------+-------+-------+";
        cout << "\nВсего учеников: " << studentCount << endl;
    }
    else {
        cout << "\n| Класс " << classGroup << " не найден или пуст!" << setw(42) << " |\n";
        cout << "+------------+----------------------+--------+-------+-------+-------+-------+-------+-------+\n";
    }
    system("pause");
}

