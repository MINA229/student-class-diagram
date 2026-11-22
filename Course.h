#pragma once

#include <stdexcept>
#include <string>

class Course {
private:
    std::string code;
    std::string title;
    int credits;

public:
    Course(const std::string& code, const std::string& title, int credits)
        : code(code), title(title), credits(credits) {
        if (code.empty() || title.empty()) {
            throw std::invalid_argument("Course code and title cannot be empty.");
        }
        if (credits < 1 || credits > 30) {
            throw std::invalid_argument("Credits must be between 1 and 30.");
        }
    }

    std::string getCode() const { return code; }
    std::string getTitle() const { return title; }
    int getCredits() const { return credits; }
};
