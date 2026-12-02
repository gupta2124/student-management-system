/*
 * Student Management System  (v2)
 * Pure C: structs, arrays, functions, file handling, input validation.
 * Features: login, CRUD, search by roll/name, grades, attendance,
 *           sorting, topper, class statistics, colored output.
 * Data is saved permanently in "students.dat".
 * Login -> username: admin   password: 1234
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_STUDENTS 100
#define NAME_LEN 50
#define FILE_NAME "students.dat"
#define PASS_MARKS 40.0f
#define USE_COLOR 1   /* set to 0 if your terminal shows strange symbols */

#if USE_COLOR
  #define RED   "\033[1;31m"
  #define GREEN "\033[1;32m"
  #define YEL   "\033[1;33m"
  #define CYAN  "\033[1;36m"
  #define RESET "\033[0m"
#else
  #define RED ""
  #define GREEN ""
  #define YEL ""
  #define CYAN ""
  #define RESET ""
#endif

typedef struct {
    int roll;
    char name[NAME_LEN];
    char course[NAME_LEN];
    float marks;       /* 0 - 100 */
    float attendance;  /* 0 - 100 (%) */
} Student;

Student students[MAX_STUDENTS];
int count = 0;

/* ---------- File handling ---------- */

void loadFromFile(void) {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) return; /* first run: no file yet */
    count = (int)fread(students, sizeof(Student), MAX_STUDENTS, fp);
    fclose(fp);
}

void saveToFile(void) {
    FILE *fp = fopen(FILE_NAME, "wb");
    if (fp == NULL) {
        printf(RED "Error: could not save data!\n" RESET);
        return;
    }
    fwrite(students, sizeof(Student), count, fp);
    fclose(fp);
}

/* ---------- Input helpers (validation) ---------- */

void readLine(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL) buf[0] = '\0';
    buf[strcspn(buf, "\n")] = '\0';
}

int readInt(const char *prompt, int min, int max) {
    char line[64];
    int value;
    while (1) {
        printf("%s", prompt);
        readLine(line, sizeof(line));
        if (sscanf(line, "%d", &value) == 1 && value >= min && value <= max)
            return value;
        printf(RED "Invalid input. Enter a number from %d to %d.\n" RESET, min, max);
    }
}

float readFloat(const char *prompt, float min, float max) {
    char line[64];
    float value;
    while (1) {
        printf("%s", prompt);
        readLine(line, sizeof(line));
        if (sscanf(line, "%f", &value) == 1 && value >= min && value <= max)
            return value;
        printf(RED "Invalid input. Enter a value from %.0f to %.0f.\n" RESET, min, max);
    }
}

void readText(const char *prompt, char *dest) {
    while (1) {
        printf("%s", prompt);
        readLine(dest, NAME_LEN);
        if (dest[0] != '\0') return;
        printf(RED "This field cannot be empty.\n" RESET);
    }
}

/* ---------- Logic helpers ---------- */

int findByRoll(int roll) {
    for (int i = 0; i < count; i++)
        if (students[i].roll == roll) return i;
    return -1;
}

const char *getGrade(float m) {
    if (m >= 90) return "A+";
    if (m >= 80) return "A";
    if (m >= 70) return "B";
    if (m >= 60) return "C";
    if (m >= PASS_MARKS) return "D";
    return "F";
}

void toLowerStr(const char *src, char *dst) {
    int i = 0;
    for (; src[i]; i++) dst[i] = (char)tolower((unsigned char)src[i]);
    dst[i] = '\0';
}

void printHeader(void) {
    printf(CYAN "\n%-6s %-18s %-14s %-7s %-6s %-11s %-6s\n" RESET,
           "Roll", "Name", "Course", "Marks", "Grade", "Attendance", "Result");
    printf("------------------------------------------------------------------------\n");
}

void printStudent(const Student *s) {
    int pass = s->marks >= PASS_MARKS;
    printf("%-6d %-18s %-14s %-7.1f %-6s %-10.1f%% %s%-6s" RESET "\n",
           s->roll, s->name, s->course, s->marks, getGrade(s->marks),
           s->attendance, pass ? GREEN : RED, pass ? "PASS" : "FAIL");
}

/* ---------- Features ---------- */

void addStudent(void) {
    if (count >= MAX_STUDENTS) {
        printf(RED "Database is full!\n" RESET);
        return;
    }
    Student s;
    s.roll = readInt("Enter roll number (1-9999): ", 1, 9999);
    if (findByRoll(s.roll) != -1) {
        printf(RED "A student with this roll number already exists!\n" RESET);
        return;
    }
    readText("Enter name: ", s.name);
    readText("Enter course: ", s.course);
    s.marks = readFloat("Enter marks (0-100): ", 0, 100);
    s.attendance = readFloat("Enter attendance % (0-100): ", 0, 100);

    students[count++] = s;
    saveToFile();
    printf(GREEN "Student added successfully!\n" RESET);
}

void displayAll(void) {
    if (count == 0) {
        printf(YEL "No records found.\n" RESET);
        return;
    }
    printHeader();
    for (int i = 0; i < count; i++) printStudent(&students[i]);
}

void searchByRoll(void) {
    int roll = readInt("Enter roll number to search: ", 1, 9999);
    int idx = findByRoll(roll);
    if (idx == -1) {
        printf(YEL "Student not found.\n" RESET);
        return;
    }
    printHeader();
    printStudent(&students[idx]);
}

