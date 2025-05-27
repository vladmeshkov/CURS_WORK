#include"header.h"
bool isLoginUnique(const string& login) {
    bool isUnique = true;

    for (int i = 0; i < g_studentCount; ++i) {
        if (g_students[i].login == login) {
            cout << "Такой логин уже существует, придумайте новый логин\n";
            isUnique = false;
        }
    }

    for (int i = 0; i < g_adminCount; ++i) {
        if (g_admins[i].login == login) {
            cout << "Такой логин уже существует, придумайте новый логин\n";
            isUnique = false;
        }
    }

    return isUnique;
}
bool isLoginValid(const string& login) {
    const int MAX_LOGIN_LENGTH = 20;

    // Проверка длины логина
    if (login.length() > MAX_LOGIN_LENGTH) {
        cout << "Логин не должен быть длиннее " << MAX_LOGIN_LENGTH << " символов.\n";
        return false;
    }
    else {
        // Проверка допустимых символов
        for (char currentChar : login) {
            const unsigned char currentSymbol = static_cast<unsigned char>(currentChar);

            // Проверка на пробелы
            if (isspace(currentSymbol)) {
                cout << "Логин не должен содержать пробелов.\n";
                return false;
            }

            // Проверка на ASCII-символы (латинские буквы, цифры, спецсимволы)
            if (!isascii(currentSymbol)) {
                cout << "Логин должен содержать только:\n"
                    << "- латинские буквы (A-Z, a-z)\n"
                    << "- цифры (0-9)\n"
                    << "- специальные символы (без пробелов)\n";
                return false;
            }
        }
    }
    return true;
}
bool isPasswordValid(const string& password) {
    const int MIN_PASSWORD_LENGTH = 8;
    const int MAX_PASSWORD_LENGTH = 20;

    // Проверка длины пароля
    if (password.length() < MIN_PASSWORD_LENGTH || password.length() > MAX_PASSWORD_LENGTH) {
        cout << "Пароль должен содержать от " << MIN_PASSWORD_LENGTH
            << " до " << MAX_PASSWORD_LENGTH << " символов.\n";
        return false;
    }

    bool hasUpperCase = false;
    bool hasLowerCase = false;
    bool hasDigit = false;
    bool containsOnlyLatinChars = true;

    // Проверка символов пароля
    for (char currentChar : password) {
        const unsigned char currentSymbol = static_cast<unsigned char>(currentChar);

        if (!isascii(currentSymbol)) {
            containsOnlyLatinChars = false;
            continue;  // Нет смысла проверять дальше для этого символа
        }
        if (isupper(currentSymbol)) hasUpperCase = true;
        if (islower(currentSymbol)) hasLowerCase = true;
        if (isdigit(currentSymbol)) hasDigit = true;
    }

    // Формирование сообщений об ошибках
    if (!containsOnlyLatinChars) {
        cout << "Пароль должен содержать только:\n"
            << "- латинские буквы (A-Z, a-z)\n"
            << "- цифры (0-9)\n"
            << "- допустимые специальные символы\n";
    }
    if (!hasUpperCase) {
        cout << "Пароль должен содержать хотя бы одну заглавную букву (A-Z).\n";
    }
    if (!hasLowerCase) {
        cout << "Пароль должен содержать хотя бы одну строчную букву (a-z).\n";
    }
    if (!hasDigit) {
        cout << "Пароль должен содержать хотя бы одну цифру (0-9).\n";
    }
    return hasUpperCase && hasLowerCase && hasDigit && containsOnlyLatinChars;
}
string getSubjectFullName(int subjectCode) {
    switch (subjectCode) {
    case SUBJECT_BELARUSIAN: return "Белорусский язык";
    case SUBJECT_RUSSIAN:    return "Русский язык";
    case SUBJECT_MATH:       return "Математика";
    case SUBJECT_PHYSICS:    return "Физика";
    case SUBJECT_INFORMATICS:return "Информатика";
    default: return "Не указан";
    }
}
bool isStudentFullNameValid(const string& fullName) {
    istringstream inputStream(fullName);
    string word;
    vector<string> nameParts;

    // Разбиваем полное имя на части
    while (inputStream >> word) {
        nameParts.push_back(word);
    }

    // Проверяем, что введены только имя и фамилия
    if (nameParts.size() != 2) {
        cout << "Введите только фамилию и имя (два слова через пробел).\n";
        return false;
    }

    // Проверяем каждую часть имени (фамилию и имя)
    for (const string& namePart : nameParts) {
        for (int i = 0; i < namePart.size(); ++i) {
            unsigned char currentChar = static_cast<unsigned char>(namePart[i]);

            // Проверка дефиса
            if (currentChar == '-') {
                // Дефис не должен быть в начале, в конце или идти подряд
                if (i == 0 || i == namePart.size() - 1 || namePart[i + 1] == '-') {
                    cout << "Неверное использование дефиса в имени/фамилии.\n";
                    return false;
                }
                continue;
            }

            // Проверка на русские буквы: а-я, А-Я, Ё, ё
            if ((currentChar < 192 || currentChar > 255) && currentChar != 168 && currentChar != 184) {
                cout << "Имя и фамилия должны содержать только русские буквы и допустимый дефис.\n";
                return false;
            }
        }
    }

    return true;
}
bool isClassFormatValid(const string& classGroup) {
    // Проверка длины строки класса (от "1-А" до "11-Я")
    if (classGroup.length() < 3 || classGroup.length() > 5) {
        cout << "Неверный формат класса. Пример правильного ввода: 9-А, 10-Б, 11-В\n";
        return false;
    }

    // Поиск разделителя (дефиса)
    const int dashPosition = classGroup.find('-');
    if (dashPosition == string::npos || dashPosition == 0 || dashPosition == classGroup.length() - 1) {
        cout << "Класс должен быть в формате: число-дефис-буква (например: 9-А).\n";
        return false;
    }

    const string classNumberStr = classGroup.substr(0, dashPosition);
    const string classLetterStr = classGroup.substr(dashPosition + 1);

    // Проверка номера класса (1-11)
    int classNumber = 0;
    try {
        classNumber = stoi(classNumberStr);
    }
    catch (...) {
        cout << "Перед дефисом должно быть число (1–11).\n";
        return false;
    }

    if (classNumber < 1 || classNumber > 11) {
        cout << "Класс должен быть от 1 до 11.\n";
        return false;
    }

    // Проверка буквы класса (русская заглавная)
    if (classLetterStr.length() != 1) {
        cout << "После дефиса должна быть одна русская заглавная буква (А–Я).\n";
        return false;
    }

    const unsigned char classLetter = static_cast<unsigned char>(classLetterStr[0]);
    const bool isRussianUpperLetter = (classLetter >= 192 && classLetter <= 223) || classLetter == 168;
    if (!isRussianUpperLetter) {
        cout << "После дефиса должна быть только русская заглавная буква (А–Я).\n";
        return false;
    }

    return true;
}
bool isFullNameValidTeacher(const string& fullName) {
    int wordCount = 0;
    bool isInsideWord = false;
    bool hasPreviousDash = false;

    for (char currentChar : fullName) {
        unsigned char currentSymbol = static_cast<unsigned char>(currentChar);

        // Проверка на русские буквы и дефис
        bool isRussianLetter = (currentSymbol >= 192 && currentSymbol <= 255) ||
            currentSymbol == 168 || currentSymbol == 184;
        bool isAllowedSymbol = isRussianLetter || currentSymbol == '-';

        if (isAllowedSymbol) {
            if (currentSymbol == '-') {
                // Проверка правильности использования дефиса
                if (hasPreviousDash || !isInsideWord) {
                    cout << "Дефис не может быть в начале слова или идти подряд.\n";
                    return false;
                }
                hasPreviousDash = true;
            }
            else {
                hasPreviousDash = false;
            }

            if (!isInsideWord) {
                isInsideWord = true;
                wordCount++;
            }
        }
        else if (isspace(currentSymbol)) {
            if (isInsideWord) {
                isInsideWord = false;
                hasPreviousDash = false;
            }
        }
        else {
            cout << "ФИО должно содержать только русские буквы, пробелы и дефисы.\n";
            return false;
        }
    }

    if (wordCount != 3) {
        cout << "ФИО должно содержать ровно три слова: фамилию, имя и отчество.\n";
        return false;
    }

    return true;
}
string inputPasswordMasked() {
    string password;
    char ch;
    while (true) {
        ch = _getch();
        if (ch == 13) break; // Enter — завершить ввод
        if (ch == 8) { // Backspace
            if (!password.empty()) {
                password.pop_back();
                cout << "\b \b"; // удаление символа на экране
            }
        }
        else if (isprint(static_cast<unsigned char>(ch))) {
            password += ch;
            cout << '*';
        }
    }
    cout << endl;
    return password;
}
int safeInput(int minValue, int maxValue) {
    string input;
    int value;

    // Очистка остатков ввода перед первым использованием getline
    if (cin.peek() == '\n') {
        cin.ignore();
    }

    while (true) {
        getline(cin, input); // Читаем строку целиком

        try {
            size_t pos;
            value = stoi(input, &pos);

            if (pos != input.length()) {
                throw invalid_argument("Содержит лишние символы");
            }

            if (value < minValue || value > maxValue) {
                cout << "Число вне допустимого диапазона (" << minValue << "-" << maxValue << "). Повторите ввод: ";
                continue;
            }

            return value;
        }
        catch (exception&) {
            cout << "Неверный ввод! Введите целое число от " << minValue << " до " << maxValue << ": ";
        }
    }
}
string caesarEncrypt(const string& text, int shift) {
    string result = text;
    for (char& c : result) {
        if (isalpha(c)) {
            char base = isupper(c) ? 'A' : 'a';
            c = (c - base + shift) % 26 + base;
        }
        else if (isdigit(c)) {
            c = (c - '0' + shift) % 10 + '0';
        }
    }
    return result;
}

