# 📘 Assignment 02 – Online University Exam Eligibility System

**Course:** CS201P – Introduction to Programming (Practical)
**Semester:** Fall 2026
**Assignment:** 02

## 🎯 Problem Statement

An online university examination system checks whether a student is eligible to take the final-term examination based on attendance percentage, assignment marks, and completed quizzes. The program stores student information and determines eligibility according to the given examination criteria.

## 🧠 Concepts Practiced

- Classes and objects
- Private data members
- Public member functions
- Default constructor
- Parameterized constructor
- Copy constructor
- Function calling
- Boolean return values
- If statements
- Logical AND (`&&`)
- Comparison operators
- Output statements (`cout`)

## 🔢 Student ID Digit Extraction

The program uses the 9-digit numeric part of the VU Student ID and extracts the 5th, 6th, 7th, 8th and 9th digits using only division (`/`) and modulus (`%`) operators.

> Note: In this public version, the real student ID is hidden for privacy and a sample ID is used instead, so the calculated values may differ from the original submission.

## 📊 Default Constructor Calculations

- Attendance = 55 + (5th digit × 4) + 6th digit
- Assignment Marks = (7th digit × 10) + 8th digit
- Quizzes Completed = 9th digit

## ✅ Examination Eligibility Criteria

- Attendance must be at least 70%.
- Assignment marks must be at least 50.
- At least 7 quizzes must be completed.

## ⚙️ Program Features

- Initializes student information using the default constructor.
- Accepts student details through the parameterized constructor.
- Creates a new object by copying an existing object using the copy constructor.
- Checks examination eligibility against all three conditions.
- Displays student ID, name, attendance, assignment marks and completed quizzes.
- Displays all applicable reasons when a student is not eligible.
- Tests the constructors and member functions using the provided `main()` function.
- No user input required.

## ▶️ How to Run

- Open the `.cpp` source file in Dev-C++ or another compatible C++ compiler.
- Compile the program.
- Run the executable to view the student information, eligibility status and applicable reasons.

## 🎓 Learning Objectives

To develop practical understanding of object-oriented programming concepts in C++ — classes, objects, constructors and member functions — through a real-world problem involving eligibility checking and conditional logic.

## 🛠️ Development Information

**Programming Language:** C++
**Development Environment:** Dev-C++
**Status:** Completed

Part of my CS201P academic assignments and ongoing C++ programming learning journey.
