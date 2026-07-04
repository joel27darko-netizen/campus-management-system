#pragma once
#include "CampusDatabaseEngine.h"

// ====================== Menu Controllers ======================
void menuAdd(CampusDatabaseEngine& db);
void menuView(CampusDatabaseEngine& db);
void menuUpdate(CampusDatabaseEngine& db);
void menuDelete(CampusDatabaseEngine& db);
void menuAttendance(CampusDatabaseEngine& db);
void menuGrades(CampusDatabaseEngine& db);

// Returns false when the user has logged out (caller should re-prompt login);
// returns true to keep looping on the home screen.
bool homeScreen(CampusDatabaseEngine& db);
