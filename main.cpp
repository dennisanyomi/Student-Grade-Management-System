#include <iostream>
#include <iomanip>
#include <cstring>
#include <cmath>
#include <limits>
using namespace std;


const int MAX_STUDENTS = 30;

char         names[MAX_STUDENTS][50];
unsigned int ids[MAX_STUDENTS];
float        quiz[MAX_STUDENTS], midSem[MAX_STUDENTS];
float        exam[MAX_STUDENTS], total[MAX_STUDENTS];
char         grade[MAX_STUDENTS];
int          studentCount = 0;


void inputStudents();
void computeGrades();
void displayReport();
void displayStatistics();
int  searchByID(unsigned int targetID);
char assignGrade(float totalScore);
void searchMenu(int *foundIndex);
void swapStudents(int i, int j);
void sortByTotal();
void displayMenu();


void flushCin() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}


float readFloat(const char *prompt, float minVal, float maxVal) {
    float val;
    do {
        cout << prompt;
        while (!(cin >> val)) { flushCin(); cout << "  Enter a number: "; }
        flushCin();
        if (val < minVal || val > maxVal)
            cout << "  Must be " << minVal << "-" << maxVal << ". Try again.\n";
    } while (val < minVal || val > maxVal);
    return val;
}


// inputStudents

void inputStudents() {
    if (studentCount >= MAX_STUDENTS) {
        cout << "\n  Maximum limit of " << MAX_STUDENTS << " reached.\n";
        return;
    }
    int n;
    cout << "\n  How many students to add? (max " << MAX_STUDENTS - studentCount << "): ";
    cin >> n; flushCin();
    if (n <= 0 || n > MAX_STUDENTS - studentCount) { cout << "  Invalid count.\n"; return; }

    for (int i = studentCount; i < studentCount + n; i++) {
        cout << "\n  --- Student " << (i + 1) << " ---\n";

        cout << "  Name : "; cin.getline(names[i], 50);
        if (names[i][0] == '\0') cin.getline(names[i], 50);

        cout << "  ID   : ";
        while (!(cin >> ids[i])) { flushCin(); cout << "  Enter a valid ID: "; }
        flushCin();

        quiz[i]   = readFloat("  Quiz   (0-20): ",  0, 20);
        midSem[i] = readFloat("  MidSem (0-30): ",  0, 30);
        exam[i]   = readFloat("  Exam   (0-50): ",  0, 50);
    }
    studentCount += n;
    cout << "\n  " << n << " student(s) added. Total: " << studentCount << "\n";
}


// assignGrade  

char assignGrade(float totalScore) {
    static const float thresholds[] = {80.0f, 70.0f, 60.0f, 50.0f, 0.0f};
    static const char  letters[]    = {'A',   'B',   'C',   'D',   'F'};
    const float *ptr = thresholds;
    int idx = 0;
    while (totalScore < *ptr) { ++ptr; ++idx; }
    return letters[idx];
}


//  computeGrades  

void computeGrades() {
    if (studentCount == 0) { cout << "\n  No students entered yet.\n"; return; }
    float *pQ = quiz, *pM = midSem, *pE = exam, *pT = total;
    char  *pG = grade;
    for (int i = 0; i < studentCount; i++, pQ++, pM++, pE++, pT++, pG++) {
        *pT = *pQ + *pM + *pE;
        *pG = assignGrade(*pT);
    }
    cout << "\n  Grades computed for " << studentCount << " student(s).\n";
}


// displayReport

void displayReport() {
    if (studentCount == 0) { cout << "\n  No student data available.\n"; return; }
    cout << "\n  " << string(66,'=') << "\n"
         << "                    CLASS GRADE REPORT\n"
         << "  " << string(66,'=') << "\n";
    cout << "  " << left << setw(4) << "#" << setw(20) << "Name" << setw(10) << "ID"
         << setw(8) << "Quiz" << setw(9) << "MidSem" << setw(8) << "Exam"
         << setw(9) << "Total" << "Grade\n";
    cout << "  " << string(66,'-') << "\n";
    for (int i = 0; i < studentCount; i++) {
        cout << "  " << left << setw(4) << (i+1) << setw(20) << names[i]
             << setw(10) << ids[i]
             << right << fixed << setprecision(1)
             << setw(5) << quiz[i]   << "   "
             << setw(5) << midSem[i] << "   "
             << setw(5) << exam[i]   << "  "
             << setw(6) << total[i]  << "    " << grade[i] << "\n";
    }
    cout << "  " << string(66,'-') << "\n";
}


// displayStatistics

