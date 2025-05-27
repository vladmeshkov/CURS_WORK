#pragma once
#include"header.h"
extern void addGrade(SubjectGrades& subject, int grade);
extern void removeGrade(SubjectGrades& subject, int index);
extern double calculateSubjectAverage(const SubjectGrades& grades);
extern void calculateStudentAverage(StudentData& studentData);
extern void printGrades(const SubjectGrades& grades);