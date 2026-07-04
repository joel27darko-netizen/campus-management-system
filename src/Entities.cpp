#include "Entities.h"
#include "InputValidator.h"
#include "Utils.h"
#include <iostream>
#include <algorithm>
#include <cctype>

using namespace std;

// ====================== Student ======================
void Student::generateId(const vector<Student>& records) {
    int maxSeq = 0;
    for (const auto& s : records)
        if (s.cls == cls && s.section == section)
            maxSeq = max(maxSeq, s.getId() % 10000);
    id = (cls * 100000) + ((section - 'a' + 1) * 10000) + (maxSeq + 1);
}

void Student::inputDetails(const vector<Student>& records) {
    name = InputValidator::readNonEmptyLine("Enter student name: ");

    cls = static_cast<short>(InputValidator::readIntInRange("Enter class (1-12): ", 1, 12));

    section = InputValidator::readCharFromSet("Enter section (A-D): ", "abcd");

    fee = InputValidator::readIntMin("Enter annual tuition fee (GHS): ", 0);

    fatherName = InputValidator::readAlphaName("Enter father's name: ");
    motherName = InputValidator::readAlphaName("Enter mother's name: ");

    generateId(records);
    cout << "\nStudent added. Roll Number: " << id << "\n";
}

void Student::displayData() const {
    cout << "Name        : " << toUpperCase(name) << "\nRoll Number : " << id << "\nClass       : " << cls << " '" << static_cast<char>(toupper(section)) << "'\nFather      : " << fatherName << "\nMother      : " << motherName << "\nFee Balance : GHS " << fee << "\n";
}

// ====================== Teacher ======================
void Teacher::generateId(const vector<Teacher>& records) {
    int maxSeq = 0;
    for (const auto& t : records)
        if (t.assignedClass == assignedClass && t.subjectCode == subjectCode)
            maxSeq = max(maxSeq, t.getId() % 10000);
    id = (assignedClass * 100000) + (subjectCode * 10000) + (maxSeq + 1);
}

void Teacher::inputDetails(const vector<Teacher>& records) {
    name = InputValidator::readNonEmptyLine("Enter teacher name: ");

    assignedClass = static_cast<short>(InputValidator::readIntInRange("Enter assigned class (1-12): ", 1, 12));

    subjectCode = static_cast<short>(InputValidator::readIntInRange(
        "\nSubjects:\n  1. Science  2. Maths  3. English  4. Life Studies  5. French\nChoice: ", 1, 5));
    subject = SUBJECTS[subjectCode];

    salary = InputValidator::readIntMin("Enter monthly salary (GHS): ", 0);

    experience = static_cast<short>(InputValidator::readIntMin("Enter years of experience: ", 0));

    qualification = InputValidator::readNonEmptyLine("Enter highest qualification: ");

    generateId(records); cout << "\nTeacher added. ID: " << id << "\n";
}

void Teacher::displayData() const {
    cout << "Name          : " << toUpperCase(name) << "\nTeacher ID    : " << id << "\nQualification : " << qualification << "\nExperience    : " << experience << " years\nClass         : " << assignedClass << "\nSubject       : " << subject << "\nSalary Owed   : GHS " << salary << "\n";
}

// ====================== Staff ======================
void Staff::generateId(const vector<Staff>& records) {
    int maxSeq = 0;
    for (const auto& st : records)
        if (st.deptCode == deptCode) maxSeq = max(maxSeq, st.getId() % 10000);
    id = (deptCode * 10000) + (maxSeq + 1);
}

void Staff::inputDetails(const vector<Staff>& records) {
    name = InputValidator::readNonEmptyLine("Enter staff member name: ");

    deptCode = static_cast<short>(InputValidator::readIntInRange(
        "\nDepartments:\n  1. Cleaning  2. Management  3. Administration  4. Support\nChoice: ", 1, 4));
    department = DEPARTMENTS[deptCode];

    salary = InputValidator::readIntMin("Enter monthly salary (GHS): ", 0);

    generateId(records); cout << "\nStaff member added. ID: " << id << "\n";
}

void Staff::displayData() const {
    cout << "Name        : " << toUpperCase(name) << "\nStaff ID    : " << id << "\nDepartment  : " << department << "\nSalary Owed : GHS " << salary << "\n";
}
