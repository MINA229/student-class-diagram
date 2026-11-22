// Test cases for the Student class diagram. Run: ./tests
#include <iostream>
#include <string>

#include "StudentRegistry.h"

static int passed = 0;
static int failed = 0;

void check(bool condition, const std::string& testName) {
    std::cout << (condition ? "[PASS] " : "[FAIL] ") << testName << "\n";
    condition ? ++passed : ++failed;
}

template <typename Action>
bool throwsException(Action action) {
    try {
        action();
    } catch (const std::exception&) {
        return true;
    }
    return false;
}

int main() {
    Student student(1, "Ada", "Lovelace", "ada@example.com", "Strong#123");
    Course course("COMP201", "Software Engineering", 6);

    check(student.getFullName() == "Ada Lovelace", "Full name is built correctly");
    check(student.checkPassword("Strong#123"), "Correct password accepted");
    check(!student.checkPassword("wrong"), "Wrong password rejected");

    check(throwsException([] { Student(1, "A", "B", "no-at-sign", "Strong#123"); }),
          "Invalid email is rejected");
    check(throwsException([] { Student(1, "A", "B", "a@b.com", "weakpass"); }),
          "Password without uppercase/digit/special is rejected");
    check(throwsException([] { Student(0, "A", "B", "a@b.com", "Strong#123"); }),
          "Non-positive ID is rejected");
    check(throwsException([] { Course("X1", "Title", 0); }),
          "Course with 0 credits is rejected");

    student.enroll(course);
    check(student.isEnrolledIn("COMP201"), "Enrollment works");
    check(student.getTotalCredits() == 6, "Total credits is correct");
    check(throwsException([&] { student.enroll(course); }), "Duplicate enrollment is rejected");

    student.drop("COMP201");
    check(!student.isEnrolledIn("COMP201"), "Drop works");
    check(throwsException([&] { student.drop("COMP201"); }), "Dropping a missing course is rejected");

    StudentRegistry registry;
    registry.add(student);
    check(throwsException([&] { registry.add(student); }), "Duplicate ID/email is rejected");
    check(registry.count() == 1, "Registry keeps only one copy");

    std::cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
