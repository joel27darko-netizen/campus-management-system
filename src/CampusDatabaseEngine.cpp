#include "CampusDatabaseEngine.h"
#include "InputValidator.h"
#include "Utils.h"
#include "Exceptions.h"
#include "Transaction.h"
#include <iostream>
#include <algorithm>
#include <fstream>
#include <iomanip>

using namespace std;

void CampusDatabaseEngine::buildIndices() {
    sort(students.begin(), students.end(), [](const Student& a, const Student& b) { return a.getId() < b.getId(); });
    sort(teachers.begin(), teachers.end(), [](const Teacher& a, const Teacher& b) { return a.getId() < b.getId(); });
    sort(staffMembers.begin(), staffMembers.end(), [](const Staff& a, const Staff& b) { return a.getId() < b.getId(); });

    studentIndex.clear(); teacherIndex.clear(); staffIndex.clear();
    for (size_t i = 0; i < students.size(); ++i) studentIndex[students[i].getId()] = i;
    for (size_t i = 0; i < teachers.size(); ++i) teacherIndex[teachers[i].getId()] = i;
    for (size_t i = 0; i < staffMembers.size(); ++i) staffIndex[staffMembers[i].getId()] = i;
}

void CampusDatabaseEngine::executeSchemaStatement(const string& query) {
    char* errMsg = nullptr;
    if (sqlite3_exec(handle(), query.c_str(), nullptr, 0, &errMsg) != SQLITE_OK) {
        string errorStr = errMsg ? errMsg : "";
        if (errorStr.find("duplicate column name") == string::npos) {
            cerr << "SQL Error: " << errorStr << "\n";
        }
        sqlite3_free(errMsg);
    }
}

void CampusDatabaseEngine::initDatabase() {
    sqlite3* raw = nullptr;
    if (sqlite3_open("campus.db", &raw) != SQLITE_OK) {
        string msg = string("Cannot open database: ") + (raw ? sqlite3_errmsg(raw) : "unknown error");
        if (raw) sqlite3_close(raw);
        throw DatabaseException(msg);
    }
    db.reset(raw);

    executeSchemaStatement("CREATE TABLE IF NOT EXISTS Users (username TEXT PRIMARY KEY, passwordHash TEXT, role TEXT);");
    // Silent Migration: Adds the role column if it doesn't exist on older databases
    executeSchemaStatement("ALTER TABLE Users ADD COLUMN role TEXT DEFAULT 'ADMIN';");

    executeSchemaStatement("CREATE TABLE IF NOT EXISTS Students (id INTEGER PRIMARY KEY, name TEXT, cls INTEGER, section TEXT, fee INTEGER, fatherName TEXT, motherName TEXT);");
    executeSchemaStatement("CREATE TABLE IF NOT EXISTS Teachers (id INTEGER PRIMARY KEY, name TEXT, salary INTEGER, experience INTEGER, assignedClass INTEGER, subjectCode INTEGER, subject TEXT, qualification TEXT);");
    executeSchemaStatement("CREATE TABLE IF NOT EXISTS Staff (id INTEGER PRIMARY KEY, name TEXT, salary INTEGER, deptCode INTEGER, department TEXT);");
    executeSchemaStatement("CREATE TABLE IF NOT EXISTS Attendance (id INTEGER PRIMARY KEY AUTOINCREMENT, memberId INTEGER, date TEXT, status TEXT);");
    executeSchemaStatement("CREATE TABLE IF NOT EXISTS Grades (id INTEGER PRIMARY KEY AUTOINCREMENT, studentId INTEGER, subject TEXT, grade TEXT);");
    executeSchemaStatement("CREATE TABLE IF NOT EXISTS AuditLog (id INTEGER PRIMARY KEY AUTOINCREMENT, timestamp TEXT, username TEXT, action TEXT, details TEXT);");
}

void CampusDatabaseEngine::loadFromDatabase() {
    students = studentRepo.findAll();
    teachers = teacherRepo.findAll();
    staffMembers = staffRepo.findAll();
    buildIndices();
}

void CampusDatabaseEngine::safeAudit(const string& action, const string& details) {
    try {
        auditRepo.log(currentUsername, action, details);
    } catch (const exception& e) {
        cerr << "[Audit logging failed: " << e.what() << "]\n";
    }
}

