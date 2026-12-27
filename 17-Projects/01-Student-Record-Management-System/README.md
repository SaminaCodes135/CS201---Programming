# 🎓 Student Record Management System

A console-based Student Academic Management System developed as my first major project for **CS201 – Introduction to Programming**.

The project demonstrates the practical application of fundamental C++ programming concepts by providing a complete menu-driven system for managing student academic records.

## 📌 Project Overview

The system allows users to:

- Add new student records
- View existing records
- Update student information
- Delete records
- Search students by roll number or name
- Sort records using different criteria
- Calculate total and average marks
- Determine grades
- Determine pass/fail status
- Manage subjects according to academic groups

## ✨ Features

### 👨‍🎓 Student Record Management

- Add, view, update, and delete student records
- Maximum capacity of 50 students

### 🔎 Search & Organization

- Search by roll number or student name
- Sort by roll number, student name, or total marks
- Record shifting after deletion

### 📚 Academic Management

- Multiple academic group support with automatic subject setup
- Arts/Humanities subject selection with duplicate subject prevention
- Total marks, average marks, grade, and pass/fail calculation

### 🛡️ Validation & Error Handling

- Marks and roll number validation
- Duplicate roll number and duplicate subject prevention
- Invalid input handling with clear feedback messages

## 🎓 Academic Groups

| Group | Subjects |
| --- | --- |
| Engineering / Pre-Engineering | English, Urdu, Islamiat / Pak Studies, Physics, Chemistry, Mathematics |
| Medical / Pre-Medical | English, Urdu, Islamiat / Pak Studies, Physics, Chemistry, Biology |
| Arts / Humanities | English, Urdu, Islamiat / Pak Studies, plus 3 unique optional subjects |

## 📊 Grading System

| Marks | Grade |
| --- | --- |
| 80–100 | A+ |
| 70–79 | A |
| 60–69 | B |
| 50–59 | C |
| 40–49 | D |
| Below 40 | F |

**Pass Criteria:** A student passes only when all subject marks are at least 40.

## 🧠 C++ Concepts Used

- Variables and constants, input and output
- `if-else` and `switch` statements
- `for`, `while`, and `do-while` loops
- Functions, prototypes, parameters, and return values
- One-dimensional, two-dimensional, and parallel arrays
- Character arrays / C-strings (`cstring`)
- Searching techniques and bubble sorting
- Record shifting and input validation
- Modular program design with `iomanip` and `limits`

## 🛠️ Technologies Used

| Technology | Details |
| --- | --- |
| Programming Language | C++ |
| Development Environment | Dev-C++ & VS Code |
| Course | CS201 – Introduction to Programming |
| Application Type | Console-based |
| Data Storage | In-memory arrays |

## ▶️ How to Run

```bash
g++ -std=c++17 StudentRecordManagementSystem.cpp -o student-record
./student-record
```

> **Note:** Student data is stored in memory while the program is running. Closing the program clears the current records because permanent file storage has not yet been implemented.

## 🗂️ Project Structure

```text
01-Student-Record-Management-System/
├── StudentRecordManagementSystem.cpp
├── README.md
└── screenshots/
    ├── main-menu.png
    ├── add-student.png
    ├── student-records.png
    ├── sorting.png
    ├── update-student.png
    └── student-record-screenshot.png
```

## 🖥️ Screenshots

### Main Menu

![Main Menu](screenshots/main-menu.png)

### Adding a Student

![Add Student](screenshots/add-student.png)

### Student Records

![Student Records](screenshots/student-records.png)

### Sorting Records

![Sorting Records](screenshots/sorting.png)

### Updating a Student

![Update Student](screenshots/update-student.png)

### Student Details

![Student Details](screenshots/student-record-screenshot.png)

## 🎯 Learning Objectives

This project strengthened my practical understanding of fundamental C++ concepts: problem solving, program structure, reusable functions, arrays and parallel arrays, C-style strings, searching, bubble sorting, record management, input validation, conditional logic, loops, academic calculations, data organization, user interaction, debugging, and code organization.

This project represents my transition from basic C++ practice programs to developing a complete, structured, real-world console application.

## 📌 Project Status

**Status: Completed ✅**

The current version contains the complete core functionality planned for the CS201 project scope: student record management, academic group handling, subject management, input validation, searching, sorting, academic calculations, grade calculation, and pass/fail determination.

## 🚀 Future Improvements

- File handling to save and load student records permanently
- Object-oriented programming with classes and objects
- Improved user interface
- Advanced searching and sorting algorithms
- Database integration
- Data export to CSV or other formats

## 👩‍💻 Author

**Samina**

This project is part of my CS201 programming learning journey and my growing C++ programming portfolio.

---

⭐ **First Major CS201 Project** — built to transform fundamental C++ programming concepts into a practical, real-world console application.
