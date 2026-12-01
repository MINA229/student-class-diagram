# Test Cases: Student Class

**Author:** Aminath AMARA  **Course:** Software Engineering  **Language:** C++17

> **In one minute:** 37 test cases check that the `Student`, `Course` and `StudentRegistry` classes accept good data and refuse bad data without crashing. 36 are automated in [`tests.cpp`](tests.cpp) and 1 is run by hand. **All 37 pass** (details in section 7). Section 5 adds 4 checks on devices (Linux, Windows, Android, iOS).

---

## 1. How to read this document

Test cases have an ID like `REG-06`. The letters tell you the topic, and the **same ID appears in `tests.cpp`**, so you can go from this document to the code in one search.

| Prefix | Topic | What it protects | Cases |
|---|---|---|---|
| `REG` | Registration | Valid identity data: email, password, ID, names | 16 |
| `SEC` | Security | Password checking | 3 |
| `ENR` | Enrollment | Enrolling in and dropping courses | 7 |
| `CRS` | Course | Valid course data | 6 |
| `RGY` | Registry | Unique student IDs and unique emails | 4 |
| `SYS` | System | The whole program does not crash | 1 |

Each case has one of three **types**:
- **Normal**: the expected, everyday behaviour.
- **Invalid**: wrong input that must be refused.
- **Boundary**: values right at the limit (7 vs 8 characters, 30 vs 31 credits).

---

## 2. Information shared by all test cases

To avoid repeating it in every table:

| Field | Value |
|---|---|
| **Test objects** | `Student`, `Course`, `StudentRegistry` |
| **Environment** | Console program built with g++ and C++17. Tested on Linux. Other devices (Windows, Android, iOS): see section 5 |
| **Online / offline** | Offline: the program uses no network and no database |
| **Stakeholders** | Student (registers, enrolls), registrar / administrator (keeps the register) |
| **Type of execution** | Automated (`./tests`), except `SYS-01` (manual) |
| **Error behaviour** | Bad input throws an exception with a clear message. The program never crashes |

**Default test data** (used unless the table says otherwise): student ID `1`, name `Ada Lovelace`, email `ada@example.com`, password `Secure#2026`, courses `COMP201` (6 credits) and `COMP301` (5 credits).

---

## 3. Test cases

### REG: Registration
**Objective:** only valid identity data can create a student.
**Precondition:** none.  **Postcondition:** a student exists only if all data was valid.

| ID | Type | What we test | Input | Expected result | Status |
|---|---|---|---|---|---|
| REG-01 | Normal | Valid data | default data | Student created | Pass |
| REG-02 | Invalid | Email without `@` | `adaexample.com` | Refused: *Invalid email address.* | Pass |
| REG-03 | Invalid | Nothing before `@` | `@example.com` | Refused: *Invalid email address.* | Pass |
| REG-04 | Invalid | No dot after `@` | `ada@example` | Refused: *Invalid email address.* | Pass |
| REG-05 | Invalid | Space in email | `ada @example.com` | Refused: *Invalid email address.* | Pass |
| REG-06 | Boundary | Password too short (7 chars) | `Ab1#xyz` | Refused: *Password needs 8+ characters...* | Pass |
| REG-07 | Boundary | Shortest valid password (8 chars) | `Ab1#xyzw` | Accepted | Pass |
| REG-08 | Invalid | No uppercase letter | `secure#2026` | Refused (password rule) | Pass |
| REG-09 | Invalid | No lowercase letter | `SECURE#2026` | Refused (password rule) | Pass |
| REG-10 | Invalid | No digit | `Secure#abc` | Refused (password rule) | Pass |
| REG-11 | Invalid | No special character | `Secure2026` | Refused (password rule) | Pass |
| REG-12 | Boundary | ID just below the minimum | ID `0` | Refused: *Student ID must be positive.* | Pass |
| REG-13 | Invalid | Negative ID | ID `-5` | Refused: *Student ID must be positive.* | Pass |
| REG-14 | Boundary | Smallest valid ID | ID `1` | Accepted | Pass |
| REG-15 | Invalid | Empty first name | `""` | Refused: *Names cannot be empty.* | Pass |
| REG-16 | Invalid | Empty last name | `""` | Refused: *Names cannot be empty.* | Pass |

### SEC: Security (password checking)
**Objective:** only the right password gives access.
**Precondition:** a student registered with `Secure#2026`.  **Postcondition:** the student is unchanged.

| ID | Type | What we test | Input | Expected result | Status |
|---|---|---|---|---|---|
| SEC-01 | Normal | Right password | `Secure#2026` | `true` | Pass |
| SEC-02 | Invalid | Wrong password | `Wrong#1234` | `false` | Pass |
| SEC-03 | Invalid | Same letters, wrong case | `secure#2026` | `false` (case-sensitive) | Pass |

### ENR: Enrollment
**Objective:** a student can enroll in and drop courses, without duplicates, and the credits stay correct.
**Precondition:** a registered student with no course.  **Postcondition:** the course list and the credit total always match.
The cases build on each other, in this order.