CampusDatabaseEngine::CampusDatabaseEngine()
    : db(nullptr, SqliteDeleter{}),
      userRepo(nullptr), studentRepo(nullptr), teacherRepo(nullptr),
      staffRepo(nullptr), attendanceRepo(nullptr), gradeRepo(nullptr), auditRepo(nullptr) {
    initDatabase(); // may throw DatabaseException - propagates to main()
    // Repositories are bound to the real handle after the connection is open.
    userRepo       = UserRepository(handle());
    studentRepo    = StudentRepository(handle());
    teacherRepo    = TeacherRepository(handle());
    staffRepo      = StaffRepository(handle());
    attendanceRepo = AttendanceRepository(handle());
    gradeRepo      = GradeRepository(handle());
    auditRepo      = AuditRepository(handle());
    userRepo.seedDefaults();
    loadFromDatabase();
    currentUserRole = "";
    currentUsername = "";
}

bool CampusDatabaseEngine::login() {
    try {
        cout << "\n=========================================\n       SYSTEM LOGIN REQUIRED\n=========================================\n";
        cout << "Hint: Default accounts:\n - admin/admin123\n - teacher/teach123\n - staff/staff123\n";
        string user, pass;
        cout << "Username: "; cin >> user;
        cout << "Password: "; cin >> pass;
        clearInputBuffer();
        user = InputValidator::trim(user);
        pass = InputValidator::trim(pass);

        if (user.empty() || pass.empty()) {
            cout << "\nAccess Denied. Username and password cannot be blank.\n";
            return false;
        }

        auto role = userRepo.authenticate(user, hashPassword(pass));
        if (role) {
            currentUserRole = *role;
            currentUsername = user;
            cout << "\nAccess Granted. Welcome, " << user << "!\n";
            cout << "Authorization Level: " << currentUserRole << "\n";
            safeAudit("LOGIN", "Successful login as " + currentUserRole);
            return true;
        } else {
            cout << "\nAccess Denied. Incorrect credentials.\n";
            try { auditRepo.log(user, "LOGIN_FAILED", "Incorrect credentials"); }
            catch (const exception& e) { cerr << "[Audit logging failed: " << e.what() << "]\n"; }
            return false;
        }
    } catch (const exception& e) {
        cerr << "\nA system error prevented login: " << e.what() << "\nPlease try again.\n";
        clearInputBuffer();
        return false;
    }
}

void CampusDatabaseEngine::logout() {
    safeAudit("LOGOUT", "");
    currentUserRole = "";
    currentUsername = "";
}

// ====================== CORE CRUD OPERATIONS ======================

void CampusDatabaseEngine::addRecord(int type) {
    try {
        Transaction tx(handle());

        if (type == 1) {
            Student s; s.inputDetails(students);
            studentRepo.insert(s);
            students.push_back(s);
            safeAudit("ADD_STUDENT", "id=" + to_string(s.getId()) + " name=" + s.getName());
        } else if (type == 2) {
            Teacher t; t.inputDetails(teachers);
            teacherRepo.insert(t);
            teachers.push_back(t);
            safeAudit("ADD_TEACHER", "id=" + to_string(t.getId()) + " name=" + t.getName());
        } else if (type == 3) {
            Staff st; st.inputDetails(staffMembers);
            staffRepo.insert(st);
            staffMembers.push_back(st);
            safeAudit("ADD_STAFF", "id=" + to_string(st.getId()) + " name=" + st.getName());
        } else {
            return; // nothing to commit
        }

        tx.commit();
        buildIndices();
    } catch (const exception& e) {
        cerr << "\nFailed to add record: " << e.what() << "\nNo changes were saved.\n";
    }
}

void CampusDatabaseEngine::viewRecordById(int type, int targetId) {
    if (type == 1) { auto* r = hashLookup(students, studentIndex, targetId); if (r) { r->displayData(); return; } }
    else if (type == 2) { auto* r = hashLookup(teachers, teacherIndex, targetId); if (r) { r->displayData(); return; } }
    else if (type == 3) { auto* r = hashLookup(staffMembers, staffIndex, targetId); if (r) { r->displayData(); return; } }
    cout << "No record found with ID " << targetId << ".\n";
}

