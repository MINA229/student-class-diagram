# Student class diagram in C++

Implementation of a Student class diagram (Student, Course, StudentRegistry) for the Software Engineering course.

```mermaid
classDiagram
    class Student {
        -int studentId
        -string firstName
        -string lastName
        -string email
        +enroll(Course)
        +drop(string)
        +getTotalCredits() int
        +checkPassword(string) bool
    }
    class Course {
        -string code
        -string title
        -int credits
    }
    class StudentRegistry {
        +add(Student)
        +count() size_t
    }
    Student "1" o-- "0..*" Course : enrolled in
    StudentRegistry "1" o-- "0..*" Student
```

## Build and run

```
g++ -std=c++17 -Wall -Wextra main.cpp -o app && ./app
g++ -std=c++17 -Wall -Wextra tests.cpp -o tests && ./tests
```

## Tests

The test cases are documented in [TEST_CASES.md](TEST_CASES.md) and automated in `tests.cpp`.
