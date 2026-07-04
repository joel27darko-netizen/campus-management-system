#pragma once
#include <string>
#include <vector>
#include <array>
#include <optional>
#include <sqlite3.h>
#include "Entities.h"
#include "Stmt.h"

// ====================== Repository Layer ======================
// Each repository owns all SQL for one table/domain concern. CampusDatabaseEngine
// never writes raw SQL against user data - it always calls through a repository.

class UserRepository {
    sqlite3* db;
public:
    explicit UserRepository(sqlite3* d) : db(d) {}

    void seedDefaults();
    void insertIfAbsent(const std::string& username, const std::string& passwordHash, const std::string& role);
    std::optional<std::string> authenticate(const std::string& username, const std::string& passwordHash);
};

class StudentRepository {
    sqlite3* db;
    Student mapRow(Stmt& st);
public:
    explicit StudentRepository(sqlite3* d) : db(d) {}

    void insert(const Student& s);
    void updateName(int id, const std::string& name);
    void updateFee(int id, int fee);
    void remove(int id);
    std::vector<Student> findAll();
};

class TeacherRepository {
    sqlite3* db;
    Teacher mapRow(Stmt& st);
public:
    explicit TeacherRepository(sqlite3* d) : db(d) {}

    void insert(const Teacher& t);
    void updateName(int id, const std::string& name);
    void updateSalary(int id, int salary);
    void remove(int id);
    std::vector<Teacher> findAll();
};

class StaffRepository {
    sqlite3* db;
    Staff mapRow(Stmt& st);
public:
    explicit StaffRepository(sqlite3* d) : db(d) {}

    void insert(const Staff& s);
    void updateName(int id, const std::string& name);
    void updateSalary(int id, int salary);
    void remove(int id);
    std::vector<Staff> findAll();
};

class AttendanceRepository {
    sqlite3* db;
public:
    explicit AttendanceRepository(sqlite3* d) : db(d) {}

    void mark(int memberId, const std::string& date, const std::string& status);
    void removeForMember(int memberId);

    // Returns list of (date, status) pairs, most recent first
    std::vector<std::pair<std::string, std::string>> findForMember(int memberId);
};

class GradeRepository {
    sqlite3* db;
public:
    explicit GradeRepository(sqlite3* d) : db(d) {}

    bool exists(int studentId, const std::string& subject);
    void upsert(int studentId, const std::string& subject, const std::string& grade);
    void removeForStudent(int studentId);
    std::vector<std::pair<std::string, std::string>> findForStudent(int studentId);
};

// AuditRepository logs who did what, and when, so every sensitive action
// (login, record creation, edits, deletions, grading) leaves a durable trail.
class AuditRepository {
    sqlite3* db;
public:
    explicit AuditRepository(sqlite3* d) : db(d) {}

    void log(const std::string& username, const std::string& action, const std::string& details);

    // Most recent entries first
    std::vector<std::array<std::string, 4>> recent(int limit);
};
