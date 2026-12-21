#include <iostream>
#include <string>
using namespace std;

class ExamEligibility {
private:
    string studentID;
    string studentName;
    float attendancePercentage;
    int assignmentMarks;
    int quizzesCompleted;

public:
    // Default constructor
    ExamEligibility() {
        studentID = "BCXXXXXXXXX";
        studentName = "Samina Zahoor";

        // Numeric part of the VU Student ID
        long long numericPart = 123456789;

        // Extract the 5th to 9th digits using division and modulus.
        int fifthDigit = (numericPart / 10000) % 10;
        int sixthDigit = (numericPart / 1000) % 10;
        int seventhDigit = (numericPart / 100) % 10;
        int eighthDigit = (numericPart / 10) % 10;
        int ninthDigit = numericPart % 10;

        attendancePercentage = 55 + (fifthDigit * 4) + sixthDigit;
        assignmentMarks = (seventhDigit * 10) + eighthDigit;
        quizzesCompleted = ninthDigit;
    }

    // Parameterized constructor
    ExamEligibility(string id, string name, float attendance,
                    int marks, int quizzes) {
        studentID = id;
        studentName = name;
        attendancePercentage = attendance;
        assignmentMarks = marks;
        quizzesCompleted = quizzes;
    }

    // Copy constructor
    ExamEligibility(const ExamEligibility& other) {
        studentID = other.studentID;
        studentName = other.studentName;
        attendancePercentage = other.attendancePercentage;
        assignmentMarks = other.assignmentMarks;
        quizzesCompleted = other.quizzesCompleted;
    }

    // Checks whether the student meets all examination requirements.
    bool checkEligibility() {
        if (attendancePercentage >= 70 &&
            assignmentMarks >= 50 &&
            quizzesCompleted >= 7) {
            return true;
        }

        return false;
    }

    // Displays the student's information.
    void displayInformation() {
        cout << "Student ID: " << studentID << endl;
        cout << "Student Name: " << studentName << endl;
        cout << "Attendance Percentage: " << attendancePercentage << "%" << endl;
        cout << "Assignment Marks: " << assignmentMarks << endl;
        cout << "Quizzes Completed: " << quizzesCompleted << endl;
    }

    // Displays all reasons if the student is not eligible.
    void displayReasons() {
        if (attendancePercentage < 70) {
            cout << "Reason: Attendance below 70%." << endl;
        }

        if (assignmentMarks < 50) {
            cout << "Reason: Assignment marks below 50." << endl;
        }

        if (quizzesCompleted < 7) {
            cout << "Reason: Fewer than 7 quizzes completed." << endl;
        }
    }
};

int main() {
    cout << "Default constructor called: " << endl;
    ExamEligibility student1;
    student1.displayInformation();
    cout << endl;

    cout << "Parameterised constructor called for object Ahmad and checking its eligibility: " << endl;
    ExamEligibility student2("BCXXXXXXXXX", "Ahmad", 68.5, 45, 5);
    if (student2.checkEligibility()) {
        cout << "Status: Eligible for Final-Term Examination" << endl;
    }
    else {
        cout << "Status: Not Eligible for Final-Term Examination" << endl;
        student2.displayReasons();
    }
    cout << endl;

    cout << "Parameterised constructor called for object Junaina and checking its eligibility: " << endl;
    ExamEligibility student3("MC123789000", "Junaina", 85.5, 60, 8);
    if (student3.checkEligibility()) {
        cout << "Status: Eligible for Final-Term Examination" << endl;
    }
    else {
        cout << "Status: Not Eligible for Final-Term Examination" << endl;
        student3.displayReasons();
    }
    cout << endl;

    // Testing the copy constructor
    cout << "Copy constructor called: " << endl;
    ExamEligibility student4 = student2;
    student4.displayInformation();

    return 0;
}