void CampusDatabaseEngine::updateRecord(int type) {
    int targetId = InputValidator::readInt("Enter ID to update: ");

    bool exists = false;
    if (type == 1) exists = (hashLookup(students, studentIndex, targetId) != nullptr);
    else if (type == 2) exists = (hashLookup(teachers, teacherIndex, targetId) != nullptr);
    else if (type == 3) exists = (hashLookup(staffMembers, staffIndex, targetId) != nullptr);

    if (!exists) { cout << "ID not found.\n"; return; }

    // Name is optional here (blank = keep current), so blank input is allowed,
    // but anything provided is still trimmed and digit-checked like other names.
    string newName = InputValidator::readAlphaName("Enter New Name (leave blank to keep current): ", true);

    int numericField;
    if (type == 1) numericField = InputValidator::readInt("Enter New Fee Balance (-1 to skip): ");
    else numericField = InputValidator::readInt("Enter New Salary (-1 to skip): ");

    try {
        {
            Transaction tx(handle());

            if (!newName.empty()) {
                if (type == 1) studentRepo.updateName(targetId, newName);
                else if (type == 2) teacherRepo.updateName(targetId, newName);
                else if (type == 3) staffRepo.updateName(targetId, newName);
            }

            if (numericField >= 0) {
                if (type == 1) studentRepo.updateFee(targetId, numericField);
                else if (type == 2) teacherRepo.updateSalary(targetId, numericField);
                else if (type == 3) staffRepo.updateSalary(targetId, numericField);
            }

            tx.commit();
        }

        safeAudit("UPDATE_RECORD",
            "type=" + to_string(type) + " id=" + to_string(targetId) +
            (newName.empty() ? "" : " name->" + newName) +
            (numericField >= 0 ? " field->" + to_string(numericField) : ""));

        loadFromDatabase();
        cout << "Record updated successfully.\n";
    } catch (const exception& e) {
        cerr << "\nFailed to update record: " << e.what() << "\nNo changes were saved.\n";
    }
}

void CampusDatabaseEngine::deleteRecord(int type) {
    int targetId = InputValidator::readInt("Enter ID to delete: ");

    bool exists = false;
    if (type == 1) exists = (hashLookup(students, studentIndex, targetId) != nullptr);
    else if (type == 2) exists = (hashLookup(teachers, teacherIndex, targetId) != nullptr);
    else if (type == 3) exists = (hashLookup(staffMembers, staffIndex, targetId) != nullptr);

    if (!exists) { cout << "ID not found.\n"; return; }

    char confirm = InputValidator::readCharFromSet(
        "Are you sure you want to permanently delete ID " + to_string(targetId) + "? (y/n): ", "yn");
    if (confirm != 'y') { cout << "Deletion cancelled.\n"; return; }

    try {
        // Deleting a record touches up to three tables (the record itself, its
        // attendance history, and - for students - grades). Wrapped in a
        // transaction so a mid-way failure can't leave orphaned rows behind.
        {
            Transaction tx(handle());

            if (type == 1) studentRepo.remove(targetId);
            else if (type == 2) teacherRepo.remove(targetId);
            else if (type == 3) staffRepo.remove(targetId);

            attendanceRepo.removeForMember(targetId);
            if (type == 1) gradeRepo.removeForStudent(targetId);

            tx.commit();
        }

        safeAudit("DELETE_RECORD", "type=" + to_string(type) + " id=" + to_string(targetId));

        loadFromDatabase();
        cout << "Record and all associated data deleted successfully.\n";
    } catch (const exception& e) {
        cerr << "\nFailed to delete record: " << e.what() << "\nNo changes were saved.\n";
    }
}

// ====================== MODULES ======================
// Name search stays in-memory (already loaded), avoiding a query per
// keystroke-style search while keeping data access free of any
// concatenated SQL. It now checks more than just the primary name field,
// so a query can also surface records via secondary identifying details.

