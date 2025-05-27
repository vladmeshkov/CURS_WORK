#include"header.h"
#include"helpers.h"
#include"files.h"
void checkAndCreateFiles(const string& adminsFile, const string& studentsFile) {
    // Для файла администраторов
    ifstream file(adminsFile);
    if (!file.is_open()) {
        ofstream newFile(adminsFile);
        if (newFile) {
            // Создаём default admin
            User admin;
            admin.login = "admin";
            string password = "Admin123";
            admin.password = caesarEncrypt(password, caesarShift);
            admin.role = 2;
            admin.access = 1;
            admin.fullName = "Администратор";
            admin.teacherData.subjectCode = 0;

            newFile << admin.login << DELIMITER
                << admin.password << DELIMITER
                << admin.role << DELIMITER
                << admin.access << DELIMITER
                << admin.fullName << DELIMITER
                << admin.teacherData.subjectCode << "\n";
        }
    }
    file.close();

    // Для файла студентов
    file.open(studentsFile);
    if (!file.is_open()) {
        ofstream newFile(studentsFile);
    }
    file.close();
}
void saveUsersToFile(const string& filename, bool isAdmin) {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка открытия файла для записи: " << filename << endl;
        return;
    }

    User* users = isAdmin ? g_admins : g_students;
    int count = isAdmin ? g_adminCount : g_studentCount;

    for (int i = 0; i < count; ++i) {
        // Основная информация
        file << users[i].login << DELIMITER
            << users[i].password << DELIMITER
            << users[i].role << DELIMITER
            << users[i].access << DELIMITER
            << users[i].fullName;

        if (isAdmin) {
            // Для учителей/админов
            file << DELIMITER << users[i].teacherData.subjectCode << "\n";
        }
        else {
            // Для студентов
            file << DELIMITER << users[i].studentData.classGroup
                << DELIMITER << users[i].studentData.average << "\n";

            // Оценки по белорусскому языку
            file << "|";
            for (int j = 0; j < users[i].studentData.belLang.count; ++j) {
                if (j > 0) file << " ";
                file << users[i].studentData.belLang.grades[j];
            }
            file << "|\n";

            // Оценки по русскому языку
            file << "|";
            for (int j = 0; j < users[i].studentData.rusLang.count; ++j) {
                if (j > 0) file << " ";
                file << users[i].studentData.rusLang.grades[j];
            }
            file << "|\n";

            // Оценки по математике
            file << "|";
            for (int j = 0; j < users[i].studentData.math.count; ++j) {
                if (j > 0) file << " ";
                file << users[i].studentData.math.grades[j];
            }
            file << "|\n";

            // Оценки по физике
            file << "|";
            for (int j = 0; j < users[i].studentData.physics.count; ++j) {
                if (j > 0) file << " ";
                file << users[i].studentData.physics.grades[j];
            }
            file << "|\n";

            // Оценки по информатике
            file << "|";
            for (int j = 0; j < users[i].studentData.informatics.count; ++j) {
                if (j > 0) file << " ";
                file << users[i].studentData.informatics.grades[j];
            }
            file << "|\n";
        }
    }
}

void loadUsersFromFile(const string& filename, bool isAdmin) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка открытия файла: " << filename << endl;
        return;
    }

    vector<User> users;
    string line;
    int lineNumber = 0;

    while (getline(file, line)) {
        ++lineNumber;
        if (line.empty() || line[0] == '|') continue;

        stringstream ss(line);
        string token;
        vector<string> fields;
        while (getline(ss, token, DELIMITER)) {
            fields.push_back(token);
        }
        User user;

        if (isAdmin) {
            if (fields.size() < 5) {
                cout << "Недостаточно данных в строке " << lineNumber << " (admins): " << line << endl;
                continue;
            }

            user.login = fields[0];
            user.password = fields[1];
            user.role = stoi(fields[2]);
            user.access = stoi(fields[3]);
            user.fullName = fields[4];
            if (fields.size() >= 6)
                user.teacherData.subjectCode = stoi(fields[5]);

            users.push_back(user);
        }
        else {
            if (fields.size() < 6) {
                cout << "Недостаточно данных в строке " << lineNumber << " (students): " << line << endl;
                continue;
            }

            user.login = fields[0];
            user.password = fields[1];
            user.role = stoi(fields[2]);
            user.access = stoi(fields[3]);
            user.fullName = fields[4];
            user.studentData.classGroup = fields[5];

            user.studentData.average = 0.0;
            if (fields.size() >= 7) {
                const string& avgStr = fields[6];
                bool valid = !avgStr.empty() && (isdigit(avgStr[0]) || avgStr[0] == '-' || avgStr[0] == '+');
                for (int i = 1; i < avgStr.length() && valid; ++i) {
                    if (!isdigit(avgStr[i]) && avgStr[i] != '.') valid = false;
                }
                if (valid) user.studentData.average = stod(avgStr);
            }

            // Встроенное чтение каждой строки с оценками
            for (int subj = 0; subj < 5; ++subj) {
                SubjectGrades* grades = nullptr;
                if (subj == 0) grades = &user.studentData.belLang;
                else if (subj == 1) grades = &user.studentData.rusLang;
                else if (subj == 2) grades = &user.studentData.math;
                else if (subj == 3) grades = &user.studentData.physics;
                else if (subj == 4) grades = &user.studentData.informatics;

                string gradeLine;
                if (!getline(file, gradeLine) || gradeLine.empty() || gradeLine.front() != '|') continue;

                size_t first = gradeLine.find('|');
                size_t last = gradeLine.rfind('|');
                if (first == string::npos || last == string::npos || first == last) continue;

                string gradesStr = gradeLine.substr(first + 1, last - first - 1);
                stringstream gradeStream(gradesStr);
                vector<int> tempGrades;
                int grade;
                while (gradeStream >> grade) {
                    if (grade >= 1 && grade <= 10)
                        tempGrades.push_back(grade);
                }

                if (!tempGrades.empty()) {
                    grades->count = tempGrades.size();
                    grades->grades = new int[grades->count];
                    copy(tempGrades.begin(), tempGrades.end(), grades->grades);
                }
            }

            users.push_back(user);
        }
    }

    // Обновление глобальных данных
    if (isAdmin) {
        delete[] g_admins;
        g_adminCount = users.size();
        g_admins = new User[g_adminCount];
        copy(users.begin(), users.end(), g_admins);
    }
    else {
        delete[] g_students;
        g_studentCount = users.size();
        g_students = new User[g_studentCount];
        copy(users.begin(), users.end(), g_students);
    }
}