void displayStatistics() {
    if (studentCount == 0) { cout << "\n  No student data available.\n"; return; }
    float sum = 0, high = total[0], low = total[0];
    int   gc[5] = {0}, hiIdx = 0, loIdx = 0;
    for (int i = 0; i < studentCount; i++) {
        sum += total[i];
        if (total[i] > high) { high = total[i]; hiIdx = i; }
        if (total[i] < low)  { low  = total[i]; loIdx = i; }
        switch (grade[i]) {
            case 'A': gc[0]++; break; case 'B': gc[1]++; break;
            case 'C': gc[2]++; break; case 'D': gc[3]++; break;
            default:  gc[4]++;
        }
    }
    float avg    = sum / studentCount;
    float varSum = 0;
    for (int i = 0; i < studentCount; i++) varSum += (total[i]-avg)*(total[i]-avg);

    cout << "\n  " << string(66,'=') << "\n"
         << "                    CLASS STATISTICS\n"
         << "  " << string(66,'=') << "\n" << fixed << setprecision(2);
    cout << "  Total Students : " << studentCount << "\n"
         << "  Class Average  : " << avg               << " / 100\n"
         << "  Std Deviation  : " << sqrt(varSum/studentCount) << "\n"
         << "  Highest Score  : " << high << "  (" << names[hiIdx] << ")\n"
         << "  Lowest Score   : " << low  << "  (" << names[loIdx] << ")\n\n"
         << "  Grade Distribution:\n";
    const char *labels[] = {"A (>=80)","B (>=70)","C (>=60)","D (>=50)","F (<50)"};
    for (int i = 0; i < 5; i++)
        cout << "    " << left << setw(12) << labels[i] << ": " << gc[i]
             << " student(s)  (" << setprecision(1) << gc[i]*100.0f/studentCount << "%)\n";
    cout << "\n";
}


//  searchByID

int searchByID(unsigned int targetID) {
    for (int i = 0; i < studentCount; i++)
        if (ids[i] == targetID) return i;
    return -1;
}

// searchMenu — uses pass-by-pointer (pointer requirement #3)
void searchMenu(int *foundIndex) {
    unsigned int target;
    cout << "\n  Enter Student ID to search: ";
    while (!(cin >> target)) { flushCin(); cout << "  Enter a valid ID: "; }
    flushCin();
    *foundIndex = searchByID(target);
    if (*foundIndex == -1) {
        cout << "  Student ID " << target << " not found.\n";
    } else {
        int i = *foundIndex;
        cout << "\n  [FOUND] Record #" << (i+1) << "\n"
             << "  Name  : " << names[i]  << "\n"
             << "  ID    : " << ids[i]    << "\n"
             << "  Quiz  : " << quiz[i]   << " / 20\n"
             << "  MidSem: " << midSem[i] << " / 30\n"
             << "  Exam  : " << exam[i]   << " / 50\n"
             << "  Total : " << total[i]  << " / 100\n"
             << "  Grade : " << grade[i]  << "\n";
    }
}


void swapStudents(int i, int j) {
    unsigned int tmpId  = ids[i];    ids[i]    = ids[j];    ids[j]    = tmpId;
    float        tmpF;
    tmpF = quiz[i];   quiz[i]   = quiz[j];   quiz[j]   = tmpF;
    tmpF = midSem[i]; midSem[i] = midSem[j]; midSem[j] = tmpF;
    tmpF = exam[i];   exam[i]   = exam[j];   exam[j]   = tmpF;
    tmpF = total[i];  total[i]  = total[j];  total[j]  = tmpF;
    char tmpG    = grade[i];  grade[i]  = grade[j];  grade[j]  = tmpG;
    char tmpN[50];
    strncpy(tmpN,     names[i], 50);
    strncpy(names[i], names[j], 50);
    strncpy(names[j], tmpN,     50);
}


void sortByTotal() {
    for (int i = 0; i < studentCount - 1; i++)
        for (int j = 0; j < studentCount - 1 - i; j++)
            if (total[j] < total[j+1]) swapStudents(j, j+1);
    cout << "\n  Students sorted by total score (descending).\n";
}


void displayMenu() {
    cout << "\n  " << string(50,'=') << "\n"
         << "          GRADE MANAGEMENT SYSTEM\n"
         << "  " << string(50,'=') << "\n"
         << "    1. Input Students       4. Statistics\n"
         << "    2. Compute Grades       5. Search by ID\n"
         << "    3. Class Report         6. Sort by Total\n"
         << "    0. Exit\n"
         << "  " << string(50,'=') << "\n"
         << "  Choice: ";
}


int main() {
    int choice, foundIdx = -1;
    cout << "\n  Welcome to the Grade Management System\n";
    do {
        displayMenu();
        while (!(cin >> choice)) { flushCin(); cout << "  Enter a number: "; displayMenu(); }
        flushCin();
        switch (choice) {
            case 1: inputStudents();       break;
            case 2: computeGrades();       break;
            case 3: displayReport();       break;
            case 4: displayStatistics();   break;
            case 5: searchMenu(&foundIdx); break;
            case 6: sortByTotal();         break;
            case 0: cout << "\n  Goodbye!\n\n"; break;
            default: cout << "\n  Invalid option.\n";
        }
    } while (choice != 0);
    return 0;
}
