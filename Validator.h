#pragma once

#include <cctype>
#include <string>

// Input validation, kept separate so Student does not depend on the rules' details.
namespace Validator {

inline bool isValidEmail(const std::string& email) {
    std::size_t atPosition = email.find('@');
    return atPosition != std::string::npos
        && atPosition > 0
        && email.find('.', atPosition) != std::string::npos
        && email.find(' ') == std::string::npos;
}

// At least 8 characters, with uppercase, lowercase, digit and special character.
inline bool isStrongPassword(const std::string& password) {
    if (password.size() < 8) {
        return false;
    }

    bool hasUpper = false, hasLower = false, hasDigit = false, hasSpecial = false;
    for (unsigned char character : password) {
        if (std::isupper(character))      hasUpper = true;
        else if (std::islower(character)) hasLower = true;
        else if (std::isdigit(character)) hasDigit = true;
        else                              hasSpecial = true;
    }
    return hasUpper && hasLower && hasDigit && hasSpecial;
}

}  // namespace Validator
