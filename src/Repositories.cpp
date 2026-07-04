#include "Repositories.h"
#include "Utils.h"

using namespace std;

// ====================== UserRepository ======================
void UserRepository::seedDefaults() {
    insertIfAbsent("admin",   hashPassword("admin123"), "ADMIN");
    insertIfAbsent("teacher", hashPassword("teach123"), "TEACHER");
    insertIfAbsent("staff",   hashPassword("staff123"), "STAFF");
}

void UserRepository::insertIfAbsent(const string& username, const string& passwordHash, const string& role) {
    Stmt st(db, "INSERT OR IGNORE INTO Users (username, passwordHash, role) VALUES (?, ?, ?);");
    st.bind(1, username).bind(2, passwordHash).bind(3, role);
    st.execute();
}

optional<string> UserRepository::authenticate(const string& username, const string& passwordHash) {
    Stmt st(db, "SELECT role FROM Users WHERE username=? AND passwordHash=?;");
    st.bind(1, username).bind(2, passwordHash);
    if (st.step()) return st.getText(0);
    return nullopt;
}

// ====================== StudentRepository ======================
Student StudentRepository::mapRow(Stmt& st) {
    Student s;
    s.setId(st.getInt(0));
    s.setName(st.getText(1));
    s.setClass(static_cast<short>(st.getInt(2)));
    string sec = st.getText(3);
    s.setSection(sec.empty() ? ' ' : sec[0]);
    s.setFee(st.getInt(4));
    s.setFatherName(st.getText(5));
    s.setMotherName(st.getText(6));
    return s;
}

void StudentRepository::insert(const Student& s) {
    Stmt st(db, "INSERT INTO Students (id, name, cls, section, fee, fatherName, motherName) VALUES (?, ?, ?, ?, ?, ?, ?);");
    st.bind(1, s.getId()).bind(2, s.getName()).bind(3, (int)s.getClass())
      .bind(4, string(1, s.getSection())).bind(5, s.getFee())
      .bind(6, s.getFatherName()).bind(7, s.getMotherName());
    st.execute();
}

void StudentRepository::updateName(int id, const string& name) {
    Stmt st(db, "UPDATE Students SET name=? WHERE id=?;");
    st.bind(1, name).bind(2, id);
    st.execute();
}

void StudentRepository::updateFee(int id, int fee) {
    Stmt st(db, "UPDATE Students SET fee=? WHERE id=?;");
    st.bind(1, fee).bind(2, id);
    st.execute();
}

void StudentRepository::remove(int id) {
    Stmt st(db, "DELETE FROM Students WHERE id=?;");
    st.bind(1, id);
    st.execute();
}

vector<Student> StudentRepository::findAll() {
    vector<Student> out;
    Stmt st(db, "SELECT id, name, cls, section, fee, fatherName, motherName FROM Students;");
    while (st.step()) out.push_back(mapRow(st));
    return out;
}

// ====================== TeacherRepository ======================
Teacher TeacherRepository::mapRow(Stmt& st) {
    Teacher t;
    t.setId(st.getInt(0));
    t.setName(st.getText(1));
    t.setSalary(st.getInt(2));
    t.setExperience(static_cast<short>(st.getInt(3)));
    t.setAssignedClass(static_cast<short>(st.getInt(4)));
    t.setSubjectCode(static_cast<short>(st.getInt(5)));
    t.setSubject(st.getText(6));
    t.setQualification(st.getText(7));
    return t;
}

void TeacherRepository::insert(const Teacher& t) {
    Stmt st(db, "INSERT INTO Teachers (id, name, salary, experience, assignedClass, subjectCode, subject, qualification) VALUES (?, ?, ?, ?, ?, ?, ?, ?);");
    st.bind(1, t.getId()).bind(2, t.getName()).bind(3, t.getSalary())
      .bind(4, (int)t.getExperience()).bind(5, (int)t.getAssignedClass())
      .bind(6, (int)t.getSubjectCode()).bind(7, t.getSubject()).bind(8, t.getQualification());
    st.execute();
}

void TeacherRepository::updateName(int id, const string& name) {
    Stmt st(db, "UPDATE Teachers SET name=? WHERE id=?;");
    st.bind(1, name).bind(2, id);
    st.execute();
}

void TeacherRepository::updateSalary(int id, int salary) {
    Stmt st(db, "UPDATE Teachers SET salary=? WHERE id=?;");
    st.bind(1, salary).bind(2, id);
    st.execute();
}

void TeacherRepository::remove(int id) {
    Stmt st(db, "DELETE FROM Teachers WHERE id=?;");
    st.bind(1, id);
    st.execute();
}

