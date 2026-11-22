#pragma once

#include <algorithm>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Course.h"
#include "Validator.h"

class Student {
private:
    int studentId;
    std::string firstName;
    std::string lastName;
    std::string email;
    std::size_t passwordHash;
    std::vector<Course> enrolledCourses;

    // Demo only: a real system must use a salted hash (bcrypt / argon2).
    static std::size_t hashPassword(const std::string& password) {
        return std::hash<std::string>{}(password);
    }

    std::vector<Course>::const_iterator findCourse(const std::string& courseCode) const {
        return std::find_if(enrolledCourses.begin(), enrolledCourses.end(),
                            [&](const Course& course) { return course.getCode() == courseCode; });
    }

public:
    Student(int studentId, const std::string& firstName, const std::string& lastName,
            const std::string& email, const std::string& password)
        : studentId(studentId), firstName(firstName), lastName(lastName) {
        if (studentId <= 0) {
            throw std::invalid_argument("Student ID must be positive.");
        }
        if (firstName.empty() || lastName.empty()) {
            throw std::invalid_argument("Names cannot be empty.");
        }
        setEmail(email);

        if (!Validator::isStrongPassword(password)) {
            throw std::invalid_argument(
                "Password needs 8+ characters with uppercase, lowercase, digit and special character.");
        }
        passwordHash = hashPassword(password);
    }

    int getStudentId() const { return studentId; }
    std::string getFirstName() const { return firstName; }
    std::string getLastName() const { return lastName; }
    std::string getEmail() const { return email; }
    std::string getFullName() const { return firstName + " " + lastName; }

    void setEmail(const std::string& newEmail) {
        if (!Validator::isValidEmail(newEmail)) {
            throw std::invalid_argument("Invalid email address.");
        }
        email = newEmail;
    }

    bool checkPassword(const std::string& password) const {
        return hashPassword(password) == passwordHash;
    }

    void enroll(const Course& course) {
        if (isEnrolledIn(course.getCode())) {
            throw std::runtime_error("Already enrolled in " + course.getCode());
        }
        enrolledCourses.push_back(course);
    }

    void drop(const std::string& courseCode) {
        auto courseIterator = findCourse(courseCode);
        if (courseIterator == enrolledCourses.end()) {
            throw std::runtime_error("Not enrolled in " + courseCode);
        }
        enrolledCourses.erase(courseIterator);
    }

    bool isEnrolledIn(const std::string& courseCode) const {
        return findCourse(courseCode) != enrolledCourses.end();
    }

    int getTotalCredits() const {
        int total = 0;
        for (const Course& course : enrolledCourses) {
            total += course.getCredits();
        }
        return total;
    }

    void display() const {
        std::cout << "Student #" << studentId << ": " << getFullName() << " <" << email << ">\n";
        if (enrolledCourses.empty()) {
            std::cout << "  (no courses)\n";
        }
        for (const Course& course : enrolledCourses) {
            std::cout << "  - " << course.getCode() << " " << course.getTitle()
                      << " (" << course.getCredits() << " credits)\n";
        }
        std::cout << "  Total credits: " << getTotalCredits() << "\n";
    }
};
