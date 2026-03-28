📚 University Library Management System (C)
📌 Description

This project is a console-based application developed in C language to manage the operations of a university library.

The main objective is to practice:

Structures
Static arrays
Functions

⚠️ Constraints respected:

❌ No dynamic memory allocation
❌ No file handling
✅ Console-based interactive menu
🧱 Data Structures
👨‍🎓 Student
Student ID (unique)
Last Name
First Name
Field of Study
Enrollment Year
📖 Book (Ouvrage)
Book ID (unique)
Title
Author
Publication Year
Specialty
🔄 Loan
Loan ID (unique)
Student ID
Book ID
Start Date (DD/MM/YYYY)
Due Date (DD/MM/YYYY)
⚙️ Features
👨‍🎓 Student Management
➕ Add a student (with uniqueness check)
✏️ Edit student information
❌ Delete a student
📋 Display all students
📚 Book Management
➕ Add a book
✏️ Edit book information
❌ Delete a book
📋 Display all books
🔄 Loan Management
📌 Register a loan:
Checks if student exists
Checks if book is available
🔙 Return a book
🔍 Search
🔎 Search for a student by ID
🔎 Search for a book by title or specialty
📊 Reports
📚 List of borrowed books
⏰ List of overdue loans
🖥️ Main Menu
--- MAIN MENU ---
1. Student Management
2. Book Management
3. Loan Management
4. Search
5. Reports
6. Exit
▶️ Example Execution
➕ Add a Student
Student ID: 12345
Last Name: EL MANSOURI
First Name: Ali
Field: MIP
Enrollment Year: 2022
>> Student added successfully!
📚 Book List
Book ID: 001
Title: Introduction to Physics
Author: Driss EL KADIRI
Year: 2018
Specialty: Physics
🔄 Active Loans
Loan ID: 0001
Student: Ali EL MANSOURI
Book: Introduction to Physics
Start Date: 10/11/2024
Due Date: 24/11/2024
⏰ Overdue Loans
>> OVERDUE!
🛠️ Compilation & Execution
🔧 Compile
gcc bibliotheque.c -o library
▶️ Run
./library
📂 Project Structure
📁 library-project
 ├── bibliotheque.c
 ├── README.md
 └── documentation.pdf

🎯 Learning Objectives
Master C structures
Work with static arrays
Build modular programs using functions
Manage data without dynamic memory
⚠️ Notes
The program runs only in memory (no data persistence)
All data is lost when the program is closed