vector<Teacher> TeacherRepository::findAll() {
    vector<Teacher> out;
    Stmt st(db, "SELECT id, name, salary, experience, assignedClass, subjectCode, subject, qualification FROM Teachers;");
    while (st.step()) out.push_back(mapRow(st));
    return out;
}

// ====================== StaffRepository ======================
Staff StaffRepository::mapRow(Stmt& st) {
    Staff s;
    s.setId(st.getInt(0));
    s.setName(st.getText(1));
    s.setSalary(st.getInt(2));
    s.setDeptCode(static_cast<short>(st.getInt(3)));
    s.setDepartment(st.getText(4));
    return s;
}

void StaffRepository::insert(const Staff& s) {
    Stmt st(db, "INSERT INTO Staff (id, name, salary, deptCode, department) VALUES (?, ?, ?, ?, ?);");
    st.bind(1, s.getId()).bind(2, s.getName()).bind(3, s.getSalary())
      .bind(4, (int)s.getDeptCode()).bind(5, s.getDepartment());
    st.execute();
}

void StaffRepository::updateName(int id, const string& name) {
    Stmt st(db, "UPDATE Staff SET name=? WHERE id=?;");
    st.bind(1, name).bind(2, id);
    st.execute();
}

void StaffRepository::updateSalary(int id, int salary) {
    Stmt st(db, "UPDATE Staff SET salary=? WHERE id=?;");
    st.bind(1, salary).bind(2, id);
    st.execute();
}

void StaffRepository::remove(int id) {
    Stmt st(db, "DELETE FROM Staff WHERE id=?;");
    st.bind(1, id);
    st.execute();
}

vector<Staff> StaffRepository::findAll() {
    vector<Staff> out;
    Stmt st(db, "SELECT id, name, salary, deptCode, department FROM Staff;");
    while (st.step()) out.push_back(mapRow(st));
    return out;
}

// ====================== AttendanceRepository ======================
void AttendanceRepository::mark(int memberId, const string& date, const string& status) {
    Stmt st(db, "INSERT INTO Attendance (memberId, date, status) VALUES (?, ?, ?);");
    st.bind(1, memberId).bind(2, date).bind(3, status);
    st.execute();
}

void AttendanceRepository::removeForMember(int memberId) {
    Stmt st(db, "DELETE FROM Attendance WHERE memberId=?;");
    st.bind(1, memberId);
    st.execute();
}

vector<pair<string, string>> AttendanceRepository::findForMember(int memberId) {
    vector<pair<string, string>> out;
    Stmt st(db, "SELECT date, status FROM Attendance WHERE memberId=? ORDER BY date DESC;");
    st.bind(1, memberId);
    while (st.step()) out.emplace_back(st.getText(0), st.getText(1));
    return out;
}

// ====================== GradeRepository ======================
bool GradeRepository::exists(int studentId, const string& subject) {
    Stmt st(db, "SELECT COUNT(*) FROM Grades WHERE studentId=? AND subject=?;");
    st.bind(1, studentId).bind(2, subject);
    if (st.step()) return st.getInt(0) > 0;
    return false;
}

void GradeRepository::upsert(int studentId, const string& subject, const string& grade) {
    if (exists(studentId, subject)) {
        Stmt st(db, "UPDATE Grades SET grade=? WHERE studentId=? AND subject=?;");
        st.bind(1, grade).bind(2, studentId).bind(3, subject);
        st.execute();
    } else {
        Stmt st(db, "INSERT INTO Grades (studentId, subject, grade) VALUES (?, ?, ?);");
        st.bind(1, studentId).bind(2, subject).bind(3, grade);
        st.execute();
    }
}

void GradeRepository::removeForStudent(int studentId) {
    Stmt st(db, "DELETE FROM Grades WHERE studentId=?;");
    st.bind(1, studentId);
    st.execute();
}

vector<pair<string, string>> GradeRepository::findForStudent(int studentId) {
    vector<pair<string, string>> out;
    Stmt st(db, "SELECT subject, grade FROM Grades WHERE studentId=?;");
    st.bind(1, studentId);
    while (st.step()) out.emplace_back(st.getText(0), st.getText(1));
    return out;
}

// ====================== AuditRepository ======================
void AuditRepository::log(const string& username, const string& action, const string& details) {
    Stmt st(db, "INSERT INTO AuditLog (timestamp, username, action, details) VALUES (datetime('now', 'localtime'), ?, ?, ?);");
    st.bind(1, username).bind(2, action).bind(3, details);
    st.execute();
}

vector<array<string, 4>> AuditRepository::recent(int limit) {
    vector<array<string, 4>> out;
    Stmt st(db, "SELECT timestamp, username, action, details FROM AuditLog ORDER BY id DESC LIMIT ?;");
    st.bind(1, limit);
    while (st.step()) out.push_back({ st.getText(0), st.getText(1), st.getText(2), st.getText(3) });
    return out;
}
