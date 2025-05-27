#include"header.h"
#include"grades.h"
void addGrade(SubjectGrades& subject, int grade) {
    int* newGrades = new int[subject.count + 1];
    if (subject.grades) {
        copy(subject.grades, subject.grades + subject.count, newGrades);
        delete[] subject.grades;
    }
    newGrades[subject.count] = grade;
    subject.grades = newGrades;
    subject.count++;
}
void removeGrade(SubjectGrades& subject, int index) {
    if (index < 0 || index >= subject.count) return;
    if (subject.count == 1) {
        delete[] subject.grades;
        subject.grades = nullptr;
        subject.count = 0;
        return;
    }
    int* newGrades = new int[subject.count - 1];
    copy(subject.grades, subject.grades + index, newGrades);
    copy(subject.grades + index + 1, subject.grades + subject.count, newGrades + index);

    delete[] subject.grades;
    subject.grades = newGrades;
    subject.count--;
}
double calculateSubjectAverage(const SubjectGrades& grades) {
    if (grades.count == 0) return 0.0;
    double sum = 0;
    for (int i = 0; i < grades.count; ++i) {
        sum += grades.grades[i];
    }
    return sum / grades.count;
}
void calculateStudentAverage(StudentData& studentData) {
    double totalMarks = 0;
    int countMarks = 0;
    if (studentData.belLang.count > 0) {
        totalMarks += calculateSubjectAverage(studentData.belLang);
        countMarks++;
    }
    if (studentData.rusLang.count > 0) {
        totalMarks += calculateSubjectAverage(studentData.rusLang);
        countMarks++;
    }
    if (studentData.math.count > 0) {
        totalMarks += calculateSubjectAverage(studentData.math);
        countMarks++;
    }
    if (studentData.physics.count > 0) {
        totalMarks += calculateSubjectAverage(studentData.physics);
        countMarks++;
    }
    if (studentData.informatics.count > 0) {
        totalMarks += calculateSubjectAverage(studentData.informatics);
        countMarks++;
    }
    if (countMarks > 0) {
        studentData.average = totalMarks / countMarks;
    }
    else {
        studentData.average = 0.0;
    }
}
void printGrades(const SubjectGrades& grades) {
    if (grades.count == 0) {
        cout << "нет оценок\n";
        return;
    }
    for (int i = 0; i < grades.count; ++i) {
        cout << grades.grades[i];
        if (i < grades.count - 1) cout << ", ";
    }
    cout << " (ср. " << fixed << setprecision(2) << calculateSubjectAverage(grades) << ")";
}
