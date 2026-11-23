
#include <iostream>
#include <string>
#include <limits>
using namespace std;

struct Student
{
    int id;
    string name;
    int age;
    string department;
    string className;
    int rollNo;

    Student* next;
    Student* hashNext;
};

Student* head = NULL;

const int SIZE = 10;

Student* hashTable[SIZE] = {NULL};

int hashFunction(int id)
{
    return id % SIZE;
}

void registerStudent()
{
    Student* p = new Student;

    cout << "\nEnter Student ID: ";

    if (!(cin >> p->id) || p->id <= 0)
    {
        cout << "Invalid Student ID!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        delete p;
        return;
    }

    int index = hashFunction(p->id);

    Student* temp = hashTable[index];

    while (temp != NULL)
    {
        if (temp->id == p->id)
        {
            cout << "Student ID Already Exists!\n";
            delete p;
            return;
        }

        temp = temp->hashNext;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Student Name: ";
    getline(cin, p->name);

    cout << "Enter Age: ";

    if (!(cin >> p->age) || p->age <= 0)
    {
        cout << "Invalid Age!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        delete p;
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Department: ";
    getline(cin, p->department);

    cout << "Enter Class: ";
    getline(cin, p->className);

    cout << "Enter Roll Number: ";

    if (!(cin >> p->rollNo) || p->rollNo <= 0)
    {
        cout << "Invalid Roll Number!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        delete p;
        return;
    }

    p->next = head;
    head = p;

    p->hashNext = hashTable[index];
    hashTable[index] = p;

    cout << "\nStudent Registered Successfully!\n";
}

void searchStudent()
{
    int id;

    cout << "\nEnter Student ID to Search: ";

    if (!(cin >> id) || id <= 0)
    {
        cout << "Invalid Student ID!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    int index = hashFunction(id);

    Student* temp = hashTable[index];

    while (temp != NULL)
    {
        if (temp->id == id)
        {
            cout << "\n------ STUDENT FOUND ------\n";

            cout << "Student ID: " << temp->id << endl;
            cout << "Name: " << temp->name << endl;
            cout << "Age: " << temp->age << endl;
            cout << "Department: " << temp->department << endl;
            cout << "Class: " << temp->className << endl;
            cout << "Roll Number: " << temp->rollNo << endl;

            return;
        }

        temp = temp->hashNext;
    }

    cout << "\nSTUDENT NOT FOUND!\n";
}

void displayStudents()
{
    Student* temp = head;

    if (temp == NULL)
    {
        cout << "\nNo Student Records Available!\n";
        return;
    }

    cout << "\n====== ALL STUDENT RECORDS ======\n";

    while (temp != NULL)
    {
        cout << "\nStudent ID: " << temp->id << endl;
        cout << "Name: " << temp->name << endl;
        cout << "Age: " << temp->age << endl;
        cout << "Department: " << temp->department << endl;
        cout << "Class: " << temp->className << endl;
        cout << "Roll Number: " << temp->rollNo << endl;

        cout << "-----------------------------\n";

        temp = temp->next;
    }
}

void updateStudent()
{
    int id;

    cout << "\nEnter Student ID to Update: ";

    if (!(cin >> id) || id <= 0)
    {
        cout << "Invalid Student ID!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    int index = hashFunction(id);

    Student* temp = hashTable[index];

    while (temp != NULL && temp->id != id)
    {
        temp = temp->hashNext;
    }

    if (temp == NULL)
    {
        cout << "\nSTUDENT NOT FOUND!\n";
        return;
    }

    int choice;

    cout << "\n------ UPDATE STUDENT DETAILS ------\n";
    cout << "1. Update Class\n";
    cout << "2. Update Roll Number\n";
    cout << "Enter Your Choice: ";
    cin >> choice;

    if (choice == 1)
    {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter New Class: ";
        getline(cin, temp->className);

        cout << "\nClass Updated Successfully!\n";
    }
    else if (choice == 2)
    {
        int newRollNo;

        cout << "Enter New Roll Number: ";

        if (!(cin >> newRollNo) || newRollNo <= 0)
        {
            cout << "Invalid Roll Number!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        temp->rollNo = newRollNo;

        cout << "\nRoll Number Updated Successfully!\n";
    }
    else
    {
        cout << "Invalid Choice!\n";
    }
}

int main()
{
    int choice;

    do
    {
        cout << "\n===== UNIVERSITY MANAGEMENT SYSTEM =====\n";

        cout << "1. Register Student\n";
        cout << "2. Search Student\n";
        cout << "3. Display All Students\n";
        cout << "4. Update Student Details\n";
        cout << "5. Exit\n";

        cout << "\nEnter Your Choice: ";

        if (!(cin >> choice))
        {
            cout << "Invalid Choice!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice)
        {
            case 1:
                registerStudent();
                break;

            case 2:
                searchStudent();
                break;

            case 3:
                displayStudents();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                cout << "\nExiting Program...\n";
                break;

            default:
                cout << "\nInvalid Choice! Try Again.\n";
        }

    } while (choice != 5);

    while (head != NULL)
    {
        Student* temp = head;
        head = head->next;
        delete temp;
    }

    return 0;
}