| ID | Type | What we test | Input | Expected result | Status |
|---|---|---|---|---|---|
| ENR-01 | Normal | Starting state | new student | 0 credits, not enrolled in `COMP201` | Pass |
| ENR-02 | Normal | Enroll in one course | enroll `COMP201` | Enrolled, 6 credits | Pass |
| ENR-03 | Normal | Enroll in a second course | enroll `COMP301` | 11 credits (6 + 5) | Pass |
| ENR-04 | Invalid | Enroll in the same course twice | enroll `COMP201` again | Refused: *Already enrolled in COMP201*. Credits stay 11 | Pass |
| ENR-05 | Normal | Drop an enrolled course | drop `COMP301` | Not enrolled anymore, 6 credits | Pass |
| ENR-06 | Invalid | Drop a course not enrolled in | drop `COMP301` | Refused: *Not enrolled in COMP301* | Pass |
| ENR-07 | Normal | Enroll again after dropping | enroll `COMP301` | Enrolled | Pass |

### CRS: Course data
**Objective:** a course always has a code, a title and a sensible number of credits.
**Precondition:** none.  **Postcondition:** a course exists only if its data was valid.

| ID | Type | What we test | Input | Expected result | Status |
|---|---|---|---|---|---|
| CRS-01 | Boundary | Just below the minimum | credits `0` | Refused: *Credits must be between 1 and 30.* | Pass |
| CRS-02 | Boundary | Minimum | credits `1` | Accepted | Pass |
| CRS-03 | Boundary | Maximum | credits `30` | Accepted | Pass |
| CRS-04 | Boundary | Just above the maximum | credits `31` | Refused: *Credits must be between 1 and 30.* | Pass |
| CRS-05 | Invalid | Empty code | code `""` | Refused: *Course code and title cannot be empty.* | Pass |
| CRS-06 | Invalid | Empty title | title `""` | Refused: *Course code and title cannot be empty.* | Pass |

### RGY: Registry (uniqueness)
**Objective:** two students can never share an ID or an email.
**Precondition:** an empty registry.  **Postcondition:** a refused student is never stored, so the count does not change.

| ID | Type | What we test | Input | Expected result | Status |
|---|---|---|---|---|---|
| RGY-01 | Normal | Add the first student | ID 1, `ada@example.com` | Added, count = 1 | Pass |
| RGY-02 | Invalid | Same ID, different email | ID 1, `other@example.com` | Refused: *This student ID is already registered.* Count stays 1 | Pass |
| RGY-03 | Invalid | Same email, different ID | ID 2, `ada@example.com` | Refused: *This email is already registered.* Count stays 1 | Pass |
| RGY-04 | Normal | Add a different student | ID 2, `grace@example.com` | Added, count = 2 | Pass |

### SYS: Whole program (manual)
**Objective:** a refused registration must not crash the program.

| ID | Type | What we test | Steps | Expected result | Status |
|---|---|---|---|---|---|
| SYS-01 | Unusual | Program keeps running after bad input | Run `./app` (it tries to register a student with password `password`) | Message *Registration refused: Password needs 8+ characters...*, program ends normally (exit code 0) | Pass |

---

## 4. Which requirement does each test protect?

| Requirement | Test cases |
|---|---|
| R1. The email must be valid | REG-02 to REG-05 |
| R2. The password must be strong (8+ characters, upper, lower, digit, special) | REG-06 to REG-11 |
| R3. The ID must be positive and the names not empty | REG-12 to REG-16 |
| R4. Passwords are checked correctly | SEC-01 to SEC-03 |
| R5. Enrolling and dropping works, with no duplicates | ENR-01 to ENR-07 |
| R6. Courses have valid data (1 to 30 credits) | CRS-01 to CRS-06 |
| R7. Student IDs and emails are unique | RGY-01 to RGY-04 |
| R8. Bad input never crashes the program | every "Refused" case, and SYS-01 |

---

## 5. Compatibility with devices

The code uses only the standard C++17 library: no Windows-only, Android-only or iOS-only function. So it should build on any device that has a C++17 compiler. A device counts as compatible only once the tests have really been run on it.

| ID | Device | How to test | Expected result | Status |
|---|---|---|---|---|
| CMP-01 | Linux computer (g++ 13.3.0) | `./tests` and `./app` | 36 passed, 0 failed | Pass |
| CMP-02 | Windows computer | Same commands with g++ (MinGW) or Visual Studio | 36 passed, 0 failed | Not run yet |
| CMP-03 | Android phone | Install Termux, then `pkg install clang`, then build and run | 36 passed, 0 failed | Not run yet |
| CMP-04 | iPhone / iPad (iOS) | iOS cannot run console programs. The classes would need to be placed in an Xcode app | Not applicable to this console project | Not applicable |

## 6. How to run the tests

```
g++ -std=c++17 -Wall -Wextra tests.cpp -o tests && ./tests
g++ -std=c++17 -Wall -Wextra main.cpp -o app && ./app
```

Each line shows `[PASS]` or `[FAIL]` followed by the test ID. The program ends with a summary and returns `0` only if everything passed.

---

## 7. Execution record

| | |
|---|---|
| **Date** | 26/11/2026 |
| **Compiler** | g++ 13.3.0, `-std=c++17 -Wall -Wextra` (no warnings) |
| **Automated tests** | 36 run, **36 passed, 0 failed** |
| **Manual test (SYS-01)** | Passed |
| **Device checks** | CMP-01 (Linux) passed. CMP-02 (Windows) and CMP-03 (Android) not run yet. CMP-04 (iOS) not applicable |
| **Defects found** | None |

---

## 8. Limits of these tests

- Testing shows that the cases above work. It does **not** prove the software is perfect.
- The password is stored with a simple hash (`std::hash`). It is fine for this exercise, but a real system needs a salted hash such as bcrypt or argon2.
- Email validation is simplified: it checks the basic shape, not whether the address really exists.
- Only Linux has been tested so far. Windows and Android are expected to work but are marked "Not run yet" until the tests are run on them.
