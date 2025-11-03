#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

// ==== KONSTANTA ====
const int NUM_STUDENTS = 20;

// ==== STRUCT SESUAI SOAL ====
struct studentType {
    string studentFName;
    string studentLName;
    int testScore; // 0–100
    char grade;
};

// ==== (a) Fungsi untuk membaca data mahasiswa ====
void readData(studentType students[], int size) {
    cout << "Masukkan data " << size << " mahasiswa.\n";
    cout << "Format: nama depan, nama belakang, dan nilai ujian (0–100)\n\n";

    for (int i = 0; i < size; i++) {
        cout << "Mahasiswa ke-" << i + 1 << ":\n";
        cout << "  Nama depan   : ";
        cin >> students[i].studentFName;
        cout << "  Nama belakang: ";
        cin >> students[i].studentLName;
        cout << "  Nilai ujian  : ";
        cin >> students[i].testScore;
        cout << endl;
    }
}

// ==== (b) Fungsi untuk menentukan grade ====
void assignGrade(studentType students[], int size) {
    for (int i = 0; i < size; i++) {
        int score = students[i].testScore;
        if (score >= 90)
            students[i].grade = 'A';
        else if (score >= 80)
            students[i].grade = 'B';
        else if (score >= 70)
            students[i].grade = 'C';
        else if (score >= 60)
            students[i].grade = 'D';
        else
            students[i].grade = 'F';
    }
}

// ==== (c) Fungsi untuk mencari nilai tertinggi ====
int findHighestScore(studentType students[], int size) {
    int highest = students[0].testScore;
    for (int i = 1; i < size; i++) {
        if (students[i].testScore > highest)
            highest = students[i].testScore;
    }
    return highest;
}

// ==== (d) Fungsi untuk mencetak mahasiswa dengan nilai tertinggi ====
void printHighest(ostream &out, studentType students[], int size, int highest) {
    out << "\nHighest test score: " << highest << endl;
    out << "Students having the highest test score:\n";

    for (int i = 0; i < size; i++) {
        if (students[i].testScore == highest) {
            out << students[i].studentLName << ", " << students[i].studentFName << endl;
        }
    }
}

// ==== Fungsi untuk mencetak semua data mahasiswa ====
void printAllStudents(ostream &out, studentType students[], int size) {
    out << left << setw(25) << "Name" << setw(10) << "Score" << "Grade" << endl;
    out << "--------------------------------------------" << endl;

    for (int i = 0; i < size; i++) {
        string fullName = students[i].studentLName + ", " + students[i].studentFName;
        out << left << setw(25) << fullName
            << setw(10) << students[i].testScore
            << students[i].grade << endl;
    }
}

// ==== MAIN PROGRAM ====
int main() {
    ofstream outFile("output.txt");

    if (!outFile) {
        cout << "Gagal membuat file output.txt!\n";
        return 1;
    }

    studentType students[NUM_STUDENTS];

    // ==== Pemanggilan fungsi ====
    readData(students, NUM_STUDENTS);
    assignGrade(students, NUM_STUDENTS);
    int highest = findHighestScore(students, NUM_STUDENTS);

    // Output ke layar
    cout << "\n=== STUDENT TEST REPORT ===\n";
    printAllStudents(cout, students, NUM_STUDENTS);
    printHighest(cout, students, NUM_STUDENTS, highest);

    // Output ke file
    outFile << "=== STUDENT TEST REPORT ===\n";
    printAllStudents(outFile, students, NUM_STUDENTS);
    printHighest(outFile, students, NUM_STUDENTS, highest);

    cout << "\nHasil juga disimpan di file 'output.txt'.\n";

    outFile.close();
    return 0;
}
