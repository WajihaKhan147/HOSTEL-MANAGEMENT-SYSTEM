// Hostel Management System
// Programming Fundamentals Lab - Semester Project
// Name: Wajeeha Batool  and Madeeha batool  Registration #: 260201019 and 260201101

#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
using namespace std;



const int MAX_STUDENTS = 30;    // 10 rooms x 3 beds (Comments by me)
const int TOTAL_ROOMS  = 10;
const int BEDS         = 3;
const int MONTHLY_FEE  = 8000;
const char FILE_NAME[] = "students.txt";



struct Student
{
    int roll;
    string name;
    int room;
    bool feePaid;
};

Student students[MAX_STUDENTS];
int total = 0;

void checkEnd()
{
    if (cin.eof())
    {
        cout << "\nInput closed. Program ended.\n";
        exit(0);
    }
}
int readNumber(string message, int low, int high)
{
    int value;
    while (true)
    {
        cout << message;
        cin >> value;
        checkEnd();
        if (!cin.fail() && cin.peek() == '\n' && value >= low && value <= high)
        {
            cin.ignore(1000, '\n');
            return value;
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input. Enter a number from " << low << " to " << high << ".\n";
    }
}
string readName(string message)
{
    string name;
    while (true)
    {
        cout << message;
        getline(cin, name);
        checkEnd();
        if (name.find_first_not_of(" \t") != string::npos)
            return name;
        cout << "Name cannot be empty.\n";
    }
}

void saveData()
{
    ofstream file(FILE_NAME);
    if (!file)
    {
        cout << "Error: data could not be saved.\n";
        return;
    }
    file << total << endl;
    for (int i = 0; i < total; i++)
    {
        file << students[i].roll << endl;
        file << students[i].name << endl;
        file << students[i].room << endl;
        file << students[i].feePaid << endl;
    }
    file.close();
}

void loadData()
{
    ifstream file(FILE_NAME);
    if (!file)
        return;                

    int count = 0;
    file >> count;
    for (int i = 0; i < count && total < MAX_STUDENTS; i++)
    {
        Student s;
        file >> s.roll;
        file.ignore(1000, '\n');
        getline(file, s.name);
        file >> s.room >> s.feePaid;
        if (!file)
            break;             
        students[total] = s;
        total++;
    }
    file.close();
}
int findStudent(int roll)
{
    for (int i = 0; i < total; i++)
        if (students[i].roll == roll)
            return i;
    return -1;
}

int countInRoom(int room)
{
    int count = 0;
    for (int i = 0; i < total; i++)
        if (students[i].room == room)
            count++;
    return count;
}
void showStudent(int i)
{
    cout << "Roll No : " << students[i].roll << endl;
    cout << "Name    : " << students[i].name << endl;
    cout << "Room No : " << students[i].room << endl;
    cout << "Fee     : " << (students[i].feePaid ? "Paid" : "Unpaid") << endl;
}
void addStudent()
{
    cout << "\n--- Add Student ---\n";
    if (total == MAX_STUDENTS)
    {
        cout << "Hostel is full.\n";
        return;
    }
    Student s;
    s.roll = readNumber("Enter roll number: ", 1, 999999999);
    if (findStudent(s.roll) != -1)
    {
        cout << "This roll number already exists.\n";
        return;
    }
    s.name = readName("Enter name: ");
    s.room = readNumber("Enter room number (1-10): ", 1, TOTAL_ROOMS);
    if (countInRoom(s.room) == BEDS)
    {
        cout << "Room " << s.room << " is full. Choose another room.\n";
        return;
    }
    s.feePaid = false;
    students[total] = s;
    total++;
    saveData();
    cout << "Student added successfully.\n";
}
void viewStudents()
{
    cout << "\n--- All Students ---\n";
    if (total == 0)
    {
        cout << "No records found.\n";
        return;
    }
    cout << "Roll No\t\tRoom\tFee\tName\n";
    cout << "---------------------------------------------\n";
    for (int i = 0; i < total; i++)
    {
        cout << students[i].roll << "\t\t" << students[i].room << "\t"
             << (students[i].feePaid ? "Paid" : "Unpaid") << "\t"
             << students[i].name << endl;
    }
    cout << "Total students: " << total << endl;
}
void searchStudent()
{
    cout << "\n--- Search Student ---\n";
    int i = findStudent(readNumber("Enter roll number: ", 1, 999999999));
    if (i == -1)
        cout << "Student not found.\n";
    else
        showStudent(i);
}
void updateStudent()
{
    cout << "\n--- Update Student ---\n";
    int i = findStudent(readNumber("Enter roll number: ", 1, 999999999));
    if (i == -1)
    {
        cout << "Student not found.\n";
        return;
    }
    showStudent(i);
    string name = readName("Enter new name: ");
    int room = readNumber("Enter new room number (1-10): ", 1, TOTAL_ROOMS);
    if (room != students[i].room && countInRoom(room) == BEDS)
    {
        cout << "Room " << room << " is full. Record not changed.\n";
        return;
    }
    students[i].name = name;
    students[i].room = room;
    saveData();
    cout << "Record updated.\n";
}
void deleteStudent()
{
    cout << "\n--- Remove Student ---\n";
    int i = findStudent(readNumber("Enter roll number: ", 1, 999999999));
    if (i == -1)
    {
        cout << "Student not found.\n";
        return;
    }
    showStudent(i);
    if (readNumber("Remove this student? (1 = Yes, 0 = No): ", 0, 1) == 0)
    {
        cout << "Cancelled.\n";
        return;
    }
    for (int j = i; j < total - 1; j++)
        students[j] = students[j + 1];
    total--;
    saveData();
    cout << "Student removed.\n";
}
void roomStatus()
{
    cout << "\n--- Room Status ---\n";
    cout << "Room\tOccupied\tFree\n";
    for (int room = 1; room <= TOTAL_ROOMS; room++)
    {
        int used = countInRoom(room);
        cout << room << "\t" << used << "\t\t" << BEDS - used << endl;
    }
}
void payFee()
{
    cout << "\n--- Pay Fee ---\n";
    int i = findStudent(readNumber("Enter roll number: ", 1, 999999999));
    if (i == -1)
        cout << "Student not found.\n";
    else if (students[i].feePaid)
        cout << "Fee is already paid.\n";
    else
    {
        students[i].feePaid = true;
        saveData();
        cout << "Fee of Rs. " << MONTHLY_FEE << " received from "
             << students[i].name << ".\n";
    }
}
void feeReport()
{
    cout << "\n--- Fee Report ---\n";
    int paid = 0;
    cout << "Students with unpaid fee:\n";
    for (int i = 0; i < total; i++)
    {
        if (students[i].feePaid)
            paid++;
        else
            cout << "  " << students[i].roll << "  " << students[i].name << endl;
    }
    if (paid == total)
        cout << "  None\n";
    cout << "Paid students  : " << paid << endl;
    cout << "Unpaid students: " << total - paid << endl;
    cout << "Amount received: Rs. " << paid * MONTHLY_FEE << endl;
    cout << "Amount pending : Rs. " << (total - paid) * MONTHLY_FEE << endl;
}

int main()
{
    loadData();
    int choice;
    do
    {
        cout << "\n====================================\n";
        cout << "      HOSTEL MANAGEMENT SYSTEM\n";
        cout << "====================================\n";
        cout << "1. Add Student\n";
        cout << "2. View All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Remove Student\n";
        cout << "6. Room Status\n";
        cout << "7. Pay Fee\n";
        cout << "8. Fee Report\n";
        cout << "0. Exit\n";
        choice = readNumber("Enter your choice: ", 0, 8);
        switch (choice)
        {
            case 1: addStudent();    break;
            case 2: viewStudents();  break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: roomStatus();    break;
            case 7: payFee();        break;
            case 8: feeReport();     break;
            case 0: cout << "Thank you. Goodbye!\n"; break;
        }
    } while (choice != 0);
    return 0;
}