#include "header.h"
#include"helpers.h"
#include"registration_and_autorisation.h"
#include"admins.h"
#include"students.h"
void registration() {
    User newUser;
    newUser.role = 0; // Ученик
    newUser.access = 0; // Требует подтверждения

    cout << "\n=== РЕГИСТРАЦИЯ ===";
    //Логин
    do {
        cout << "\nПридумайте оригинальный логин (не может содержать пробелы и кириллицу): ";
        getline(cin, newUser.login); // считываем логин полностью, включая пробелы
    } while (!isLoginValid(newUser.login) || !isLoginUnique(newUser.login));

    string confirmPassword;
    do {
        cout << "Придумайте надежный пароль (от 8 до 20 символов с заглавными, строчными буквами латиницы и цифрами): ";
        newUser.password = inputPasswordMasked();

        if (!isPasswordValid(newUser.password)) continue;

        cout << "Подтвердите пароль: ";
        confirmPassword = inputPasswordMasked();

        if (newUser.password != confirmPassword) {
            cout << "Пароли не совпадают! Попробуйте снова.\n";
            continue;
        }

        // Шифрование пароля после подтверждения
        newUser.password = caesarEncrypt(newUser.password, caesarShift);

        break;
    } while (true);

    string fullName;
    do {
        cout << "Ваши фамилия и имя на русском языке: ";
        getline(cin, fullName);
    } while (!isStudentFullNameValid(fullName));
    newUser.fullName = fullName;

    do {
        cout << "Класс (формат: 10-А): ";
        cin >> newUser.studentData.classGroup;
    } while (!isClassFormatValid(newUser.studentData.classGroup));

    
    // Добавление в систему
        User* temp = new User[g_studentCount + 1];
        for (int i = 0; i < g_studentCount; ++i) {
            temp[i] = g_students[i];
        }
        temp[g_studentCount] = newUser;
        delete[] g_students;
        g_students = temp;
        g_studentCount++;

    cout << "Регистрация успешна! Дождитесь пока администратор подтвердит Вашу заявку ;)\n";
    system("pause");
}
void autorisation() {
    string login, password, confirmPassword;

    cout << "\n=== АВТОРИЗАЦИЯ ===";

    while (true) {
        cout << "\nВведите Ваш логин: ";
        cin >> login;
        cout << "Введите Ваш пароль: ";
        password = inputPasswordMasked();
        string encryptedInput = caesarEncrypt(password, caesarShift);

        // Проверка администраторов и учителей
        for (int i = 0; i < g_adminCount; ++i) {
            if (g_admins[i].login == login && g_admins[i].password == encryptedInput) {
                currentUser = g_admins[i];
                if (g_admins[i].role == 2) {
                    cout << "Вы авторизировались как администратор.\n";
                    system("pause");
                    adminMenu();
                }
                else {
                    cout << "Вы авторизировались как учитель.\n";
                    system("pause");
                    teacherMenu(g_admins[i]);
                }
                return;
            }
        }

        // Проверка учеников
        for (int i = 0; i < g_studentCount; ++i) {
            if (g_students[i].login == login && g_students[i].password == encryptedInput) {
                if (g_students[i].access) {
                    currentUser = g_students[i];
                    cout << "Вы авторизировались как ученик.\n";
                    system("pause");
                    studentMenu(g_students[i]);
                }
                else {
                    cout << "Ваш аккаунт ещё не подтверждён! Обратитесь к администратору.\n";
                    system("pause");
                }
                return;
            }
        }

        cout << "Неверный логин или пароль! Повторите попытку.\n";
    }
}