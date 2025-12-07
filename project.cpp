#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <iomanip>

using namespace std;

const int MAX_SEMS = 8;              // Maximum semesters
const int SUBJECTS_PER_SEM = 2;      // Fixed number of subjects per semester

struct Subject {
    string name;
    int internalMarks{};   // e.g., out of 40 or 50
    int externalMarks{};   // e.g., out of 60 or 50
    int totalMarks{};      // internal + external
    int gradePoint{};      // 0-10
};

struct Semester {
    bool hasData{false};
    Subject subjects[SUBJECTS_PER_SEM];
    double sgpa{0.0};
};

class Student {
public:
    string rollNo;
    string name;
    string email;
    string phone;
    string address;
    string course;
    int admissionYear{};
    int currentSemester{}; // optional info

    Semester sems[MAX_SEMS];

    void registerStudent();
    void updateBasicDetails();
    void enterMarksForSemester();
    void displayBasicInfo() const;
    void displayFullReport();

private:
    int getGradePointFromTotal(int total) const;
    void calculateSGPA(int semIndex);
    double calculateCGPA();
};

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void Student::registerStudent() {
    cout << "\n===== NEW STUDENT REGISTRATION =====\n";

    cout << "Enter Roll Number: ";
    clearInputBuffer();
    getline(cin, rollNo);

    cout << "Enter Name           : ";
    getline(cin, name);

    cout << "Enter College Email  : ";
    getline(cin, email);

    cout << "Enter Contact Number : ";
    getline(cin, phone);

    cout << "Enter Home Address   : ";
    getline(cin, address);

    cout << "Enter Course (e.g., B.Tech CSE): ";
    getline(cin, course);

    cout << "Enter Admission Year : ";
    cin >> admissionYear;

    cout << "Enter Current Semester (1-" << MAX_SEMS << "): ";
    cin >> currentSemester;

    cout << "\nStudent registered successfully!\n";
}

