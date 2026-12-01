// Automated test cases for the Student class diagram.
// Every check has an ID that matches TEST_CASES.md.
// Run: g++ -std=c++17 -Wall -Wextra tests.cpp -o tests && ./tests
#include <iostream>
#include <string>

#include "StudentRegistry.h"

static int passed = 0;
static int failed = 0;

void check(const std::string& id, const std::string& description, bool condition) {
    std::cout << (condition ? "[PASS] " : "[FAIL] ") << id << "  " << description << "\n";
    condition ? ++passed : ++failed;
}

// True if the action throws: this is how we verify that bad input is refused.
template <typename Action>
bool isRejected(Action action) {
    try {
        action();
    } catch (const std::exception&) {
        return true;
    }
    return false;
}

const std::string validPassword = "Secure#2026";

Student makeStudent(int id = 1, const std::string& email = "ada@example.com") {
    return Student(id, "Ada", "Lovelace", email, validPassword);
}

int main() {
    const Course softwareEngineering("COMP201", "Software Engineering", 6);
    const Course databases("COMP301", "Databases", 5);

    // ---- REG: registration (validation of identity data) ----
    check("REG-01", "Valid data creates a student", !isRejected([] { makeStudent(); }));
    check("REG-02", "Email without @ is refused", isRejected([] { makeStudent(1, "adaexample.com"); }));
    check("REG-03", "Email with nothing before @ is refused", isRejected([] { makeStudent(1, "@example.com"); }));
    check("REG-04", "Email without a dot after @ is refused", isRejected([] { makeStudent(1, "ada@example"); }));
    check("REG-05", "Email containing a space is refused", isRejected([] { makeStudent(1, "ada @example.com"); }));
    check("REG-06", "Password of 7 characters is refused",
          isRejected([] { Student(1, "Ada", "Lovelace", "ada@example.com", "Ab1#xyz"); }));
    check("REG-07", "Password of exactly 8 characters is accepted",
          !isRejected([] { Student(1, "Ada", "Lovelace", "ada@example.com", "Ab1#xyzw"); }));
    check("REG-08", "Password without uppercase is refused",
          isRejected([] { Student(1, "Ada", "Lovelace", "ada@example.com", "secure#2026"); }));
    check("REG-09", "Password without lowercase is refused",
          isRejected([] { Student(1, "Ada", "Lovelace", "ada@example.com", "SECURE#2026"); }));
    check("REG-10", "Password without digit is refused",
          isRejected([] { Student(1, "Ada", "Lovelace", "ada@example.com", "Secure#abc"); }));
    check("REG-11", "Password without special character is refused",
          isRejected([] { Student(1, "Ada", "Lovelace", "ada@example.com", "Secure2026"); }));
    check("REG-12", "Student ID 0 is refused", isRejected([] { makeStudent(0); }));
    check("REG-13", "Negative student ID is refused", isRejected([] { makeStudent(-5); }));
    check("REG-14", "Student ID 1 (minimum) is accepted", !isRejected([] { makeStudent(1); }));
    check("REG-15", "Empty first name is refused",
          isRejected([] { Student(1, "", "Lovelace", "ada@example.com", validPassword); }));
    check("REG-16", "Empty last name is refused",
          isRejected([] { Student(1, "Ada", "", "ada@example.com", validPassword); }));

    // ---- SEC: authentication ----
    Student student = makeStudent();
    check("SEC-01", "Correct password is accepted", student.checkPassword(validPassword));
    check("SEC-02", "Wrong password is refused", !student.checkPassword("Wrong#1234"));
    check("SEC-03", "Password is case-sensitive", !student.checkPassword("secure#2026"));

    // ---- ENR: enrollment ----
    check("ENR-01", "New student has no course and 0 credits",
          student.getTotalCredits() == 0 && !student.isEnrolledIn("COMP201"));

    student.enroll(softwareEngineering);
    check("ENR-02", "Enrolling in one course works",
          student.isEnrolledIn("COMP201") && student.getTotalCredits() == 6);

    student.enroll(databases);
    check("ENR-03", "Credits of two courses are added (6 + 5)", student.getTotalCredits() == 11);

    check("ENR-04", "Duplicate enrollment is refused and credits stay unchanged",
          isRejected([&] { student.enroll(softwareEngineering); }) && student.getTotalCredits() == 11);

    student.drop("COMP301");
    check("ENR-05", "Dropping an enrolled course works",
          !student.isEnrolledIn("COMP301") && student.getTotalCredits() == 6);

    check("ENR-06", "Dropping a course not enrolled in is refused",
          isRejected([&] { student.drop("COMP301"); }));

    student.enroll(databases);
    check("ENR-07", "Re-enrolling after a drop works", student.isEnrolledIn("COMP301"));

    // ---- CRS: course data ----
    check("CRS-01", "0 credits is refused", isRejected([] { Course("X1", "Title", 0); }));
    check("CRS-02", "1 credit (minimum) is accepted", !isRejected([] { Course("X1", "Title", 1); }));
    check("CRS-03", "30 credits (maximum) is accepted", !isRejected([] { Course("X1", "Title", 30); }));
    check("CRS-04", "31 credits is refused", isRejected([] { Course("X1", "Title", 31); }));
    check("CRS-05", "Empty course code is refused", isRejected([] { Course("", "Title", 3); }));
    check("CRS-06", "Empty course title is refused", isRejected([] { Course("X1", "", 3); }));

    // ---- RGY: registry (unique ID and unique email) ----
    StudentRegistry registry;
    registry.add(makeStudent(1, "ada@example.com"));
    check("RGY-01", "First student is added", registry.count() == 1);

    check("RGY-02", "Same ID with a different email is refused",
          isRejected([&] { registry.add(makeStudent(1, "other@example.com")); }) && registry.count() == 1);

    check("RGY-03", "Same email with a different ID is refused",
          isRejected([&] { registry.add(makeStudent(2, "ada@example.com")); }) && registry.count() == 1);

    registry.add(makeStudent(2, "grace@example.com"));
    check("RGY-04", "A second, different student is accepted", registry.count() == 2);

    std::cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
