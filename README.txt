

DESCRIPTION
-----------
A console-based C++ application to manage academic
grades for up to 30 students. Stores name, ID,
quiz (20), mid-semester (30), and exam (50) scores,
then computes totals, assigns letter grades, and
generates reports.


FILES
-----
  main.cpp       — Full source code (single file)
  README.txt     — This file

COMPILATION
-----------
Using g++ :

  g++ -o grades main.cpp -lm

Or with a C++11 flag for safety:

  g++ -std=c++11 -o grades main.cpp -lm

Then run:

  ./grades        
  grades.exe       


MENU OPTIONS
------------
  1. Input Students      — Enter student records
  2. Compute Grades      — Calculate totals & grades
  3. Display Report      — Formatted class roster
  4. Display Statistics  — Average, high/low, distribution
  5. Search by ID        — Find a student by their ID
  6. Sort by Total       — Rank students (descending)
  0. Exit


GRADING SCALE
-------------
  A : 80 – 100
  B : 70 –  79
  C : 60 –  69
  D : 50 –  59
  F :  0 –  49


POINTER USAGE (4 ways)
-----------------------
  1. Pointer arithmetic on grade boundary table (assignGrade)
  2. Pointer arithmetic to iterate score arrays (computeGrades)
  3. Pass-by-pointer to return search result (searchMenu)
  4. Pointer swap function for all fields (swapStudents)