void CampusDatabaseEngine::searchByName(int type, const string& query) {
    string lowerQuery = toLowerCase(query);
    bool found = false;
    auto contains = [&](const string& field) { return toLowerCase(field).find(lowerQuery) != string::npos; };

    if (type == 1) {
        for (const auto& s : students) {
            if (contains(s.getName()) || contains(s.getFatherName()) || contains(s.getMotherName())) {
                s.displayData(); cout << "---\n"; found = true;
            }
        }
    } else if (type == 2) {
        for (const auto& t : teachers) {
            if (contains(t.getName()) || contains(t.getSubject()) || contains(t.getQualification())) {
                t.displayData(); cout << "---\n"; found = true;
            }
        }
    } else if (type == 3) {
        for (const auto& st : staffMembers) {
            if (contains(st.getName()) || contains(st.getDepartment())) {
                st.displayData(); cout << "---\n"; found = true;
            }
        }
    }

    if (!found) cout << "No records found matching '" << query << "'.\n";
}

// Advanced search: lets the user combine a free-text fragment with
// type-specific structured filters (class/section/fee range for
// students, subject/experience for teachers, department/salary range
// for staff). Any filter left blank/skipped is simply not applied, so a
// fully-blank search behaves like "list all" for that type.
void CampusDatabaseEngine::advancedSearch(int type) {
    string text = InputValidator::readNonEmptyLine(
        "Enter text to match in name/related fields (blank = match all): ", true);
    string lowerText = toLowerCase(text);
    auto contains = [&](const string& field) {
        return lowerText.empty() || toLowerCase(field).find(lowerText) != string::npos;
    };

    bool found = false;

    if (type == 1) {
        int clsFilter = InputValidator::readIntInRange("Filter by class (0 = any): ", 0, 12);

        char sectionFilter = 0;
        char secChoice = InputValidator::readCharFromSet(
            "Filter by section A-D (x = any): ", "abcdx");
        if (secChoice != 'x') sectionFilter = secChoice;

        int minFee = InputValidator::readInt("Minimum fee balance (-1 = any): ");
        int maxFee = InputValidator::readInt("Maximum fee balance (-1 = any): ");

        for (const auto& s : students) {
            if (!contains(s.getName()) && !contains(s.getFatherName()) && !contains(s.getMotherName())) continue;
            if (clsFilter != 0 && s.getClass() != clsFilter) continue;
            if (sectionFilter != 0 && s.getSection() != sectionFilter) continue;
            if (minFee >= 0 && s.getFee() < minFee) continue;
            if (maxFee >= 0 && s.getFee() > maxFee) continue;
            s.displayData(); cout << "---\n"; found = true;
        }
    } else if (type == 2) {
        int subjectFilter = InputValidator::readIntInRange("Filter by subject (0 = any, 1-5 as in menu): ", 0, 5);
        int minExperience = InputValidator::readInt("Minimum years of experience (-1 = any): ");

        for (const auto& t : teachers) {
            if (!contains(t.getName()) && !contains(t.getSubject()) && !contains(t.getQualification())) continue;
            if (subjectFilter != 0 && t.getSubjectCode() != subjectFilter) continue;
            if (minExperience >= 0 && t.getExperience() < minExperience) continue;
            t.displayData(); cout << "---\n"; found = true;
        }
    } else if (type == 3) {
        int deptFilter = InputValidator::readIntInRange("Filter by department (0 = any, 1-4 as in menu): ", 0, 4);
        int minSalary = InputValidator::readInt("Minimum salary (-1 = any): ");
        int maxSalary = InputValidator::readInt("Maximum salary (-1 = any): ");

        for (const auto& st : staffMembers) {
            if (!contains(st.getName()) && !contains(st.getDepartment())) continue;
            if (deptFilter != 0 && st.getDeptCode() != deptFilter) continue;
            if (minSalary >= 0 && st.getSalary() < minSalary) continue;
            if (maxSalary >= 0 && st.getSalary() > maxSalary) continue;
            st.displayData(); cout << "---\n"; found = true;
        }
    }

    if (!found) cout << "No records matched the given criteria.\n";
}

