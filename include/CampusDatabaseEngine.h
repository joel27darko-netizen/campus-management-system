#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include <sqlite3.h>
#include "Entities.h"
#include "Repositories.h"

// ====================== Database Engine & Indexing ======================
class CampusDatabaseEngine {
private:
    struct SqliteDeleter { void operator()(sqlite3* h) const { sqlite3_close(h); } };
    std::unique_ptr<sqlite3, SqliteDeleter> db; // sole owner of the connection handle

    UserRepository       userRepo;
    StudentRepository    studentRepo;
    TeacherRepository    teacherRepo;
    StaffRepository      staffRepo;
    AttendanceRepository attendanceRepo;
    GradeRepository      gradeRepo;
    AuditRepository      auditRepo;

    std::vector<Student> students;
    std::vector<Teacher> teachers;
    std::vector<Staff>   staffMembers;

    std::unordered_map<int, size_t> studentIndex;
    std::unordered_map<int, size_t> teacherIndex;
    std::unordered_map<int, size_t> staffIndex;

    sqlite3* handle() const { return db.get(); }

    void buildIndices();

    template<typename T>
    T* hashLookup(std::vector<T>& vec, const std::unordered_map<int, size_t>& map, int targetId) {
        auto it = map.find(targetId);
        if (it != map.end()) return &vec[it->second];
        return nullptr;
    }

    // Only used for fixed DDL/migration statements that contain no user input.
    // Schema failures here are non-fatal by design (e.g. "duplicate column"
    // during migration is expected on repeated runs) so this intentionally
    // does not throw; genuine open failures are handled in initDatabase().
    void executeSchemaStatement(const std::string& query);

    void initDatabase();
    void loadFromDatabase();

    // Best-effort audit logging: a failure to write the audit trail itself
    // should never take down the operation it was trying to record.
    void safeAudit(const std::string& action, const std::string& details);

public:
    std::string currentUserRole; // Tracks logged-in user authorization level
    std::string currentUsername; // Tracks logged-in username, for audit attribution

    CampusDatabaseEngine();

    bool login();
    void logout();

    // ====================== CORE CRUD OPERATIONS ======================
    void addRecord(int type);
    void viewRecordById(int type, int targetId);
    void updateRecord(int type);
    void deleteRecord(int type);

    // ====================== MODULES ======================
    void searchByName(int type, const std::string& query);
    void advancedSearch(int type);
    void displayStatistics();
    void markAttendance(int targetId);
    void viewAttendance(int targetId);
    void assignGrade(int studentId);
    void viewGrades(int studentId);
    void calculateGPA(int studentId);
    void listAll(int type);
    void viewAuditTrail();
    void exportToCSV();
};