void Student::updateBasicDetails() {
    int choice;
    do {
        cout << "\n--- Update Basic Details for Roll No: " << rollNo << " ---\n";
        cout << "1. Name\n";
        cout << "2. Email\n";
        cout << "3. Contact Number\n";
        cout << "4. Address\n";
        cout << "5. Course\n";
        cout << "6. Admission Year\n";
        cout << "7. Current Semester\n";
        cout << "0. Back\n";
        cout << "Enter your choice: ";
        cin >> choice;

        clearInputBuffer();

        switch (choice) {
            case 1:
                cout << "Enter new name: ";
                getline(cin, name);
                break;
            case 2:
                cout << "Enter new email: ";
                getline(cin, email);
                break;
            case 3:
                cout << "Enter new contact number: ";
                getline(cin, phone);
                break;
            case 4:
                cout << "Enter new address: ";
                getline(cin, address);
                break;
            case 5:
                cout << "Enter new course: ";
                getline(cin, course);
                break;
            case 6:
                cout << "Enter new admission year: ";
                cin >> admissionYear;
                break;
            case 7:
                cout << "Enter new current semester: ";
                cin >> currentSemester;
                break;
            case 0:
                cout << "Returning to previous menu...\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);
}

int Student::getGradePointFromTotal(int total) const {
    if (total >= 90) return 10;      // O
    else if (total >= 80) return 9;  // A+
    else if (total >= 70) return 8;  // A
    else if (total >= 60) return 7;  // B+
    else if (total >= 50) return 6;  // B
    else return 0;                   // F
}

void Student::calculateSGPA(int semIndex) {
    Semester &s = sems[semIndex];
    int totalCredits = 0;
    int sum = 0;
    const int creditsPerSubject = 3; // assume 3 credits each

    for (int i = 0; i < SUBJECTS_PER_SEM; ++i) {
        totalCredits += creditsPerSubject;
        sum += s.subjects[i].gradePoint * creditsPerSubject;
    }

    if (totalCredits > 0)
        s.sgpa = static_cast<double>(sum) / totalCredits;
    else
        s.sgpa = 0.0;
}

double Student::calculateCGPA() {
    double sum = 0.0;
    int count = 0;

    for (int i = 0; i < MAX_SEMS; ++i) {
        if (sems[i].hasData) {
            sum += sems[i].sgpa;
            ++count;
        }
    }

    if (count == 0) return 0.0;
    return sum / count;
}

void Student::enterMarksForSemester() {
    int semNumber;
    cout << "\nEnter semester number to enter/update marks (1-" << MAX_SEMS << "): ";
    cin >> semNumber;

    if (semNumber < 1 || semNumber > MAX_SEMS) {
        cout << "Invalid semester number.\n";
        return;
    }

    int semIndex = semNumber - 1;
    clearInputBuffer();

    Semester &s = sems[semIndex];

    cout << "\n--- Entering marks for Semester " << semNumber << " ---\n";
    for (int i = 0; i < SUBJECTS_PER_SEM; ++i) {
        cout << "\nSubject " << (i + 1) << "\n";

        cout << "Enter subject name: ";
        getline(cin, s.subjects[i].name);

        cout << "Enter internal marks   : ";
        cin >> s.subjects[i].internalMarks;
        cout << "Enter external marks   : ";
        cin >> s.subjects[i].externalMarks;
        clearInputBuffer();

        s.subjects[i].totalMarks = s.subjects[i].internalMarks + s.subjects[i].externalMarks;
        s.subjects[i].gradePoint = getGradePointFromTotal(s.subjects[i].totalMarks);
    }

    s.hasData = true;
    calculateSGPA(semIndex);

    double cgpa = calculateCGPA();

    cout << fixed << setprecision(2);
    cout << "\nSGPA for Semester " << semNumber << " = " << s.sgpa << '\n';
    cout << "Updated CGPA                    = " << cgpa << '\n';
}

void Student::displayBasicInfo() const {
    cout << "Roll No        : " << rollNo << '\n';
    cout << "Name           : " << name << '\n';
    cout << "Email          : " << email << '\n';
    cout << "Contact        : " << phone << '\n';
    cout << "Address        : " << address << '\n';
    cout << "Course         : " << course << '\n';
    cout << "Admission Year : " << admissionYear << '\n';
    cout << "Current Sem    : " << currentSemester << '\n';
}

void Student::displayFullReport() {
    cout << "\n=========== STUDENT FULL REPORT ===========\n";
    displayBasicInfo();
    cout << "-------------------------------------------\n";

    cout << fixed << setprecision(2);

    for (int i = 0; i < MAX_SEMS; ++i) {
        if (sems[i].hasData) {
            cout << "\nSemester " << (i + 1) << ":\n";
            cout << "-----------------------------------\n";
            for (int j = 0; j < SUBJECTS_PER_SEM; ++j) {
                Subject &sub = sems[i].subjects[j];
                cout << "Subject " << (j + 1) << ": " << sub.name << '\n';
                cout << "  Internal Marks : " << sub.internalMarks << '\n';
                cout << "  External Marks : " << sub.externalMarks << '\n';
                cout << "  Total Marks    : " << sub.totalMarks << '\n';
                cout << "  Grade Point    : " << sub.gradePoint << "\n";
            }
            cout << "SGPA (Sem " << (i + 1) << ") : " << sems[i].sgpa << "\n";
        }
    }

    double cgpa = calculateCGPA();
    cout << "\nOverall CGPA: " << cgpa << "\n";
    cout << "===========================================\n";
}

int findStudentIndexByRoll(const vector<Student> &students, const string &roll) {
    for (size_t i = 0; i < students.size(); ++i) {
        if (students[i].rollNo == roll)
            return static_cast<int>(i);
    }
    return -1;
}

void printMainMenu() {
    cout << "\n========== STUDENT REGISTRATION & MANAGEMENT PORTAL ==========\n";
    cout << "1. Register New Student\n";
    cout << "2. Update Student Basic Details\n";
    cout << "3. Enter/Update Marks for a Student (Semester-wise)\n";
    cout << "4. View Full Report of a Student\n";
    cout << "5. List All Registered Students (Basic Info)\n";
    cout << "6. Delete a Student\n";
    cout << "0. Exit\n";
    cout << "Enter your choice: ";
}

int main() {
    vector<Student> students;
    int choice;

    while (true) {
        printMainMenu();
        cin >> choice;

        if (!cin) {
            clearInputBuffer();
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (choice == 0) {
            cout << "Exiting portal...\n";
            break;
        }

        switch (choice) {
            case 1: {
                Student s;
                s.registerStudent();
                students.push_back(s);
                break;
            }
            case 2: {
                if (students.empty()) {
                    cout << "No students registered yet.\n";
                    break;
                }
                clearInputBuffer();
                string roll;
                cout << "Enter roll number to update: ";
                getline(cin, roll);
                int idx = findStudentIndexByRoll(students, roll);
                if (idx == -1) {
                    cout << "Student not found.\n";
                } else {
                    students[idx].updateBasicDetails();
                }
                break;
            }
            case 3: {
                if (students.empty()) {
                    cout << "No students registered yet.\n";
                    break;
                }
                clearInputBuffer();
                string roll;
                cout << "Enter roll number to enter marks: ";
                getline(cin, roll);
                int idx = findStudentIndexByRoll(students, roll);
                if (idx == -1) {
                    cout << "Student not found.\n";
                } else {
                    students[idx].enterMarksForSemester();
                }
                break;
            }
            case 4: {
                if (students.empty()) {
                    cout << "No students registered yet.\n";
                    break;
                }
                clearInputBuffer();
                string roll;
                cout << "Enter roll number to view report: ";
                getline(cin, roll);
                int idx = findStudentIndexByRoll(students, roll);
                if (idx == -1) {
                    cout << "Student not found.\n";
                } else {
                    students[idx].displayFullReport();
                }
                break;
            }
            case 5: {
                if (students.empty()) {
                    cout << "No students registered yet.\n";
                    break;
                }
                cout << "\n----- List of Registered Students -----\n";
                for (size_t i = 0; i < students.size(); ++i) {
                    cout << "\nStudent " << (i + 1) << ":\n";
                    students[i].displayBasicInfo();
                }
                break;
            }
            case 6: {
                if (students.empty()) {
                    cout << "No students registered yet.\n";
                    break;
                }
                clearInputBuffer();
                string roll;
                cout << "Enter roll number to delete: ";
                getline(cin, roll);
                int idx = findStudentIndexByRoll(students, roll);
                if (idx == -1) {
                    cout << "Student not found.\n";
                } else {
                    students.erase(students.begin() + idx);
                    cout << "Student deleted successfully.\n";
                }
                break;
            }
            default:
                cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}