void CampusDatabaseEngine::displayStatistics() {
    cout << "\n=========================================\n            STATISTICS DASHBOARD         \n=========================================\n";
    cout << "--- Population Metrics ---\n";
    cout << "  Total Students : " << students.size() << "\n  Total Teachers : " << teachers.size() << "\n  Total Staff    : " << staffMembers.size() << "\n\n";
    long long totalFees = 0, totalTeacherSalary = 0, totalStaffSalary = 0;
    for (const auto& s : students) totalFees += s.getFee();
    for (const auto& t : teachers) totalTeacherSalary += t.getSalary();
    for (const auto& st : staffMembers) totalStaffSalary += st.getSalary();

    cout << "--- Financial Metrics ---\n";
    cout << "  Total Projected Fee Revenue : GHS " << totalFees << "\n  Total Teacher Payroll       : GHS " << totalTeacherSalary << "\n  Total Staff Payroll         : GHS " << totalStaffSalary << "\n";
    long long netBalance = totalFees - (totalTeacherSalary + totalStaffSalary);
    cout << "  Net Operating Balance       : GHS " << netBalance << "\n=========================================\n";
}

void CampusDatabaseEngine::markAttendance(int targetId) {
    string date = InputValidator::readDate("Enter Date (YYYY-MM-DD): ");
    int statusChoice = InputValidator::readIntInRange(
        "Status: 1. Present  2. Absent  3. Late\nChoice: ", 1, 3);
    string status = (statusChoice == 1) ? "Present" : (statusChoice == 2) ? "Absent" : "Late";
    try {
        attendanceRepo.mark(targetId, date, status);
        safeAudit("MARK_ATTENDANCE", "memberId=" + to_string(targetId) + " date=" + date + " status=" + status);
        cout << "Attendance marked successfully.\n";
    } catch (const exception& e) {
        cerr << "\nFailed to mark attendance: " << e.what() << "\n";
    }
}

void CampusDatabaseEngine::viewAttendance(int targetId) {
    try {
        cout << "\n--- Attendance Record for ID: " << targetId << " ---\n";
        for (const auto& [date, status] : attendanceRepo.findForMember(targetId))
            cout << "date: " << date << " | status: " << status << " |\n";
    } catch (const exception& e) {
        cerr << "\nFailed to load attendance: " << e.what() << "\n";
    }
}

void CampusDatabaseEngine::assignGrade(int studentId) {
    auto* r = hashLookup(students, studentIndex, studentId);
    if (!r) { cout << "Student ID not found.\n"; return; }

    cout << "\n--- Assigning grades for " << r->getName() << " ---\n";

    char continueInput = 'y';
    while (continueInput == 'y') {
        int subjectChoice = InputValidator::readIntInRange(
            "\nSubjects:\n  1. Science  2. Maths  3. English  4. Life Studies  5. French  0. Exit\nChoice: ", 0, 5);

        if (subjectChoice == 0) break;

        string rawGrade = InputValidator::readNonEmptyLine("Enter Grade (A, B, C, D, F): ");
        auto formattedGrade = InputValidator::normalizeGrade(rawGrade);
        if (!formattedGrade) {
            cout << "Invalid grade format. Please use A, B, C, D, or F.\n";
            continueInput = InputValidator::readCharFromSet(
                "\nAdd/Modify another grade for " + r->getName() + "? (y/n): ", "yn");
            continue;
        }

        try {
            bool alreadyExisted = gradeRepo.exists(studentId, SUBJECTS[subjectChoice]);
            gradeRepo.upsert(studentId, SUBJECTS[subjectChoice], *formattedGrade);
            safeAudit(alreadyExisted ? "UPDATE_GRADE" : "ADD_GRADE",
                "studentId=" + to_string(studentId) + " subject=" + SUBJECTS[subjectChoice] + " grade=" + *formattedGrade);
            if (alreadyExisted) cout << "Existing grade for " << SUBJECTS[subjectChoice] << " overwritten to " << *formattedGrade << ".\n";
            else cout << "Grade for " << SUBJECTS[subjectChoice] << " recorded successfully.\n";
        } catch (const exception& e) {
            cerr << "\nFailed to save grade: " << e.what() << "\n";
        }

        continueInput = InputValidator::readCharFromSet(
            "\nAdd/Modify another grade for " + r->getName() + "? (y/n): ", "yn");
    }
    cout << "Finished assigning grades for " << r->getName() << ".\n";
}

