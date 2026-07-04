#include "Menu.h"
#include "InputValidator.h"
#include "Utils.h"
#include <iostream>
#include <cstdlib>

using namespace std;

void menuAdd(CampusDatabaseEngine& db) {
    int choice = InputValidator::readIntInRange("\n--- Add New Record ---\n1. Student\n2. Teacher\n3. Staff\nChoice: ", 1, 3);
    db.addRecord(choice); waitForEnter();
}

void menuView(CampusDatabaseEngine& db) {
    int choice = InputValidator::readIntInRange(
        "\n--- View & Search Records ---\n1. Search by ID (Exact Match)\n2. Search by Name/Related Field (Partial Match)\n3. List All Records\n4. Advanced Search (multiple criteria)\nChoice: ", 1, 4);

    if (choice == 1) {
        int type = InputValidator::readIntInRange("\n1. Student  2. Teacher  3. Staff\nChoice: ", 1, 3);
        int id = InputValidator::readInt("Enter ID: ");
        db.viewRecordById(type, id);
    } else if (choice == 2) {
        int type = InputValidator::readIntInRange("\n1. Student  2. Teacher  3. Staff\nChoice: ", 1, 3);
        string name = InputValidator::readNonEmptyLine("Enter Search Text: ");
        db.searchByName(type, name);
    } else if (choice == 3) {
        int type = InputValidator::readIntInRange("\n1. Students  2. Teachers  3. Staff\nChoice: ", 1, 3);
        db.listAll(type);
    } else if (choice == 4) {
        int type = InputValidator::readIntInRange("\n1. Student  2. Teacher  3. Staff\nChoice: ", 1, 3);
        db.advancedSearch(type);
    }
    waitForEnter();
}

void menuUpdate(CampusDatabaseEngine& db) {
    int choice = InputValidator::readIntInRange("\n--- Update Record ---\n1. Student\n2. Teacher\n3. Staff\nChoice: ", 1, 3);
    db.updateRecord(choice); waitForEnter();
}

void menuDelete(CampusDatabaseEngine& db) {
    int choice = InputValidator::readIntInRange("\n--- Delete Record ---\n1. Student\n2. Teacher\n3. Staff\nChoice: ", 1, 3);
    db.deleteRecord(choice); waitForEnter();
}

void menuAttendance(CampusDatabaseEngine& db) {
    int choice = InputValidator::readIntInRange("\n--- Attendance Management ---\n1. Mark Attendance\n2. View Attendance\nChoice: ", 1, 2);
    int id = InputValidator::readInt("Enter Member ID: ");
    if (choice == 1) db.markAttendance(id); else if (choice == 2) db.viewAttendance(id);
    waitForEnter();
}

void menuGrades(CampusDatabaseEngine& db) {
    int choice = InputValidator::readIntInRange(
        "\n--- Grade & GPA Management ---\n1. Assign Student Grade\n2. View Student Transcript\n3. Calculate Student GPA\nChoice: ", 1, 3);
    int id = InputValidator::readInt("Enter Student ID: ");
    if (choice == 1) db.assignGrade(id); else if (choice == 2) db.viewGrades(id); else if (choice == 3) db.calculateGPA(id);
    waitForEnter();
}

bool homeScreen(CampusDatabaseEngine& db) {
    int choice = 0;
    cout << "\n=========================================\n"
         << "         CAMPUS MANAGEMENT SYSTEM        \n"
         << "         Role: [" << db.currentUserRole << "]\n"
         << "=========================================\n";

    cout << "1. View & Search Records\n";
    cout << "2. Manage Attendance\n";

    if (db.currentUserRole == "ADMIN" || db.currentUserRole == "TEACHER") {
        cout << "3. Manage Grades & GPA\n";
    }

    if (db.currentUserRole == "ADMIN") {
        cout << "4. Add New Record\n";
        cout << "5. Update Existing Record\n";
        cout << "6. Delete a Record\n";
        cout << "7. Statistics Dashboard\n";
        cout << "8. Export Data to CSV\n";
        cout << "10. View Audit Trail\n";
    }

    cout << "9. Logout\n";
    cout << "0. Exit System\nChoice: ";

    if (!(cin >> choice)) { clearInputBuffer(); return true; }
    clearInputBuffer();

    if (choice == 3 && db.currentUserRole == "STAFF") {
        cout << "\nAccess Denied. Insufficient privileges.\n"; waitForEnter(); return true;
    }
    if (((choice >= 4 && choice <= 8) || choice == 10) && db.currentUserRole != "ADMIN") {
        cout << "\nAccess Denied. Administrator privileges required.\n"; waitForEnter(); return true;
    }

    try {
        switch (choice) {
            case 1: menuView(db);       break;
            case 2: menuAttendance(db); break;
            case 3: menuGrades(db);     break;
            case 4: menuAdd(db);        break;
            case 5: menuUpdate(db);     break;
            case 6: menuDelete(db);     break;
            case 7: db.displayStatistics(); waitForEnter(); break;
            case 8: db.exportToCSV();       waitForEnter(); break;
            case 10: db.viewAuditTrail();   waitForEnter(); break;
            case 9:
                cout << "\nLogging out...\n";
                db.logout();
                return false;
            case 0:
                cout << "\nShutting down...\n";
                exit(0);
            default:
                cout << "\nInvalid Selection.\n";
                break;
        }
    } catch (const exception& e) {
        // Last line of defense: any unexpected failure inside a menu action
        // is reported and the user is returned to the home screen instead of
        // the whole program crashing.
        cerr << "\nAn unexpected error occurred: " << e.what() << "\n";
        clearInputBuffer();
        waitForEnter();
    }
    return true;
}
