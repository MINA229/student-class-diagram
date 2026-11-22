#include <iostream>

#include "StudentRegistry.h"

int main() {
    StudentRegistry registry;

    try {
        Student student(1001, "Aminath", "Mina", "mina@example.com", "Secure#2026");
        registry.add(student);

        student.enroll(Course("COMP201", "Software Engineering", 6));
        student.enroll(Course("COMP301", "Databases", 5));
        student.display();

        student.drop("COMP301");
        student.display();
    } catch (const std::exception& error) {
        // Give feedback to the user instead of crashing.
        std::cerr << "Error: " << error.what() << "\n";
    }

    // A failure here must not stop the program.
    try {
        Student weak(1002, "Test", "User", "test@example.com", "password");
    } catch (const std::exception& error) {
        std::cout << "\nRegistration refused: " << error.what() << "\n";
    }

    return 0;
}