void CampusDatabaseEngine::viewGrades(int studentId) {
    auto* r = hashLookup(students, studentIndex, studentId);
    if (!r) { cout << "Student ID not found.\n"; return; }
    try {
        cout << "\n--- Academic Transcript: " << r->getName() << " ---\n";
        for (const auto& [subject, grade] : gradeRepo.findForStudent(studentId))
            cout << "subject: " << subject << " | grade: " << grade << " |\n";
    } catch (const exception& e) {
        cerr << "\nFailed to load transcript: " << e.what() << "\n";
    }
}

void CampusDatabaseEngine::calculateGPA(int studentId) {
    auto* r = hashLookup(students, studentIndex, studentId);
    if (!r) { cout << "Student ID not found.\n"; return; }

    try {
        auto grades = gradeRepo.findForStudent(studentId);
        if (grades.empty()) { cout << "No grades recorded for " << r->getName() << ".\n"; return; }

        double totalPoints = 0.0;
        for (const auto& [subject, g] : grades) {
            if      (g == "A") totalPoints += 4.0;
            else if (g == "B") totalPoints += 3.0;
            else if (g == "C") totalPoints += 2.0;
            else if (g == "D") totalPoints += 1.0;
            // F contributes 0.0
        }

        double gpa = totalPoints / grades.size();
        cout << "\n--- GPA Report for " << r->getName() << " ---\n";
        cout << "Total Classes Evaluated : " << grades.size() << "\n";
        cout << "Cumulative GPA          : " << fixed << setprecision(2) << gpa << " / 4.00\n";
    } catch (const exception& e) {
        cerr << "\nFailed to calculate GPA: " << e.what() << "\n";
    }
}

void CampusDatabaseEngine::listAll(int type) {
    if (type == 1) { for (const auto& s : students) { s.displayData(); cout << "---\n"; } }
    else if (type == 2) { for (const auto& t : teachers) { t.displayData(); cout << "---\n"; } }
    else if (type == 3) { for (const auto& st : staffMembers) { st.displayData(); cout << "---\n"; } }
}

void CampusDatabaseEngine::viewAuditTrail() {
    try {
        cout << "\n=========================================\n              AUDIT TRAIL (last 50)       \n=========================================\n";
        for (const auto& entry : auditRepo.recent(50)) {
            cout << entry[0] << " | user: " << entry[1] << " | " << entry[2];
            if (!entry[3].empty()) cout << " | " << entry[3];
            cout << "\n";
        }
    } catch (const exception& e) {
        cerr << "\nFailed to load audit trail: " << e.what() << "\n";
    }
}

void CampusDatabaseEngine::exportToCSV() {
    try {
        cout << "\nGenerating Reports...\n";

        ofstream stFile("Students_Report.csv");
        if (!stFile.is_open()) throw runtime_error("Could not open Students_Report.csv for writing");
        stFile << "ID,Name,Class,Section,Fee Balance\n";
        for (const auto& s : students) stFile << s.getId() << "," << s.getName() << "," << s.getClass() << "," << s.getSection() << "," << s.getFee() << "\n";
        stFile.close();

        ofstream tFile("Teachers_Report.csv");
        if (!tFile.is_open()) throw runtime_error("Could not open Teachers_Report.csv for writing");
        tFile << "ID,Name,Subject,Assigned Class,Salary\n";
        for (const auto& t : teachers) tFile << t.getId() << "," << t.getName() << "," << t.getSubject() << "," << t.getAssignedClass() << "," << t.getSalary() << "\n";
        tFile.close();

        ofstream sfFile("Staff_Report.csv");
        if (!sfFile.is_open()) throw runtime_error("Could not open Staff_Report.csv for writing");
        sfFile << "ID,Name,Department,Salary\n";
        for (const auto& st : staffMembers) sfFile << st.getId() << "," << st.getName() << "," << st.getDepartment() << "," << st.getSalary() << "\n";
        sfFile.close();

        cout << "Exports completed to CSV.\n";
        safeAudit("EXPORT_CSV", "Exported Students/Teachers/Staff reports");
    } catch (const exception& e) {
        cerr << "\nCSV export failed: " << e.what() << "\n";
    }
}
