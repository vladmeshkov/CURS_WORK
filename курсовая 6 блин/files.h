#pragma once
#include"header.h"
extern void checkAndCreateFiles(const string& adminsFile, const string& studentsFile);
extern void loadUsersFromFile(const string& filename, bool isAdmin);
extern void saveUsersToFile(const string& filename, bool isAdmin);
