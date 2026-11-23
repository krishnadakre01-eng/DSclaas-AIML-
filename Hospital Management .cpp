
#include <iostream>
#include <string>
#include <limits>
using namespace std;

// Patient structure
struct Patient
{
    int id;
    string name;
    int age;
    string disease;

    Patient* next;
    Patient* hashNext;
};

// Global variables
Patient* head = NULL;

const int SIZE = 10;

Patient* hashTable[SIZE] = {NULL};

// Hash function
int hashFunction(int id)
{
    return id % SIZE;
}

// Register Patient
void registerPatient()
{
    Patient* p = new Patient;

    cout << "Enter Patient ID: ";
    cin >> p->id;

    if (p->id <= 0)
    {
        cout << "Patient ID must be positive!\n";
        delete p;
        return;
    }

    int index = hashFunction(p->id);

    // Check duplicate ID
    Patient* temp = hashTable[index];

    while (temp != NULL)
    {
        if (temp->id == p->id)
        {
            cout << "Patient ID already exists!\n";
            delete p;
            return;
        }

        temp = temp->hashNext;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Patient Name: ";
    getline(cin, p->name);

    cout << "Enter Patient Age: ";
    cin >> p->age;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Disease: ";
    getline(cin, p->disease);

    // Insert into linked list
    p->next = head;
    head = p;

    // Insert into hash table
    p->hashNext = hashTable[index];
    hashTable[index] = p;

    cout << "\nPatient Registered Successfully!\n";
}

// Search Patient
void searchPatient()
{
    int id;

    cout << "Enter Patient ID to search: ";
    cin >> id;

    int index = hashFunction(id);

    Patient* temp = hashTable[index];

    while (temp != NULL)
    {
        if (temp->id == id)
        {
            cout << "\nPatient Found!\n";

            cout << "ID: " << temp->id << endl;
            cout << "Name: " << temp->name << endl;
            cout << "Age: " << temp->age << endl;
            cout << "Disease: " << temp->disease << endl;

            return;
        }

        temp = temp->hashNext;
    }

    cout << "\nPATIENT NOT FOUND!\n";
}

// Display All Patients
void displayPatient()
{
    Patient* temp = head;

    if (temp == NULL)
    {
        cout << "No Patient Records Available!\n";
        return;
    }

    cout << "\n------ PATIENTS RECORD ------\n";

    while (temp != NULL)
    {
        cout << "\nPatient ID: " << temp->id << endl;
        cout << "Patient Name: " << temp->name << endl;
        cout << "Patient Age: " << temp->age << endl;
        cout << "Patient Disease: " << temp->disease << endl;

        temp = temp->next;
    }
}

// Main function
int main()
{
    int choice;

    do
    {
        cout << "\n===== HOSPITAL MANAGEMENT SYSTEM =====\n";

        cout << "1. Register a Patient\n";
        cout << "2. Search Patient\n";
        cout << "3. Display All Patients\n";
        cout << "4. Exit\n";

        cout << "Enter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                registerPatient();
                break;

            case 2:
                searchPatient();
                break;

            case 3:
                displayPatient();
                break;

            case 4:
                cout << "Exiting Program...\n";
                break;

            default:
                cout << "Invalid Choice! Try Again.\n";
        }

    } while (choice != 4);

    // Free allocated memory
    while (head != NULL)
    {
        Patient* temp = head;
        head = head->next;
        delete temp;
    }

    return 0;
}
