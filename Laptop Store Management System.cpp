#include <iostream>
#include <string>
#include <limits>
using namespace std;


struct Laptop
{
    int id;
    string brand;
    string model;
    int ram;
    int storage;
    double price;

    Laptop* next;
    Laptop* hashNext;
};


Laptop* head = NULL;

const int SIZE = 10;

Laptop* hashTable[SIZE] = {NULL};


int hashFunction(int id)
{
    return id % SIZE;
}


void registerLaptop()
{
    Laptop* p = new Laptop;

    cout << "\nEnter Laptop ID: ";
    if (!(cin >> p->id) || p->id <= 0)
    {
        cout << "Invalid Laptop ID!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        delete p;
        return;
    }

    int index = hashFunction(p->id);

  
    Laptop* temp = hashTable[index];

    while (temp != NULL)
    {
        if (temp->id == p->id)
        {
            cout << "Laptop ID already exists!\n";
            delete p;
            return;
        }

        temp = temp->hashNext;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Laptop Brand: ";
    getline(cin, p->brand);

    cout << "Enter Laptop Model: ";
    getline(cin, p->model);

    cout << "Enter RAM (GB): ";
    if (!(cin >> p->ram) || p->ram <= 0)
    {
        cout << "Invalid RAM!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        delete p;
        return;
    }

    cout << "Enter Storage (GB): ";
    if (!(cin >> p->storage) || p->storage <= 0)
    {
        cout << "Invalid Storage!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        delete p;
        return;
    }

    cout << "Enter Laptop Price (Rs): ";
    if (!(cin >> p->price) || p->price <= 0)
    {
        cout << "Invalid Price!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        delete p;
        return;
    }

    
    p->next = head;
    head = p;

    
    p->hashNext = hashTable[index];
    hashTable[index] = p;

    cout << "\nLaptop Registered Successfully!\n";
}


void searchLaptop()
{
    int id;

    cout << "\nEnter Laptop ID to Search: ";

    if (!(cin >> id))
    {
        cout << "Invalid ID!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    int index = hashFunction(id);

    Laptop* temp = hashTable[index];

    while (temp != NULL)
    {
        if (temp->id == id)
        {
            cout << "\n------ LAPTOP FOUND ------\n";

            cout << "Laptop ID: " << temp->id << endl;
            cout << "Brand: " << temp->brand << endl;
            cout << "Model: " << temp->model << endl;
            cout << "RAM: " << temp->ram << " GB" << endl;
            cout << "Storage: " << temp->storage << " GB" << endl;
            cout << "Price: Rs. " << temp->price << endl;

            return;
        }

        temp = temp->hashNext;
    }

    cout << "\nLAPTOP NOT FOUND!\n";
}


void displayLaptop()
{
    Laptop* temp = head;

    if (temp == NULL)
    {
        cout << "\nNo Laptop Records Available!\n";
        return;
    }

    cout << "\n====== ALL LAPTOP RECORDS ======\n";

    while (temp != NULL)
    {
        cout << "\nLaptop ID: " << temp->id << endl;
        cout << "Brand: " << temp->brand << endl;
        cout << "Model: " << temp->model << endl;
        cout << "RAM: " << temp->ram << " GB" << endl;
        cout << "Storage: " << temp->storage << " GB" << endl;
        cout << "Price: Rs. " << temp->price << endl;

        cout << "-----------------------------\n";

        temp = temp->next;
    }
}

int main()
{
    int choice;

    do
    {
        cout << "\n===== LAPTOP STORE MANAGEMENT SYSTEM =====\n";

        cout << "1. Register a Laptop\n";
        cout << "2. Search Laptop\n";
        cout << "3. Display All Laptops\n";
        cout << "4. Exit\n";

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
                registerLaptop();
                break;

            case 2:
                searchLaptop();
                break;

            case 3:
                displayLaptop();
                break;

            case 4:
                cout << "\nExiting Program...\n";
                break;

            default:
                cout << "\nInvalid Choice! Try Again.\n";
        }

    } while (choice != 4);

    while (head != NULL)
    {
        Laptop* temp = head;
        head = head->next;
        delete temp;
    }

    return 0;
}
