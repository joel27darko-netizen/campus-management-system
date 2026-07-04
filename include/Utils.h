#pragma once
#include <string>

// ====================== Lookup Tables ======================
extern const std::string SUBJECTS[6];
extern const std::string DEPARTMENTS[5];

// ====================== Utilities & Security ======================
void clearInputBuffer();
void waitForEnter();

std::string toUpperCase(std::string str);
std::string toLowerCase(std::string str);

// DJB2 Hash Function
std::string hashPassword(const std::string& password);
