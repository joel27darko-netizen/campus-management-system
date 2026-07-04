#pragma once
#include <string>
#include <vector>

// ====================== Base Classes ======================
class SchoolMember {
protected:
    int    id;
    std::string name;

public:
    SchoolMember() : id(0), name("") {}
    virtual ~SchoolMember() = default;

    int    getId()   const { return id; }
    void   setId(int v)    { id = v; }
    std::string getName() const { return name; }
    void   setName(const std::string& v) { name = v; }
};

class Employee : public SchoolMember {
protected:
    int salary;

public:
    Employee() : salary(0) {}
    virtual ~Employee() = default;

    int  getSalary()      const { return salary; }
    void setSalary(int v)       { if (v >= 0) salary = v; }
    void deductSalary(int v)    { if (v > 0 && v <= salary) salary -= v; }
};

// ====================== Entity Classes ======================
class Student : public SchoolMember {
private:
    int    fee;
    short  cls;
    char   section;
    std::string fatherName;
    std::string motherName;

public:
    Student() : fee(0), cls(0), section(' ') {}

    int    getFee()          const { return fee; }
    void   setFee(int v)           { if (v >= 0) fee = v; }
    short  getClass()        const { return cls; }
    void   setClass(short v)       { if (v >= 1 && v <= 12) cls = v; }
    char   getSection()      const { return section; }
    void   setSection(char v)      { section = static_cast<char>(tolower(v)); }
    std::string getFatherName()   const { return fatherName; }
    void   setFatherName(const std::string& v) { fatherName = v; }
    std::string getMotherName()   const { return motherName; }
    void   setMotherName(const std::string& v) { motherName = v; }

    void generateId(const std::vector<Student>& records);
    void inputDetails(const std::vector<Student>& records);
    void displayData() const;
};

class Teacher : public Employee {
private:
    std::string subject; std::string qualification;
    short  experience; short  assignedClass; short  subjectCode;

public:
    Teacher() : experience(0), assignedClass(0), subjectCode(0) {}

    short  getAssignedClass() const { return assignedClass; }
    void   setAssignedClass(short v) { if (v >= 1 && v <= 12) assignedClass = v; }
    short  getSubjectCode() const { return subjectCode; }
    void   setSubjectCode(short v) { if (v >= 1 && v <= 5) subjectCode = v; }
    std::string getSubject() const { return subject; }
    void   setSubject(const std::string& v) { subject = v; }
    std::string getQualification() const { return qualification; }
    void   setQualification(const std::string& v) { qualification = v; }
    short  getExperience() const { return experience; }
    void   setExperience(short v) { if (v >= 0) experience = v; }

    void generateId(const std::vector<Teacher>& records);
    void inputDetails(const std::vector<Teacher>& records);
    void displayData() const;
};

class Staff : public Employee {
private:
    std::string department; short  deptCode;

public:
    Staff() : deptCode(0) {}

    short  getDeptCode() const { return deptCode; }
    void   setDeptCode(short v) { if (v >= 1 && v <= 4) deptCode = v; }
    std::string getDepartment() const { return department; }
    void   setDepartment(const std::string& v) { department = v; }

    void generateId(const std::vector<Staff>& records);
    void inputDetails(const std::vector<Staff>& records);
    void displayData() const;
};
