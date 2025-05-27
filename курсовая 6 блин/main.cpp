#include "header.h"
#include"helpers.h"
#include"files.h"
#include"registration_and_autorisation.h"

User* g_admins = nullptr;
int g_adminCount = 0;
User* g_students = nullptr;
int g_studentCount = 0;
User currentUser;
int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    checkAndCreateFiles(adminsFile, studentsFile);
    loadUsersFromFile(adminsFile, true);
    loadUsersFromFile(studentsFile, false);

        int choice;
        do {
            system("cls"); // Очистка экрана
            cout << "=========================================\n";
            cout << "|     ИНФОРМАЦИОННАЯ СИСТЕМА ШКОЛЫ      |\n";
            cout << "=========================================\n";
            cout << "|           ГЛАВНОЕ МЕНЮ                |\n";
            cout << "=========================================\n";
            cout << "|  1. Регистрация нового ученика        |\n";
            cout << "|  2. Авторизация                       |\n";
            cout << "|  0. Выход                             |\n";
            cout << "=========================================\n";
            cout << "Выберите пункт: ";
            choice = safeInput(0, 2);
            switch (choice) {
            case 1:
                registration();
                break;
            case 2:
                autorisation();
                break;
            case 0:
                saveUsersToFile(adminsFile, true);
                saveUsersToFile(studentsFile, false);

                cout << "До скорых встреч!\n";
                system("pause");
                break;
            default:
                cout << "Неверный выбор! Пожалуйста, выберите от 0 до 2.\n";
                system("pause");
            }

        } while (choice != 0);
    return 0;
}