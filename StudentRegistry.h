#pragma once

#include <stdexcept>
#include <vector>

#include "Student.h"

// Guarantees that every student has a unique ID and a unique email.
class StudentRegistry {
private:
    std::vector<Student> students;

public:
    void add(const Student& newStudent) {
        for (const Student& existing : students) {
            if (existing.getStudentId() == newStudent.getStudentId()) {
                throw std::runtime_error("This student ID is already registered.");
            }
            if (existing.getEmail() == newStudent.getEmail()) {
                throw std::runtime_error("This email is already registered.");
            }
        }
        students.push_back(newStudent);
    }

    std::size_t count() const { return students.size(); }
};