void searchByName(void) {
    char key[NAME_LEN], lowKey[NAME_LEN], lowName[NAME_LEN];
    int found = 0;
    readText("Enter name (or part of it): ", key);
    toLowerStr(key, lowKey);

    for (int i = 0; i < count; i++) {
        toLowerStr(students[i].name, lowName);
        if (strstr(lowName, lowKey) != NULL) {
            if (!found) printHeader();
            printStudent(&students[i]);
            found = 1;
        }
    }
    if (!found) printf(YEL "No student matches that name.\n" RESET);
}

void updateStudent(void) {
    int roll = readInt("Enter roll number to update: ", 1, 9999);
    int idx = findByRoll(roll);
    if (idx == -1) {
        printf(YEL "Student not found.\n" RESET);
        return;
    }
    readText("Enter new name: ", students[idx].name);
    readText("Enter new course: ", students[idx].course);
    students[idx].marks = readFloat("Enter new marks (0-100): ", 0, 100);
    students[idx].attendance = readFloat("Enter new attendance % (0-100): ", 0, 100);
    saveToFile();
    printf(GREEN "Record updated successfully!\n" RESET);
}

void deleteStudent(void) {
    char confirm[8];
    int roll = readInt("Enter roll number to delete: ", 1, 9999);
    int idx = findByRoll(roll);
    if (idx == -1) {
        printf(YEL "Student not found.\n" RESET);
        return;
    }
    printf("Delete %s? (y/n): ", students[idx].name);
    readLine(confirm, sizeof(confirm));
    if (tolower((unsigned char)confirm[0]) != 'y') {
        printf("Cancelled.\n");
        return;
    }
    for (int i = idx; i < count - 1; i++) students[i] = students[i + 1];
    count--;
    saveToFile();
    printf(GREEN "Record deleted successfully!\n" RESET);
}

void sortByMarks(void) {
    for (int i = 0; i < count - 1; i++) {          /* bubble sort */
        for (int j = 0; j < count - i - 1; j++) {
            if (students[j].marks < students[j + 1].marks) {
                Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
    saveToFile();
    printf(GREEN "Sorted by marks (highest first).\n" RESET);
    displayAll();
}

void showTopper(void) {
    if (count == 0) {
        printf(YEL "No records found.\n" RESET);
        return;
    }
    int top = 0;
    for (int i = 1; i < count; i++)
        if (students[i].marks > students[top].marks) top = i;
    printf(YEL "\nTopper of the class:" RESET);
    printHeader();
    printStudent(&students[top]);
}

void showStatistics(void) {
    if (count == 0) {
        printf(YEL "No records found.\n" RESET);
        return;
    }
    float sum = 0, high = students[0].marks, low = students[0].marks;
    int passed = 0, lowAttendance = 0;
    for (int i = 0; i < count; i++) {
        sum += students[i].marks;
        if (students[i].marks > high) high = students[i].marks;
        if (students[i].marks < low) low = students[i].marks;
        if (students[i].marks >= PASS_MARKS) passed++;
        if (students[i].attendance < 75.0f) lowAttendance++;
    }
    printf(CYAN "\n----- Class Statistics -----\n" RESET);
    printf("Total students      : %d\n", count);
    printf("Average marks       : %.2f\n", sum / count);
    printf("Highest / Lowest    : %.1f / %.1f\n", high, low);
    printf("Pass percentage     : %.1f%% (%d passed, %d failed)\n",
           passed * 100.0f / count, passed, count - passed);
    printf("Attendance below 75%%: %d student(s)\n", lowAttendance);
}

/* ---------- Login ---------- */

int login(void) {
    char user[NAME_LEN], pass[NAME_LEN];
    for (int attempt = 1; attempt <= 3; attempt++) {
        printf(CYAN "\n===== LOGIN =====\n" RESET);
        printf("Username: ");
        readLine(user, sizeof(user));
        printf("Password: ");
        readLine(pass, sizeof(pass));
        if (strcmp(user, "admin") == 0 && strcmp(pass, "1234") == 0) {
            printf(GREEN "Login successful. Welcome!\n" RESET);
            return 1;
        }
        printf(RED "Wrong credentials. Attempts left: %d\n" RESET, 3 - attempt);
    }
    return 0;
}

/* ---------- Main ---------- */

int main(void) {
    int choice;

    if (!login()) {
        printf(RED "Too many failed attempts. Exiting.\n" RESET);
        return 1;
    }
    loadFromFile();

    do {
        printf(CYAN "\n===== STUDENT MANAGEMENT SYSTEM =====\n" RESET);
        printf(" 1. Add Student\n");
        printf(" 2. Display All Students\n");
        printf(" 3. Search by Roll Number\n");
        printf(" 4. Search by Name\n");
        printf(" 5. Update Student\n");
        printf(" 6. Delete Student\n");
        printf(" 7. Sort by Marks\n");
        printf(" 8. Show Topper\n");
        printf(" 9. Class Statistics\n");
        printf(" 0. Exit\n");
        choice = readInt("Enter your choice: ", 0, 9);

        switch (choice) {
            case 1: addStudent();    break;
            case 2: displayAll();    break;
            case 3: searchByRoll();  break;
            case 4: searchByName();  break;
            case 5: updateStudent(); break;
            case 6: deleteStudent(); break;
            case 7: sortByMarks();   break;
            case 8: showTopper();    break;
            case 9: showStatistics();break;
            case 0: printf(GREEN "Data saved. Goodbye!\n" RESET); break;
        }
    } while (choice != 0);

    return 0;
}
